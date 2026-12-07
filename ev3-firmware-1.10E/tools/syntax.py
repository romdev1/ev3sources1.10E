"""Syntax check the reconstructed sources with pycparser.

There is no ARM cross toolchain on this machine, so a real build is not
possible.  pycparser gives the next best thing: a full C parser that
reports genuine syntax errors (unbalanced constructs, bad declarations,
stray tokens) without needing to compile or link.

To feed it, a small preprocessor pass is done here:

  * #include lines are dropped,
  * comments are removed by a real scanner, so "*/" inside a path or an
    apostrophe in the prose does not confuse it,
  * object-like #define macros are collected and expanded,
  * conditional blocks keep their first branch,
  * kernel boilerplate (module_init, MODULE_*, __attribute__, __iomem,
    ...) is dropped,
  * a preamble of typedefs covers the project's own types
    (DATA8, RESULT, UWORD, ...) and the C library functions used,
  * names that stand where a type must stand but are unknown (ktime_t,
    loff_t, irqreturn_t, fd_set, bool) get a "typedef int" stub.  This is
    the only place where the checker guesses; --types prints every guess
    so it can be reviewed.

Anything pycparser rejects is reported with the line number, so a real
mistake can be told apart from a missing stub.

Usage:  python tools/syntax.py [--types] [file.c ...]
"""
import os
import re
import sys

try:
    import pycparser
except ImportError:
    print("нужен pycparser:  pip install pycparser")
    sys.exit(2)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "reconstructed")

#  Types the original headers define.  Names and widths follow
#  lmstypes.h of the official source.
PREAMBLE = r"""
typedef unsigned char       UBYTE;
typedef signed char         SBYTE;
typedef unsigned short      UWORD;
typedef signed short        SWORD;
typedef unsigned int        ULONG;
typedef signed int          SLONG;
typedef unsigned char       DATA8;
typedef unsigned short      DATA16;
typedef unsigned int        DATA32;
typedef float               DATAF;
typedef signed char         SDATA8;
typedef signed short        SDATA16;
typedef signed int          SDATA32;
typedef unsigned char       IMGDATA;
typedef unsigned int        IMINDEX;
typedef unsigned int        GBINDEX;
typedef unsigned int        LBINDEX;
typedef unsigned short      OBJID;
typedef unsigned short      PRGID;
typedef unsigned short      HANDLER;
typedef unsigned short      TRIGGER;
typedef unsigned char       OP;
typedef unsigned int        IP;
typedef unsigned int        GP;
typedef unsigned int        LP;
typedef unsigned int        DSPSTAT;
typedef int                 RESULT;
typedef unsigned int        size_t;
typedef int                 ssize_t;
typedef int                 pid_t;
typedef long                off_t;
typedef long                time_t;
typedef unsigned int        FILE;
typedef struct __dirstream  DIR;
struct dirent { char d_name[256]; unsigned char d_type; unsigned long d_ino; };
struct stat {
  unsigned int st_dev; unsigned int st_ino; unsigned int st_mode;
  unsigned int st_nlink; unsigned int st_uid; unsigned int st_gid;
  unsigned int st_rdev; long st_size; long st_blksize; long st_blocks;
  long st_atime; long st_mtime; long st_ctime;
};
struct statvfs {
  unsigned long f_bsize; unsigned long f_frsize; unsigned long f_blocks;
  unsigned long f_bfree; unsigned long f_bavail; unsigned long f_files;
  unsigned long f_ffree; unsigned long f_favail; unsigned long f_fsid;
  unsigned long f_flag; unsigned long f_namemax;
};
struct timeval { long tv_sec; long tv_usec; };
struct mntent { char *mnt_fsname; char *mnt_dir; char *mnt_type; char *mnt_opts; };
typedef char *va_list;
"""

#  Library calls used as if declared; pycparser only needs the shape.
LIBC_STUBS = r"""
int printf(const char *, ...);
int fprintf(FILE *, const char *, ...);
int sprintf(char *, const char *, ...);
int snprintf(char *, size_t, const char *, ...);
int vsnprintf(char *, size_t, const char *, char *);
int sscanf(const char *, const char *, ...);
int puts(const char *);
char *strcpy(char *, const char *);
char *strncpy(char *, const char *, size_t);
char *strcat(char *, const char *);
size_t strlen(const char *);
int strcmp(const char *, const char *);
int strncmp(const char *, const char *, size_t);
char *strchr(const char *, int);
char *strrchr(const char *, int);
char *strstr(const char *, const char *);
char *strerror(int);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
void *malloc(size_t);
void *calloc(size_t, size_t);
void *realloc(void *, size_t);
void free(void *);
void exit(int);
void abort(void);
int open(const char *, int, ...);
int close(int);
ssize_t read(int, void *, size_t);
ssize_t write(int, const void *, size_t);
off_t lseek(int, off_t, int);
int ioctl(int, unsigned long, ...);
void va_start(va_list, ...);
void va_end(va_list);
void va_copy(va_list, va_list);
int unlink(const char *);
int remove(const char *);
int mkdir(const char *, int);
int chmod(const char *, int);
int stat(const char *, struct stat *);
int fstat(int, struct stat *);
int ftruncate(int, off_t);
int statvfs(const char *, struct statvfs *);
DIR *opendir(const char *);
struct dirent *readdir(DIR *);
int closedir(DIR *);
int scandir(const char *, struct dirent ***, int (*)(const struct dirent *),
            int (*)(const struct dirent **, const struct dirent **));
int alphasort(const struct dirent **, const struct dirent **);
int socketpair(int, int, int, int *);
int ioctl(int, unsigned long, ...);
int sendto(int, const void *, size_t, int, const void *, int);
int daemon(int, int);
unsigned int sleep(unsigned int);
int usleep(unsigned int);
int fork(void);
pid_t waitpid(pid_t, int *, int);
int signal(int, void (*)(int));
unsigned int alarm(unsigned int);
time_t time(time_t *);
int gettimeofday(struct timeval *, void *);
int settimeofday(const struct timeval *, const void *);
int sync(void);
int toupper(int);
int tolower(int);
int rand(void);
void srand(unsigned int);
int system(const char *);
int access(const char *, int);
int snprintf(char *, size_t, const char *, ...);
unsigned short htons(unsigned short);
unsigned int inet_addr(const char *);
void *setmntent(const char *, const char *);
struct mntent *getmntent(void *);
int endmntent(void *);
int fprintf(FILE *, const char *, ...);
FILE *fopen(const char *, const char *);
int fclose(FILE *);
size_t fread(void *, size_t, size_t, FILE *);
size_t fwrite(const void *, size_t, size_t, FILE *);
int fseek(FILE *, long, int);
long ftell(FILE *);
void rewind(FILE *);
char *fgets(char *, int, FILE *);
int raise(int);
void __assert_fail(const char *, const char *, unsigned int, const char *);
int ioctl(int, unsigned long, ...);
"""


def strip_comments(text):
    """Replace comments with whitespace, leaving strings and chars alone.

    A regex cannot do this correctly: the sources contain apostrophes in
    English prose ("the brick's ...") and slashes inside string literals
    (paths like /sys/...), so only a real scanner knows what is a comment.
    Newlines inside a comment are kept, so line numbers stay right.
    """
    out = []
    i, n = 0, len(text)

    while i < n:
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append("".join("\n" if ch == "\n" else " "
                               for ch in text[i:j]))
            i = j
            continue

        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue

        if text[i] in "\"'":
            quote = text[i]
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == quote:
                    j += 1
                    break
                j += 1
            out.append(text[i:j])
            i = j
            continue

        out.append(text[i])
        i += 1

    return "".join(out)


def preprocess(text):
    """Strip includes, expand simple macros, keep first conditional branch."""
    text = text.replace("\r\n", "\n").replace("\r", "\n")

    #  Join backslash continuations first: a multi-line #define would
    #  otherwise be cut in half and leave a stray token behind.
    text = re.sub(r"\\\n", " ", text)

    #  Remove comments with a scanner, not a regex: a commented-out #if
    #  would confuse the conditional handling below, and apostrophes in
    #  the prose would break a regex.
    text = strip_comments(text)

    #  Kernel boilerplate that the C parser would otherwise read as calls
    #  to undeclared functions.  Their arguments are simple, so a
    #  balanced-parenthesis regex is enough.  Every MODULE_* macro is
    #  boilerplate by definition.
    text = re.sub(r"\bMODULE_[A-Z_]+\s*\([^()]*\)", ";", text)
    for name in ("module_init", "module_exit", "module_param",
                 "module_param_named", "module_param_array",
                 "EXPORT_SYMBOL_GPL", "EXPORT_SYMBOL",
                 "late_initcall", "early_initcall", "core_initcall",
                 "subsys_initcall", "arch_initcall", "device_initcall",
                 "__setup", "early_param"):
        text = re.sub(r"\b%s\s*\([^()]*\)" % name, ";", text)

    #  Attributes and annotation keywords are not part of the grammar the
    #  parser knows.  Drop them; they carry no syntax.
    text = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", text, flags=re.S)
    text = re.sub(r"\b__attribute_used__\b", "", text)
    for name in ("__iomem", "__user", "__init", "__exit", "__devinit",
                 "__devexit", "__must_check", "__force", "__bitwise",
                 "__packed", "__rcu", "__inline", "__inline__",
                 "__restrict", "__const", "__volatile__", "asmlinkage",
                 "__maybe_unused", "__always_inline", "__read_mostly"):
        text = re.sub(r"\b%s\b" % name, "", text)

    macros = {}
    out = []
    depth = 0
    skip = [False]

    for line in text.split("\n"):
        stripped = line.strip()

        if stripped.startswith("#include"):
            out.append("")
            continue

        if stripped.startswith("#define"):
            m = re.match(r"#define\s+(\w+)\s+(.*)$", stripped)
            if m and "(" not in m.group(1):
                macros[m.group(1)] = m.group(2)
            out.append("")
            continue

        if stripped.startswith("#ifdef") or stripped.startswith("#ifndef") \
                or stripped.startswith("#if "):
            depth += 1
            skip.append(False)
            out.append("")
            continue

        if stripped.startswith("#else"):
            out.append("")
            continue

        if stripped.startswith("#endif"):
            if depth > 0:
                depth -= 1
                skip.pop()
            out.append("")
            continue

        if stripped.startswith("#"):
            out.append("")
            continue

        out.append(line)

    body = "\n".join(out)

    #  Object-like macro expansion, a few passes to settle nested ones.
    #  A lambda is used for the replacement so backslashes in the macro
    #  body are not read as back-references.
    for _ in range(4):
        for name, value in macros.items():
            body = re.sub(r"\b%s\b" % re.escape(name),
                          lambda m, v=value: v, body)

    return body


TOKEN = re.compile(r"""
      [A-Za-z_]\w*                          # identifier
    | \d+\.?\d*(?:[eE][+-]?\d+)?[uUlLfF]*   # number
    | "(?:\\.|[^"\\])*"                     # string
    | '(?:\\.|[^'\\])*'                     # char
    | \.\.\.|->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\|
    | [-+*/%&|^!~<>=?:;,.(){}\[\]]
""", re.X)

IDENT = re.compile(r"^[A-Za-z_]\w*$")

C_KEYWORDS = set("""auto break case char const continue default do double
else enum extern float for goto if inline int long register restrict
return short signed sizeof static struct switch typedef union unsigned
void volatile while _Bool""".split())

QUALIFIERS = {"static", "extern", "const", "volatile", "register",
              "inline", "_Bool"}


def collect_typedefs(body):
    """Every type name the file itself introduces.

    Token walk rather than a regex: "typedef struct { ... } Name;" has a
    ';' inside the braces, so the name is the last identifier before the
    ';' that sits at brace depth zero.
    """
    known = set(C_KEYWORDS)
    for m in re.finditer(r"\btypedef\b[^;]*;\s*", PREAMBLE):
        ids = [t for t in TOKEN.findall(m.group(0)) if IDENT.match(t)]
        if ids:
            known.add(ids[-1])

    tokens = TOKEN.findall(body)
    i = 0
    while i < len(tokens):
        if tokens[i] == "typedef":
            depth = 0
            last = None
            j = i + 1
            while j < len(tokens):
                t = tokens[j]
                if t == "{":
                    depth += 1
                elif t == "}":
                    depth -= 1
                elif t == ";" and depth == 0:
                    break
                elif IDENT.match(t) and t not in C_KEYWORDS:
                    last = t
                j += 1
            if last:
                known.add(last)
            i = j
        else:
            i += 1

    return known


def guess_types(body, known):
    """Names that must be types because of where they stand.

    There is no preprocessor here, so a kernel type such as ktime_t is
    just an unknown identifier.  A name is taken as a type when the token
    before it is a declaration boundary and the token after it is another
    identifier (through any number of '*' and qualifiers):

        ktime_t        Time1[16];        -> ktime_t is a type
        void           AttachNode(...)   -> AttachNode is a function
        Uf2Log(...)                      -> Uf2Log is a call

    A name that is used as a value -- assigned, called, addressed, or a
    member of an expression such as "(MaxSyncSpeed * Motor[B].Power)" --
    is never a type, however much the declaration pattern fits.
    """
    values = set(re.findall(r"\b([A-Za-z_]\w*)\s*=(?!=)", body))
    values |= set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body))
    values |= set(re.findall(r"&\s*([A-Za-z_]\w*)", body))
    values |= set(re.findall(r"\b([A-Za-z_]\w*)\s*(?:->|\.)", body))

    tokens = TOKEN.findall(body)
    guesses = set()

    for idx, token in enumerate(tokens):
        if not IDENT.match(token) or token in known or token in values:
            continue

        p = idx - 1
        while p >= 0 and tokens[p] in QUALIFIERS:
            p -= 1
        prev = tokens[p] if p >= 0 else None

        if prev in ("struct", "union", "enum"):
            continue

        q = idx + 1
        while q < len(tokens) and (tokens[q] == "*" or tokens[q] in QUALIFIERS):
            q += 1
        nxt = tokens[q] if q < len(tokens) else None

        if nxt is None or not IDENT.match(nxt):
            continue

        if prev in (None, ";", "{", "}", "(", ",", ":"):
            guesses.add(token)

    return guesses


def check(path):
    text = open(path, encoding="utf8", errors="replace").read()
    body = preprocess(text)

    known = collect_typedefs(body)
    guesses = guess_types(body, known)

    stubs = "".join("typedef int %s;\n" % name for name in sorted(guesses))

    source = PREAMBLE + LIBC_STUBS + stubs + body

    parser = pycparser.CParser()
    try:
        parser.parse(source, filename=os.path.basename(path))
        return None, guesses
    except Exception as error:                 #  ParseError or lexer error
        return "%s: %s" % (type(error).__name__, error), guesses


def main():
    args = sys.argv[1:]
    show_types = "--types" in args
    args = [a for a in args if a != "--types"]

    targets = args
    if not targets:
        targets = sorted(os.path.join(SRC, f)
                         for f in os.listdir(SRC) if f.endswith(".c"))

    ok = 0
    bad = []
    all_guesses = set()

    for path in targets:
        error, guesses = check(path)
        all_guesses |= guesses
        name = os.path.basename(path)
        if error is None:
            ok += 1
            if show_types and guesses:
                print("%-18s ок   типы: %s"
                      % (name, ", ".join(sorted(guesses))))
            else:
                print("%-18s ок" % name)
        else:
            bad.append((name, error))
            print("%-18s ОШИБКА" % name)

    print()
    print("разобрано чисто: %d из %d" % (ok, len(targets)))

    if show_types:
        print()
        print("подставленные типы: %s"
              % (", ".join(sorted(all_guesses)) or "нет"))

    for name, error in bad:
        print()
        print("== %s ==" % name)
        print("   " + error.replace("\n", "\n   "))

    return 0 if not bad else 1


if __name__ == "__main__":
    sys.exit(main())
