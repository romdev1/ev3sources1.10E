#!/usr/bin/env python3
"""Rebuild every firmware artifact from the sources in this folder.

This script is written to run from the root of a source kit, that is, a
folder that contains:

    firmware/ev3-image-1.10e.bin     the stock 1.10E image, unmodified
    tools/                           cramfs reader/writer, patcher, checkers
    reconstructed/                   the C reconstruction
    original/                        the official LEGO sources
    docs/                            what was found and why

It does not read anything from outside the kit.  Everything is written to
`out/`, so the artifacts that shipped with the kit are never touched:

    out/ev3-logo-only.bin
    out/ev3-custom.bin
    out/ev3-logo-only-fs.bin
    out/ev3-fs.bin
    out/ev3-sd-boot-logo.img
    out/ev3-sd-boot.img
    out/boot.scr

At the end it compares the SHA256 of every output with the checksums the
kit shipped with (../SHA256SUMS.txt), which is the real test: if they all
match, the sources in this folder do reproduce the released binaries.

Usage:  python build.py [--verify-only]
"""
import hashlib
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
STOCK = os.path.join(HERE, "firmware", "ev3-image-1.10e.bin")
ROOTFS = os.path.join(HERE, "rootfs")
OUT = os.path.join(HERE, "out")
SUMS = os.path.join(os.path.dirname(HERE), "SHA256SUMS.txt")

CRAMFS_OFF = "0x250000"
CRAMFS_LEN = 0xA60000
SECTOR = 512


def tool(name):
    return os.path.join(HERE, "tools", name)


def run(title, args, quiet=False):
    print()
    print("== %s ==" % title)
    proc = subprocess.run([sys.executable] + args, cwd=HERE,
                          capture_output=True, text=True,
                          encoding="utf8", errors="replace")
    out = (proc.stdout or "") + (proc.stderr or "")
    if not quiet:
        for line in out.splitlines():
            if line.strip():
                print("   " + line)
    if proc.returncode != 0:
        print()
        print("ОСТАНОВ: %s завершился с кодом %d" % (args[0], proc.returncode))
        for line in out.splitlines()[-20:]:
            print("   " + line)
        sys.exit(proc.returncode)
    return out


def sha256(path):
    digest = hashlib.sha256()
    with open(path, "rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def slice_cramfs(image_path, out_path):
    with open(image_path, "rb") as handle:
        handle.seek(int(CRAMFS_OFF, 0))
        data = handle.read(CRAMFS_LEN)
    with open(out_path, "wb") as handle:
        handle.write(data)


def check_inputs():
    missing = []
    if not os.path.exists(STOCK):
        missing.append("firmware/ev3-image-1.10e.bin")
    for name in ("cramfs.py", "mkcramfs_ev3.py", "apply_mods.py",
                 "make_bootlogo.py", "mkbootscr.py", "mksdimage.py",
                 "verify_mods.py", "verify_sdimage.py", "check_makecode.py"):
        if not os.path.exists(tool(name)):
            missing.append("tools/" + name)
    for name in ("reconstructed", "original", "docs"):
        if not os.path.isdir(os.path.join(HERE, name)):
            missing.append(name + "/")

    if missing:
        print("ОШИБКА: в наборе нет:")
        for name in missing:
            print("   " + name)
        return False
    return True


def main():
    if not check_inputs():
        return 1

    print("набор исходников: %s" % HERE)
    print("стоковый образ:   %s" % os.path.relpath(STOCK, HERE))

    os.makedirs(OUT, exist_ok=True)

    if "--verify-only" in sys.argv:
        return compare()

    #  ---- 1. unpack the stock filesystem ----
    if os.path.isdir(ROOTFS):
        shutil.rmtree(ROOTFS)
    run("распаковка стоковой ФС",
        [tool("cramfs.py"), STOCK, CRAMFS_OFF, ROOTFS], quiet=True)
    files = sum(len(f) for _d, _s, f in os.walk(ROOTFS))
    print("   файлов: %d" % files)

    #  ---- 2. both variants, in order ----
    variants = [("ev3-logo-only.bin", "none"), ("ev3-custom.bin", "safe")]

    for name, mode in variants:
        run("правки: uf2d %s" % mode, [tool("apply_mods.py"), "--uf2d", mode])

        out = os.path.join(OUT, name)
        run("сборка %s" % name,
            [tool("mkcramfs_ev3.py"), STOCK, CRAMFS_OFF, out, ROOTFS,
             "--full"])
        run("проверка %s" % name,
            [tool("verify_mods.py"), "--expect", mode, STOCK, out])

    #  ---- 3. slices and SD images ----
    slice_cramfs(os.path.join(OUT, "ev3-custom.bin"),
                 os.path.join(OUT, "ev3-fs.bin"))
    slice_cramfs(os.path.join(OUT, "ev3-logo-only.bin"),
                 os.path.join(OUT, "ev3-logo-only-fs.bin"))

    #  The rollback slice is the stock filesystem, untouched.
    os.makedirs(os.path.join(OUT, "restore"), exist_ok=True)
    slice_cramfs(STOCK, os.path.join(OUT, "restore", "ev3-fs.bin"))

    print()
    print("== срезы ФС ==")
    print("   ev3-fs.bin, ev3-logo-only-fs.bin, restore/ev3-fs.bin")

    for img, source in (("ev3-sd-boot.img", "ev3-fs.bin"),
                        ("ev3-sd-boot-logo.img", "ev3-logo-only-fs.bin")):
        run("SD-образ %s" % img,
            [tool("mksdimage.py"), os.path.join(OUT, source),
             os.path.join(OUT, img)])
        run("проверка %s" % img,
            [tool("verify_sdimage.py"), os.path.join(OUT, img)], quiet=True)
        print("   годен")

    #  ---- 4. boot.scr ----
    script = os.path.join(HERE, "boot.scr.txt")
    if not os.path.exists(script):
        script = os.path.join(os.path.dirname(HERE), "boot.scr.txt")
    run("boot.scr",
        [tool("mkbootscr.py"), script, os.path.join(OUT, "boot.scr")])

    #  ---- 5. MakeCode must still be there ----
    run("MakeCode в образе",
        [tool("check_makecode.py"), os.path.join(OUT, "ev3-custom.bin")])

    return compare()


def compare():
    """Compare every output with the checksums the kit shipped with."""
    print()
    print("== сверка с SHA256SUMS.txt ==")

    if not os.path.exists(SUMS):
        print("   нет %s, сверять не с чем" % SUMS)
        print()
        print("Сборка закончена, файлы в %s" % OUT)
        return 0

    wanted = {}
    for line in open(SUMS, encoding="ascii"):
        line = line.strip()
        if line:
            digest, name = line.split("  ", 1)
            wanted[name] = digest

    bad = 0
    for name, digest in sorted(wanted.items()):
        path = os.path.join(OUT, name.replace("/", os.sep))
        if not os.path.exists(path):
            print("   ПРОПУЩЕН  %s" % name)
            bad += 1
            continue
        got = sha256(path)
        if got == digest:
            print("   совпадает %s" % name)
        else:
            print("   ДРУГОЙ    %s" % name)
            print("             ожидался %s" % digest)
            print("             получен  %s" % got)
            bad += 1

    print()
    if bad:
        print("ИТОГ: %d файлов не совпало с выпущенными." % bad)
        print("Значит исходники в этом наборе не воспроизводят то, что")
        print("лежит рядом. Это повод разобраться, а не проигнорировать.")
        return 1

    print("ИТОГ: все %d файлов совпали с выпущенными побайтно." % len(wanted))
    print("Сборка из этого набора воспроизводит релиз полностью.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
