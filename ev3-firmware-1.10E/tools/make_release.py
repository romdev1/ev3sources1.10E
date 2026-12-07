#!/usr/bin/env python3
"""Build the release folder: the two images, the SD-card slices, boot.scr.

What is produced, in release/:

  ev3-logo-only.bin     stock firmware + new boot logo, nothing else
  ev3-custom.bin        the same, plus the uf2d patch in "safe" mode
  ev3-logo-only-fs.bin  the cramfs part of the first, for the SD method
  ev3-fs.bin            the cramfs part of the second, for the SD method
  restore/ev3-fs.bin    the cramfs part of the stock image, for rolling back
  boot.scr              U-Boot script that writes ev3-fs.bin to SPI flash
  SHA256SUMS.txt        checksums of everything above

The two images are built in sequence from the same tree: the tree is put
into one state, the image is built, then into the other.  Both are checked
with verify_mods.py, which compares them with the stock image and requires
the difference to be exactly the documented bytes for that variant.

The slices exist because the SD-card method cannot seek inside a file: the
bootloader can only fatload a whole file to a fixed address, and `setexpr`
is not compiled into this U-Boot, so no address arithmetic is available.
Giving the cramfs its own file keeps the script arithmetic-free.

Usage:
  python tools/make_release.py [--skip-images]
"""
import hashlib
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
REL = os.path.join(ROOT, "release")

STOCK = os.path.join(ROOT, "firmware", "ev3-image-1.10e.bin")
CUSTOM = os.path.join(ROOT, "firmware", "ev3-custom.bin")
ROOTFS = os.path.join(ROOT, "rootfs")

CRAMFS_OFF = 0x250000
CRAMFS_LEN = 0xA60000          # what flashboot reads for the filesystem
IMAGE_SIZE = 16384000

IMAGES = [
    # (output name, uf2d mode, expected variant in verify_mods)
    ("ev3-logo-only.bin", "none", "none"),
    ("ev3-custom.bin", "safe", "safe"),
]


def run(title, args, cwd=ROOT):
    print()
    print("== %s ==" % title)
    proc = subprocess.run([sys.executable] + args, cwd=cwd,
                          capture_output=True, text=True,
                          encoding="utf8", errors="replace")
    out = (proc.stdout or "") + (proc.stderr or "")
    for line in out.splitlines():
        if line.strip():
            print("   " + line)
    if proc.returncode != 0:
        print()
        print("ОСТАНОВ: шаг завершился с кодом %d" % proc.returncode)
        sys.exit(proc.returncode)
    return out


def sha256(path):
    digest = hashlib.sha256()
    with open(path, "rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def slice_cramfs(image_path, out_path):
    """Write the 0xA60000 bytes of the image that belong at 0x250000."""
    with open(image_path, "rb") as handle:
        handle.seek(CRAMFS_OFF)
        data = handle.read(CRAMFS_LEN)
    if len(data) != CRAMFS_LEN:
        raise SystemExit("%s: слишком короткий" % image_path)
    with open(out_path, "wb") as handle:
        handle.write(data)
    return out_path


#  ----------------------------------------------------------------------
#  The source kit
#  ----------------------------------------------------------------------

KIT_DIRS = ["tools", "reconstructed", "original", "docs"]


def copy_tree(src, dst):
    """Copy a directory, skipping what does not belong in a kit."""
    for dirpath, dirs, files in os.walk(src):
        dirs[:] = [d for d in dirs if d not in ("__pycache__", ".git")]
        rel = os.path.relpath(dirpath, src)
        target = dst if rel == "." else os.path.join(dst, rel)
        os.makedirs(target, exist_ok=True)
        for name in files:
            if name.endswith((".pyc", ".orig", ".bak")):
                continue
            shutil.copyfile(os.path.join(dirpath, name),
                            os.path.join(target, name))


def make_source_kit(tool):
    """Write release/source/: sources, tools, base image, build script."""
    kit = os.path.join(REL, "source")
    print()
    print("== набор исходников: %s ==" % kit)

    if os.path.isdir(kit):
        shutil.rmtree(kit)
    os.makedirs(kit)

    for name in KIT_DIRS:
        src = os.path.join(ROOT, name)
        if not os.path.isdir(src):
            print("   нет %s/, пропускаю" % name)
            continue
        copy_tree(src, os.path.join(kit, name))
        print("   %-14s скопирован" % (name + "/"))

    #  The base image is what the whole build starts from.
    os.makedirs(os.path.join(kit, "firmware"), exist_ok=True)
    shutil.copyfile(STOCK, os.path.join(kit, "firmware",
                                        "ev3-image-1.10e.bin"))
    print("   %-14s скопирован" % "firmware/")

    #  The build script and the readable boot script.
    shutil.copyfile(os.path.join(HERE, "build_from_source.py"),
                    os.path.join(kit, "build.py"))
    shutil.copyfile(os.path.join(REL, "boot.scr.txt"),
                    os.path.join(kit, "boot.scr.txt"))
    shutil.copyfile(os.path.join(HERE, "source_kit_README.md"),
                    os.path.join(kit, "README.md"))
    print("   build.py, boot.scr.txt, README.md записаны")

    #  A manifest of the kit itself, so a copy can be checked.
    lines = []
    for dirpath, dirs, files in os.walk(kit):
        dirs.sort()
        for name in sorted(files):
            if name == "MANIFEST.sha256":
                continue
            path = os.path.join(dirpath, name)
            rel = os.path.relpath(path, kit).replace(os.sep, "/")
            lines.append("%s  %s" % (sha256(path), rel))

    with open(os.path.join(kit, "MANIFEST.sha256"), "w",
              encoding="ascii", newline="\n") as handle:
        handle.write("\n".join(lines) + "\n")

    total = sum(os.path.getsize(os.path.join(dirpath, name))
                for dirpath, _d, files in os.walk(kit) for name in files)
    print("   файлов %d, %.1f МБ" % (len(lines), total / 1048576))


def main():
    if not os.path.exists(STOCK):
        sys.exit("нет стокового образа: %s" % STOCK)

    os.makedirs(REL, exist_ok=True)
    os.makedirs(os.path.join(REL, "restore"), exist_ok=True)

    tool = lambda name: os.path.join(HERE, name)

    if not os.path.isdir(ROOTFS) or not os.listdir(ROOTFS):
        run("распаковка ФС", [tool("cramfs.py"), STOCK, "0x250000", ROOTFS])

    built = {}

    if "--skip-images" not in sys.argv:
        for name, mode, expect in IMAGES:
            run("режим uf2d: %s" % mode,
                [tool("apply_mods.py"), "--uf2d", mode])

            out = os.path.join(REL, name)
            run("сборка %s" % name,
                [tool("mkcramfs_ev3.py"), STOCK, "0x250000", out,
                 ROOTFS, "--full"])

            run("проверка %s" % name,
                [tool("verify_mods.py"), "--expect", expect, STOCK, out])

            built[name] = out

        #  The working image in firmware/ is the one the other checks read.
        shutil.copyfile(os.path.join(REL, "ev3-custom.bin"), CUSTOM)
        print()
        print("firmware/ev3-custom.bin обновлён")

        #  Slices for the SD method.
        slice_cramfs(os.path.join(REL, "ev3-custom.bin"),
                     os.path.join(REL, "ev3-fs.bin"))
        slice_cramfs(os.path.join(REL, "ev3-logo-only.bin"),
                     os.path.join(REL, "ev3-logo-only-fs.bin"))
        print("срезы ФС записаны")

        #  Bootable SD images: the brick boots from the card and writes
        #  nothing.  One per variant, so the safe test can be done first.
        for img, slice_name in (("ev3-sd-boot.img", "ev3-fs.bin"),
                                ("ev3-sd-boot-logo.img",
                                 "ev3-logo-only-fs.bin")):
            out = os.path.join(REL, img)
            run("SD-образ %s" % img,
                [tool("mksdimage.py"), os.path.join(REL, slice_name), out])
            run("проверка %s" % img,
                [tool("verify_sdimage.py"), out])

    #  The rollback slice always comes from the stock image.
    slice_cramfs(STOCK, os.path.join(REL, "restore", "ev3-fs.bin"))
    print("restore/ev3-fs.bin записан")

    #  boot.scr from the readable script.
    run("boot.scr",
        [tool("mkbootscr.py"),
         os.path.join(REL, "boot.scr.txt"),
         os.path.join(REL, "boot.scr")])

    #  The source kit: everything needed to rebuild the artifacts above.
    make_source_kit(tool)

    #  Checksums of everything that a card or a flasher will see.
    targets = [
        "ev3-logo-only.bin", "ev3-custom.bin",
        "ev3-logo-only-fs.bin", "ev3-fs.bin",
        "ev3-sd-boot-logo.img", "ev3-sd-boot.img",
        "restore/ev3-fs.bin", "boot.scr",
    ]
    lines = []
    for rel in targets:
        path = os.path.join(REL, rel.replace("/", os.sep))
        if not os.path.exists(path):
            print("  нет файла: %s" % rel)
            continue
        lines.append("%s  %s" % (sha256(path), rel))

    with open(os.path.join(REL, "SHA256SUMS.txt"), "w",
              encoding="ascii", newline="\n") as handle:
        handle.write("\n".join(lines) + "\n")

    print()
    print("== SHA256 ==")
    for line in lines:
        print("   " + line)

    total = sum(os.path.getsize(os.path.join(REL, r.replace("/", os.sep)))
                for r in targets
                if os.path.exists(os.path.join(REL, r.replace("/", os.sep))))
    print()
    print("ГОТОВО: %s (%d МБ)" % (REL, total // (1024 * 1024)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
