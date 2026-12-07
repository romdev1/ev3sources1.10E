"""A small sanity linter for the reconstructed sources.

It catches the mistakes that actually happened while writing them:

  * the same function defined twice in one file (this happened in uf2d.c
    when it grew in several passes),
  * a function that is called but neither defined, declared, nor part of
    libc,
  * a static function that is never used,
  * a file with no functions at all.

It is not a compiler: no type checking, no preprocessor.  It is a cheap
way to catch structural mistakes without a cross toolchain.

Usage:  python tools/lint.py
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "reconstructed")

#  Functions and macros provided by the C library and the kernel headers.
LIBC = set("""
printf fprintf sprintf snprintf vprintf vfprintf vsprintf vsnprintf asprintf
vasprintf puts fputs putchar fputc fopen fclose fread fwrite fseek ftell
rewind fflush fgets fgetc getc ungetc feof ferror ftruncate fileno fdopen
sscanf scanf fscanf strtol strtoul strtod atoi atol atof rand srand
malloc calloc realloc free abort exit _exit atexit getenv system
strlen strcpy strncpy strcat strncat strcmp strncmp strchr strrchr strstr
strtok strdup strerror strspn strcspn memcpy memmove memset memcmp memchr
open close read write lseek ioctl unlink remove rename mkdir rmdir chmod
chown stat lstat fstat opendir readdir closedir scandir alphasort
socket socketpair bind listen accept connect send sendto recv recvfrom
shutdown setsockopt getsockopt select poll fcntl getpid getppid getuid
geteuid fork vfork execv execve execl execlp wait waitpid kill raise signal
alarm sleep usleep nanosleep time localtime localtime_r gmtime mktime
strftime clock_gettime gettimeofday settimeofday daemon syslog openlog
closelog setmntent getmntent endmntent statvfs sync syncfs mount umount
pthread_create pthread_join pthread_mutex_lock pthread_mutex_unlock
dlopen dlsym dlclose toupper tolower isalpha isdigit isspace isprint
isalnum isxdigit qsort bsearch abs labs floor ceil round sqrt pow exp log
log10 sin cos tan asin acos atan fmod sinf cosf tanf asinf acosf atanf
sqrtf powf expf logf log10f floorf ceilf fmodf htons htonl ntohs ntohl
inet_addr inet_ntoa hci_get_route hci_open_dev hci_close_dev
sdp_connect sdp_close dbus_bus_get dbus_connection_send
__assert_fail __stack_chk_fail
""".split())

#  Kernel macros that look like calls.
KERNEL = set("""
module_init module_exit module_param MODULE_LICENSE MODULE_AUTHOR
MODULE_DESCRIPTION EXPORT_SYMBOL EXPORT_SYMBOL_GPL printk KERN_INFO
KERN_ERR KERN_WARNING KERN_DEBUG kmalloc kzalloc kfree vmalloc vfree
copy_to_user copy_from_user access_ok ioremap iounmap readl writel
readb writeb readw writew clk_get clk_put clk_enable clk_disable
request_irq free_irq enable_irq disable_irq local_irq_save local_irq_restore
spin_lock spin_unlock spin_lock_irqsave spin_unlock_irqrestore
mutex_lock mutex_unlock init_timer del_timer add_timer mod_timer
hrtimer_init hrtimer_start hrtimer_cancel hrtimer_forward
class_create device_create device_destroy class_destroy
cdev_init cdev_add cdev_del register_chrdev unregister_chrdev
alloc_chrdev_region unregister_chrdev_region
misc_register misc_deregister platform_driver_register
platform_driver_unregister usb_register usb_deregister
usb_ep_autoconfig usb_ep_autoconfig_reset usb_add_function
usb_remove_function usb_function_activate usb_function_deactivate
usb_gadget_get_string usb_descriptor_fillbuf usb_copy_descriptors
usb_gadget_config_buf usb_string_id config_ep_by_speed
__copy_from_user __copy_to_user __memzero
GPx_y get_time down_trylock remap_pfn_range dev_driver_string
libusb_init libusb_exit libusb_open libusb_close libusb_claim_interface
libusb_release_interface libusb_bulk_transfer libusb_interrupt_transfer
libusb_get_device_list libusb_free_device_list libusb_get_device_descriptor
libusb_control_transfer libusb_set_configuration
""".split())

HEAD = re.compile(
    r"^[ \t]*(?:static[ \t]+|inline[ \t]+)?"
    r"(?:[A-Za-z_][\w \t\*]*?[ \t\*\n])?"
    r"([A-Za-z_]\w*)[ \t]*\n?[ \t]*\([^;{]*\)[ \t]*\n?[ \t]*\{", re.M)
CALL = re.compile(r"\b([A-Za-z_]\w*)\s*\(")

#  Words that the HEAD pattern also matches because a control statement
#  can be followed by a brace on the next line.
KEYWORDS = {"if", "else", "for", "while", "switch", "do", "return",
            "sizeof", "case", "default", "typedef", "struct", "union",
            "enum", "void", "const", "static", "unsigned", "signed", "int",
            "char", "short", "long", "float", "double"}


def mask(text):
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
            continue
        if text[i] in "\"'":
            q = text[i]
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == q:
                    j += 1
                    break
                j += 1
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
            continue
        i += 1
    return "".join(out)


def main():
    problems = 0
    files = sorted(f for f in os.listdir(SRC) if f.endswith(".c"))

    #  First pass: every function defined anywhere in the reconstruction
    #  or in the official sources.  A call to one of them is fine even if
    #  the file does not declare it, which is how the original code base
    #  is organised (one shared lms2012.h).
    everything = set()
    for base in (SRC, os.path.join(ROOT, "original")):
        if not os.path.isdir(base):
            continue
        for dirpath, _dirs, fs in os.walk(base):
            for f in fs:
                if not f.endswith(".c"):
                    continue
                text = open(os.path.join(dirpath, f), encoding="utf8",
                            errors="replace").read()
                text = text.replace("\r\n", "\n").replace("\r", "\n")
                for m in HEAD.finditer(mask(text)):
                    if m.group(1) not in KEYWORDS:
                        everything.add(m.group(1))

    for name in files:
        path = os.path.join(SRC, name)
        text = open(path, encoding="utf8", errors="replace").read()
        text = text.replace("\r\n", "\n").replace("\r", "\n")
        clean = mask(text)

        defined = []
        for m in HEAD.finditer(clean):
            if m.group(1) not in KEYWORDS:
                defined.append(m.group(1))

        #  1. duplicate definitions
        seen = {}
        for fn in defined:
            seen[fn] = seen.get(fn, 0) + 1
        dups = sorted(k for k, v in seen.items() if v > 1)

        #  2. calls that resolve to nothing.  Preprocessor lines are
        #  dropped first: "#define Name (Table + 0)" looks exactly like a
        #  call to the pattern below.
        body = "\n".join(ln for ln in clean.split("\n")
                         if not ln.lstrip().startswith("#"))

        declared = set(re.findall(r"\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*;",
                                  body))
        known = set(defined) | declared | everything | LIBC | KERNEL
        known |= KEYWORDS

        calls = set(CALL.findall(body))
        unknown = sorted(c for c in calls - known
                         if not c.isupper() and len(c) > 2)

        #  3. unused static functions
        statics = re.findall(r"^static[ \t]+[\w \t\*]*?([A-Za-z_]\w*)"
                             r"[ \t]*\n?[ \t]*\(", clean, re.M)
        unused = sorted(s for s in set(statics)
                        if len(re.findall(r"\b%s\s*\(" % s, clean)) < 2)

        issues = []
        if not defined:
            issues.append("нет ни одного определения функции")
        if dups:
            issues.append("дубликаты: " + ", ".join(dups))
        if unknown:
            issues.append("неизвестные вызовы: " + ", ".join(unknown[:8]))
        if unused:
            issues.append("неиспользуемые static: " + ", ".join(unused[:8]))

        if issues:
            problems += 1
            print("%-18s %3d функций" % (name, len(defined)))
            for i in issues:
                print("      " + i)
        else:
            print("%-18s %3d функций   ок" % (name, len(defined)))

    print()
    print("файлов с замечаниями:", problems)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
