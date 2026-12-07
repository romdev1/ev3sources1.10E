import glob
import os
import re

bad = 0
for p in sorted(glob.glob("reconstructed/*.c")):
    s = open(p, encoding="utf8").read()
    s = re.sub(r"/\*.*?\*/", "", s, flags=re.S)
    s = re.sub(r"//[^\n]*", "", s)
    s = re.sub(r'"(?:\\.|[^"\\])*"', '""', s)
    s = re.sub(r"'(?:\\.|[^'\\])*'", "'x'", s)
    o, c = s.count("{"), s.count("}")
    par = s.count("(") - s.count(")")
    flag = "" if (o == c and par == 0) else "  <-- CHECK"
    if flag:
        bad += 1
    print("%-20s braces %d/%d  parens %+d%s" % (os.path.basename(p), o, c, par, flag))
print()
print("files needing review:", bad)
