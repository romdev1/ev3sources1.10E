#!/usr/bin/env python3
"""Run every check in one go and print a single summary.

Each check is a separate script with its own exit code.  The mandatory
ones must all pass; verify_original.py is informational: it reports
modules whose official text is missing the functions that 1.10E added,
and those are exactly the functions reconstructed/ supplies, so its
non-zero exit is expected and does not fail the run.

Usage:  python tools/check_all.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))

MANDATORY = [
    ("syntax.py", "разбор C"),
    ("lint.py", "структура"),
    ("check_comments.py", "комментарии"),
    ("check_braces.py", "скобки"),
    ("check_packets.py", "пакеты"),
    ("check_uart.py", "UART"),
    ("check_makecode.py", "MakeCode"),
    ("coverage.py", "покрытие"),
    ("verify_opcodes.py", "таблица опкодов"),
    ("verify_data.py", "таблицы данных"),
    ("verify_mods.py", "правки образа"),
]

#  Checks that only make sense once the release folder has been built.
#  The third field is the file whose presence means "there is something to
#  check"; the images themselves are generated and not kept in git.
IF_PRESENT = [
    ("verify_release.py", "папка release/", "release/ev3-custom.bin"),
]

INFORMATIONAL = [
    ("verify_original.py", "официальный текст"),
    ("compare_signatures.py", "сигнатуры"),
]


def run(script, extra=()):
    path = os.path.join(HERE, script)
    proc = subprocess.run([sys.executable, path] + list(extra),
                          capture_output=True, text=True,
                          encoding="utf8", errors="replace")
    return proc.returncode, proc.stdout + proc.stderr


def makecode_target():
    """Check the built image when there is one, else the extracted tree.

    The image is the real deliverable: it is what gets flashed, and it is
    where a rebuild could lose MakeCode without the rootfs noticing.
    """
    image = os.path.join(os.path.dirname(HERE), "firmware",
                         "ev3-custom.bin")
    return [image] if os.path.exists(image) else ["--rootfs"]


def tail(text, lines=3):
    rows = [r for r in text.splitlines() if r.strip()]
    return rows[-lines:] if rows else [""]


def main():
    print("=== обязательные ===")
    failed = []

    for script, label in MANDATORY:
        extra = makecode_target() if script == "check_makecode.py" else []
        code, out = run(script, extra)
        status = "ок" if code == 0 else "ОШИБКА"
        print("%-22s %-16s %s" % (script, label, status))
        if code != 0:
            failed.append((script, out))

    for script, label, marker in IF_PRESENT:
        if not os.path.exists(os.path.join(os.path.dirname(HERE), marker)):
            print("%-22s %-16s пропущено (нет %s)" % (script, label, marker))
            continue
        code, out = run(script)
        status = "ок" if code == 0 else "ОШИБКА"
        print("%-22s %-16s %s" % (script, label, status))
        if code != 0:
            failed.append((script, out))

    print()
    print("=== справочные ===")

    for script, label in INFORMATIONAL:
        code, out = run(script)
        note = "ок" if code == 0 else "есть расхождения"
        print("%-22s %-16s %s" % (script, label, note))
        for row in tail(out, 2):
            print("    " + row)

    print()
    print("Расхождения в verify_original.py ожидаемы: это модули, где")
    print("1.10E добавила функции, которых нет в официальном тексте. Они")
    print("восстановлены в reconstructed/, а coverage.py считает их вместе.")
    print()
    print("compare_signatures.py показывает, где сигнатура реконструкции")
    print("ещё расходится с официальной. Параметры уже приведены скриптом")
    print("fix_signatures.py; остались структурные случаи — обработчики")
    print("прерываний (irqreturn_t, два аргумента) и таймеров (enum")
    print("hrtimer_restart), где реконструкция писала int.")
    print()

    if failed:
        for script, out in failed:
            print("== %s ==" % script)
            for row in tail(out, 12):
                print("   " + row)
            print()
        print("ИТОГ: провалено проверок: %d" % len(failed))
        return 1

    print("ИТОГ: все обязательные проверки прошли.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
