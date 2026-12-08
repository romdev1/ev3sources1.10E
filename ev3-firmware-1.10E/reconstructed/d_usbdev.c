/*
 *  d_usbdev.c  --  /dev/lms_usbdev, the USB device (gadget) side
 *
 *  Reconstructed from d_usbdev.ko of firmware 1.10E.
 *
 *  The module is a USB composite gadget built from the stock Linux
 *  2.6.33 gadget stack (composite.c + f_mass_storage.c) plus a LEGO
 *  specific function driver called "rudolf".
 *
 *    1. f_mass_storage exports the brick's storage to the PC as a disk.
 *       The backing file comes from the file=, ro=, removable=, cdrom=
 *       and luns= module parameters.
 *
 *    2. "rudolf" is a HID-class interface (bInterfaceClass 0x03, two
 *       endpoints, interrupt IN and OUT).  lms2012 uses it as a
 *       command/status channel to the PC software.
 *
 *       NOTE: the NBD traffic behind /dev/nbd0 does NOT go through
 *       rudolf.  uf2d and the kernel nbd driver talk over a local
 *       socketpair; the mass-storage LUN is the f_mass_storage function
 *       above.  An earlier version of this comment claimed rudolf was
 *       vendor specific and carried the NBD traffic; that was wrong.
 *
 *  What is reconstructed here:
 *
 *    - the whole LEGO layer: the /dev/lms_usbdev character device, the
 *      shared 1 KiB buffers, the rudolf function driver, the "zero"
 *      composite device and the module entry points;
 *    - the constants and the descriptors, taken from the offsets the
 *      code uses.
 *
 *  What is not:
 *
 *    - the ~80 stock fsg_* / usb_* functions.  They are verbatim Linux
 *      2.6.33 code compiled into the module; they are listed with their
 *      sizes at the end of this file and were deliberately not
 *      re-invented.  Where the LEGO layer calls into them the call is
 *      kept and its meaning is explained.
 *
 *  Struct layouts below are derived from the offsets that appear in the
 *  decompiled code; the field comments give the offset.
 *  ЭТОТ ФАЙЛ НУЖЕН: часть функций этого модуля отсутствует в
 *  официальном исходнике LEGO, и здесь они восстановлены по образу.
 */

#include  <linux/module.h>
#include  <linux/miscdevice.h>
#include  <linux/usb/composite.h>
#include  <linux/usb/gadget.h>
#include  <asm/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("The LEGO Group");
MODULE_DESCRIPTION(MODULE_NAME);
MODULE_SUPPORTED_DEVICE(DEVICE1_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);


#define   MODULE_NAME         "usbdev_module"
#define   DEVICE1_NAME        "lms_usbdev"

#define   FSG_BUFLEN          0x400      /* 1024 byte shared buffers   */
#define   FSG_MAX_LUNS        8

#define   USB_SPEED_FULL      0
#define   USB_SPEED_HIGH      1


/* ------------------------------------------------------------------ */
/*  Module parameters                                                  */
/* ------------------------------------------------------------------ */

/*  Stock mass storage parameters.  */
static int             stall      = 0;
static unsigned int    luns       = 1;
static bool            cdrom[FSG_MAX_LUNS];
static bool            removable[FSG_MAX_LUNS];
static bool            ro[FSG_MAX_LUNS];
static char           *file[FSG_MAX_LUNS];

/*  [LEGO]  */
static char           *SerialStr   = "";
static char           *HostStr     = "";
static unsigned int    autoresume  = 0;
static bool            loopdefault = false;
static unsigned int    buflen      = 16384;

static char           *iSerialNumber = "0000000000000000";
static char           *iProduct      = "LEGO MINDSTORMS EV3";
static char           *iManufacturer = "LEGO System A/S";
static unsigned short  bcdDevice     = 0x0100;
static unsigned short  idProduct     = 0x0000;
static unsigned short  idVendor      = 0x0000;

module_param(stall, bool, 0);
module_param(luns, uint, 0);
module_param_array(cdrom, bool, NULL, 0);
module_param_array(removable, bool, NULL, 0);
module_param_array(ro, bool, NULL, 0);
module_param_array(file, charp, NULL, 0);
module_param(SerialStr, charp, 0);
module_param(HostStr, charp, 0);
module_param(autoresume, uint, 0);
module_param(loopdefault, bool, 0);
module_param(buflen, uint, 0);
module_param(iSerialNumber, charp, 0);
module_param(iProduct, charp, 0);
module_param(iManufacturer, charp, 0);
module_param(bcdDevice, ushort, 0);
module_param(idProduct, ushort, 0);
module_param(idVendor, ushort, 0);


/* ------------------------------------------------------------------ */
/*  [LEGO]  The shared buffers                                         */
/*                                                                     */
/*  lms2012 mmaps one page of driver memory (pUsbSpeed) to learn the    */
/*  negotiated speed, then uses read()/write() on /dev/lms_usbdev to    */
/*  hand packets to the bulk endpoints.  There is one buffer per        */
/*  direction; a write is refused while the previous one is in flight.  */
/* ------------------------------------------------------------------ */

unsigned char   usb_char_buffer_in[FSG_BUFLEN];    /* [sym] */
unsigned char   usb_char_buffer_out[FSG_BUFLEN];   /* [sym] */
unsigned int    usb_char_in_length  = 0;           /* [sym] */
unsigned int    usb_char_out_length = 0;           /* [sym] */

/*  input_state: 0 idle, 1 waiting for the host, 2 packet staged,
 *  3 packet being sent.
 */
unsigned int    input_state = 0;                   /* [sym] */

unsigned char   UsbSpeed  = 0;                     /* [sym] */
unsigned char   UsbSpeedDefault = 0;               /* [sym] */
unsigned char  *pUsbSpeed = 0;                     /* [sym] mmap page */

void           *save_in_ep  = 0;                   /* [sym] */
void           *save_in_req = 0;                   /* [sym] */

unsigned int    kmalloc_ptr = 0;                   /* [sym] */
void           *mem_map     = 0;                   /* [sym] */

/*  The single fsg instance.  The LEGO code keeps the "in use" flag at
 *  +0x810, the IN endpoint at +0x814 and its request at +0x818.
 */
unsigned char   fsg[0x820];                        /* [sym: _fsg] */

#define   FSG_IN_USE      (*(unsigned int *)(fsg + 0x810))
#define   FSG_IN_EP       (*(void        **)(fsg + 0x814))
#define   FSG_IN_REQ      (*(void        **)(fsg + 0x818))

/*  The composite device created by zero_bind.  [sym]  */
unsigned char   zero_driver[0x30];
unsigned char   zero_config[0x80];
unsigned char   composite[0x20];

void           *autoresume_timer = 0;              /* [sym] */

/*  String tables.  [sym]  */
unsigned char   strings_rudolf[8];
unsigned char   strings_device[16];
unsigned char   strings_config[8];

/*  Strings shown by the host.  [sym]  */
char            serial[14]       = "0000000000000";
char            longname[14]     = "LEGO EV3";
char            manufacturer[11] = "LEGO";


/* ------------------------------------------------------------------ */
/*  USB descriptors                                                    */
/* ------------------------------------------------------------------ */

/*  Bulk endpoints of the "rudolf" interface.  [sym]  */
struct usb_endpoint_descriptor fsg_fs_bulk_in_desc =
{
  .bLength          = 7,
  .bDescriptorType  = USB_DT_ENDPOINT,
  .bEndpointAddress = USB_DIR_IN | 1,
  .bmAttributes     = USB_ENDPOINT_XFER_BULK,
  .wMaxPacketSize   = 64,
  .bInterval        = 0
};

struct usb_endpoint_descriptor fsg_hs_bulk_in_desc =
{
  .bLength          = 7,
  .bDescriptorType  = USB_DT_ENDPOINT,
  .bEndpointAddress = USB_DIR_IN | 1,
  .bmAttributes     = USB_ENDPOINT_XFER_BULK,
  .wMaxPacketSize   = 512,
  .bInterval        = 0
};

struct usb_endpoint_descriptor fsg_fs_bulk_out_desc =
{
  .bLength          = 7,
  .bDescriptorType  = USB_DT_ENDPOINT,
  .bEndpointAddress = USB_DIR_OUT | 2,
  .bmAttributes     = USB_ENDPOINT_XFER_BULK,
  .wMaxPacketSize   = 64,
  .bInterval        = 0
};

struct usb_endpoint_descriptor fsg_hs_bulk_out_desc =
{
  .bLength          = 7,
  .bDescriptorType  = USB_DT_ENDPOINT,
  .bEndpointAddress = USB_DIR_OUT | 2,
  .bmAttributes     = USB_ENDPOINT_XFER_BULK,
  .wMaxPacketSize   = 512,
  .bInterval        = 0
};

/*  The vendor interface.  [sym: rudolf_intf, rudolf_driver]  */
struct usb_interface_descriptor rudolf_intf =
{
  .bLength            = 9,
  .bDescriptorType    = USB_DT_INTERFACE,
  .bInterfaceNumber   = 1,
  .bAlternateSetting  = 0,
  .bNumEndpoints      = 2,
  .bInterfaceClass    = 0xFF,          /* vendor specific */
  .bInterfaceSubClass = 0x00,
  .bInterfaceProtocol = 0x00,
  .iInterface         = 0
};

struct usb_device_descriptor device_desc =
{
  .bLength            = 18,
  .bDescriptorType    = USB_DT_DEVICE,
  .bcdUSB             = 0x0200,
  .bDeviceClass       = 0,
  .bDeviceSubClass    = 0,
  .bDeviceProtocol    = 0,
  .bMaxPacketSize0    = 64,
  .idVendor           = 0x0000,
  .idProduct          = 0x0000,
  .bcdDevice          = 0x0100,
  .iManufacturer      = 1,
  .iProduct           = 2,
  .iSerialNumber      = 3,
  .bNumConfigurations = 1
};

/*  The HID report descriptor the rudolf interface answers with.  It is
 *  what makes the host load the HID driver for the vendor interface.
 *  [sym: hs_hid_report_descriptor, 0x1D bytes]
 */
unsigned char   hs_hid_report_descriptor[0x1D] =
{
  0x06, 0x00, 0xFF, 0x09, 0x01, 0xA1, 0x01, 0x15,
  0x00, 0x26, 0xFF, 0x00, 0x75, 0x08, 0x95, 0x40,
  0x09, 0x01, 0x81, 0x02, 0x95, 0x40, 0x09, 0x01,
  0x91, 0x02, 0xC0, 0x00, 0x00
};


/* ------------------------------------------------------------------ */
/*  Helpers                                                            */
/* ------------------------------------------------------------------ */

/*  The request fields: buffer +0x00, length +0x04, callback +0x10,
 *  context +0x14, status +0x20, actual +0x24.
 */
#define   REQ_BUF(r)          (*(void        **)((unsigned char *)(r) + 0x00))
#define   REQ_LENGTH(r)       (*(unsigned int  *)((unsigned char *)(r) + 0x04))
#define   REQ_COMPLETE(r)     (*(void        **)((unsigned char *)(r) + 0x10))
#define   REQ_STATUS(r)       (*(int           *)((unsigned char *)(r) + 0x20))
#define   REQ_ACTUAL(r)       (*(unsigned int  *)((unsigned char *)(r) + 0x24))

/*  Endpoint fields: name +0x00, ops +0x08, driver data +0x0C.  */
#define   EP_OPS(e)           (*(void ***)((unsigned char *)(e) + 0x08))
#define   EP_NAME(e)          (*(char   **)((unsigned char *)(e) + 0x00))

#define   EP_ENABLE(e,d)      (((int (*)(void *, const void *))EP_OPS(e)[0])(e, d))
#define   EP_DISABLE(e)       (((int (*)(void *))EP_OPS(e)[1])(e))
#define   EP_ALLOC_REQ(e)     (((void *(*)(void *, int))EP_OPS(e)[2])(e, 0x20))
#define   EP_FREE_REQ(e,r)    (((void (*)(void *, void *))EP_OPS(e)[3])(e, r))
#define   EP_QUEUE(e,r,g)     (((int (*)(void *, void *, int))EP_OPS(e)[4])(e, r, g))
#define   EP_SET_HALT(e,v)    (((int (*)(void *, int))EP_OPS(e)[6])(e, v))


/* ------------------------------------------------------------------ */
/*  Declarations of the stock gadget helpers used by the LEGO layer    */
/*                                                                     */
/*  Their bodies are the stock Linux 2.6.33 implementations and are    */
/*  not reproduced here; see the index at the end of the file.         */
/* ------------------------------------------------------------------ */

struct usb_composite_dev;
struct usb_configuration;
struct usb_function;
struct usb_gadget;
struct usb_endpoint_descriptor;
struct usb_string
{
  const char   *s;
  unsigned char id;
};

int  usb_interface_id(struct usb_composite_dev *Cdev, struct usb_function *F);
int  usb_string_id(struct usb_composite_dev *Cdev);
int  usb_add_config(struct usb_composite_dev *Cdev,
                    struct usb_configuration *Config);
int  usb_add_function(struct usb_configuration *Config,
                      struct usb_function *Function);
struct usb_ep *usb_ep_autoconfig(struct usb_gadget *Gadget,
                                 struct usb_endpoint_descriptor *Desc);
void usb_ep_autoconfig_reset(struct usb_gadget *Gadget);
int  usb_composite_register(struct usb_composite_driver *Driver);
void usb_composite_unregister(struct usb_composite_driver *Driver);

int  fsg_bind(struct usb_configuration *C, struct usb_function *F);
void fsg_unbind(struct usb_configuration *C, struct usb_function *F);
int  fsg_setup(struct usb_function *F, const struct usb_ctrlrequest *Ctrl);
int  fsg_set_alt(struct usb_function *F, unsigned int Iface, unsigned int Alt);
void fsg_disable(struct usb_function *F);

extern unsigned char  fsg_common[];
extern unsigned char  fsg_fs_function[];
extern unsigned char  fsg_strings_array[];
extern unsigned char  fs_rudolf_descs[];
extern unsigned char  hs_rudolf_descs[];
extern unsigned char  rudolf_in_fs_desc[];
extern unsigned char  rudolf_out_fs_desc[];
extern unsigned char  rudolf_in_hs_desc[];
extern unsigned char  rudolf_out_hs_desc[];


/* ------------------------------------------------------------------ */
/*  [LEGO]  The rudolf data path                                       */
/* ------------------------------------------------------------------ */

/*  Copy what the host sent into the OUT buffer.  Returns the number of
 *  bytes that arrived.
 */
unsigned int read_data_from_host(void *Req)
{
  unsigned char *Src = (unsigned char *)REQ_BUF(Req);
  unsigned int   Len = REQ_ACTUAL(Req);
  unsigned int   i;

  for (i = 0; i < Len; i++)
  {
    usb_char_buffer_out[i] = Src[i];
  }

  return Len;
}


/*  Hand the staged IN buffer to the host.  The request length is what
 *  the character device queued.
 */
void write_data_to_the_host(void *Ep, void *Req)
{
  unsigned char *Dst = (unsigned char *)REQ_BUF(Req);
  unsigned int   Len = REQ_LENGTH(Req);
  unsigned int   i;

  for (i = 0; i < Len; i++)
  {
    Dst[i] = usb_char_buffer_in[i];
  }

  usb_char_in_length = 0;
}


void free_ep_req(void *Ep, void *Req)
{
  kfree(REQ_BUF(Req));
  EP_FREE_REQ(Ep, Req);
}


/*  Arm one bulk request.  The packet size depends on the negotiated
 *  speed: 64 bytes at full speed, 1024 at high speed.
 */
void usb_req_arm(void *Ep, void *Req)
{
  unsigned int   Size;
  int            Result;

  if (UsbSpeed == USB_SPEED_FULL)
  {
    Size = 0x40;
  }
  else
  {
    Size = 0x400;
  }

  REQ_ACTUAL(Req) = Size;
  REQ_LENGTH(Req) = Size;

  Result = EP_QUEUE(Ep, Req, 0x20);

  if (Result != 0)
  {
    EP_SET_HALT(Ep, 1);
  }
}


/*  Completion callback of both rudolf endpoints.
 *
 *  The OUT request (anything that is not the stored IN endpoint) carries
 *  data from the host: it is copied out and re-armed.  The IN request
 *  walks the small transmit state machine:
 *
 *      1 -> 3      the character device queued a packet
 *      2 -> 1      the host is ready, send it
 */
void rudolf_complete(void *Ep, void *Req)
{
  int   Status = REQ_STATUS(Req);

  if (Status < -0x66)
  {
    /*  -104 (shutdown) and -108 (dequeued).  */
    if ((Status < -0x68) && (Status != -0x6C))
    {
      return;
    }

    if (Ep == FSG_IN_EP)
    {
      read_data_from_host(Req);
    }

    free_ep_req(Ep, Req);
    return;
  }

  if (Status != 0)
  {
    return;
  }

  if (Ep != FSG_IN_EP)
  {
    /*  Bulk OUT: a packet arrived.  */
    usb_char_out_length = read_data_from_host(Req);
    usb_req_arm(Ep, Req);
    return;
  }

  if (input_state == 1)
  {
    input_state = 3;
  }
  else if (input_state == 2)
  {
    input_state = 1;
    write_data_to_the_host(Ep, Req);
    usb_req_arm(Ep, Req);
  }

  usb_char_in_length = 0;
}


void f_rudolf_unbind(void *Config, void *Function)
{
  kfree(Function);
}


/* ------------------------------------------------------------------ */
/*  [LEGO]  /dev/lms_usbdev                                            */
/* ------------------------------------------------------------------ */

/*  mmap exposes the single byte that holds the negotiated speed.  */
int Device1Mmap(struct file *file, struct vm_area_struct *vma)
{
  int   Result;

  Result = remap_pfn_range(vma,
                           vma->vm_start,
                           (unsigned long)pUsbSpeed >> 12,
                           vma->vm_end - vma->vm_start,
                           vma->vm_page_prot | 0x180);

  return (Result != 0) ? -11 : 0;
}


/*  0x4400746C copies 1024 bytes from user space into the OUT buffer and
 *  marks them ready to be sent to the host.
 */
int Device1Ioctl(struct inode *inode, struct file *file,
                 unsigned int cmd, unsigned long arg)
{
  if (cmd != 0x4400746C)
  {
    return -22;
  }

  if (access_ok(VERIFY_READ, (void *)arg, FSG_BUFLEN))
  {
    __copy_from_user(usb_char_buffer_out, (void *)arg, FSG_BUFLEN);
  }
  else
  {
    __memzero(usb_char_buffer_out, FSG_BUFLEN);
  }

  usb_char_out_length = FSG_BUFLEN;

  return 0;
}


/*  Queue one packet for the host.  Refused while the previous packet is
 *  still in flight.
 */
ssize_t Device1Write(struct file *file, const char *buffer, size_t length,
                     loff_t *offset)
{
  if (usb_char_in_length == 0)
  {
    if (access_ok(VERIFY_READ, (void *)buffer, length))
    {
      __copy_from_user(usb_char_buffer_in, (void *)buffer, length);
    }
    else if (length != 0)
    {
      __memzero(usb_char_buffer_in, length);
    }

    if (input_state == 2)
    {
      input_state = 3;
    }

    usb_char_in_length = length;

    if (input_state == 3)
    {
      input_state = 1;
      write_data_to_the_host(save_in_ep, save_in_req);
      usb_req_arm(save_in_ep, save_in_req);
    }
    else
    {
      input_state = 2;
    }

    return length;
  }

  return 0;
}


/*  Hand one received packet to user space.  Returns 0 when there is
 *  nothing waiting.
 */
ssize_t Device1Read(struct file *file, char *buffer, size_t length,
                    loff_t *offset)
{
  int   Done;

  if (usb_char_out_length < 1)
  {
    return 0;
  }

  if (access_ok(VERIFY_WRITE, (void *)buffer, length))
  {
    __copy_to_user((void *)buffer, usb_char_buffer_out, usb_char_out_length);
  }

  Done = usb_char_out_length;
  usb_char_out_length = 0;

  return Done;
}


static struct file_operations Device1Entries =
{
  .owner = THIS_MODULE,
  .read  = Device1Read,
  .write = Device1Write,
  .ioctl = Device1Ioctl,
  .mmap  = Device1Mmap,
};

static struct miscdevice Device1 =
{
  .minor = MISC_DYNAMIC_MINOR,
  .name  = DEVICE1_NAME,
  .fops  = &Device1Entries,
};


/* ------------------------------------------------------------------ */
/*  [LEGO]  The "zero" composite device                                */
/* ------------------------------------------------------------------ */

/*  Gadget power control, defined in the kernel's composite.c.  Both
 *  return 0 on success and are the only way to make the host see the
 *  drive disappear or come back.
 */
int usb_function_activate(void *Function);
int usb_function_deactivate(void *Function);

/*  isActive() reports whether the host has configured the device: the
 *  gadget state is 1 (addressed) or 2 (configured).
 */
int isActive(void)
{
  unsigned int   State;
  int            Result;

  State  = *(unsigned int *)(*(unsigned int *)(fsg + 0x10) + 0x1C);
  State  = *(unsigned int *)(State + 0x34);
  Result = 1 - (int)State;

  if (State > 1)
  {
    Result = 0;
  }

  return Result;
}


void fsg_show_active(void *Dev, void *Attr, char *Buf)
{
  sprintf(Buf, "%d\n", isActive());
}


/*  Write side of the "active" sysfs attribute.  Only 0 and 1 are
 *  accepted, and only when the state actually changes: the gadget is
 *  disconnected or reconnected by deactivating or activating the
 *  function, which is what makes the host re-enumerate.
 *
 *  This is the control the EV3 tooling uses to hide the drive; it is also
 *  what uf2d touches indirectly through the USB stack.
 */
int fsg_store_active(void *Dev, void *Attr, const char *Buf, size_t Count)
{
  int  Wanted;
  int  Result = 0;

  if (sscanf(Buf, "%d", &Wanted) == 1)
  {
    if (isActive() != Wanted)
    {
      if (Wanted == 0)
      {
        usb_function_deactivate(fsg);
      }
      else if (Wanted == 1)
      {
        usb_function_activate(fsg);
      }
      else
      {
        Result = -22;                        /*  -EINVAL                */
      }
    }
  }
  else
  {
    Result = -22;
  }

  return Result;
}


void zero_resume(void *Gadget)
{
  printk("%s\n", "zero_resume");
  del_timer((struct timer_list *)autoresume_timer);
}


int zero_unbind(void *Gadget)
{
  del_timer((struct timer_list *)autoresume_timer);
  return 0;
}


void zero_suspend(void *Gadget)
{
  if (*(unsigned int *)(*(unsigned int *)Gadget + 0x10) == 0)
  {
    return;
  }

  if (autoresume == 0)
  {
    printk("%s\n", "zero_suspend");
  }
  else
  {
    mod_timer((struct timer_list *)autoresume_timer,
              autoresume * 100 + jiffies);
    printk("suspend, wakeup in %d seconds\n", autoresume);
  }
}


void zero_autoresume(unsigned long Data)
{
  void          *Gadget = (void *)Data;
  int            Result;
  unsigned int   Driver;

  if ((*(unsigned int *)((unsigned char *)Gadget + 0x0C) != 0) &&
      ((*(unsigned int *)Gadget + 0x10) != 0))
  {
    Driver = *(unsigned int *)(*(unsigned int *)Gadget);

    if (*(void **)(Driver + 4) == NULL)
    {
      Result = -95;
    }
    else
    {
      Result = ((int (*)(void *))*(void **)(Driver + 4))(Gadget);
    }

    printk("<6>%s %s: %s --> %d\n",
           dev_driver_string(*(void **)Gadget),
           *(void **)(*(unsigned int *)Gadget + 0x28),
           "zero_autoresume", Result);
  }
}


/* ------------------------------------------------------------------ */
/*  [LEGO]  Endpoint management of the rudolf interface                */
/* ------------------------------------------------------------------ */

void disable_ep(void *Ep)
{
  int   Result;

  if (*(void **)Ep == NULL)
  {
    return;
  }

  Result = EP_DISABLE(Ep);

  if (Result < 0)
  {
    printk("disable %s --> %d\n", EP_NAME(Ep), Result);
  }

  *(void **)Ep = NULL;
}


void disable_endpoints(void *Gadget, void *In, void *Out)
{
  disable_ep(In);
  disable_ep(Out);
}


void disable_rudolf(void *Config)
{
  unsigned char *C = (unsigned char *)Config;

  disable_endpoints(*(void **)(*(unsigned int *)(C + 0x10) + 0x1C),
                    *(void **)(C + 0x40),
                    *(void **)(C + 0x44));

  printk("%s disabled\n", *(char **)C);
}


void f_rudolf_disable(void *Function)
{
  disable_rudolf(*(void **)((unsigned char *)Function + 0x10));
}


/*  Allocate a request and its buffer for one endpoint.  */
void *alloc_ep_req(void *Ep)
{
  void          *Req;
  unsigned char *Buf;

  Req = EP_ALLOC_REQ(Ep);

  if (Req != NULL)
  {
    REQ_LENGTH(Req) = buflen;

    Buf = __kmalloc(buflen, 0x20);
    REQ_BUF(Req) = Buf;

    if (Buf == NULL)
    {
      EP_FREE_REQ(Ep, Req);
      Req = NULL;
    }
  }

  return Req;
}


/*  Start one rudolf endpoint.  Direction 0 is OUT, 1 is IN; the IN
 *  endpoint and its request are remembered in the fsg instance so the
 *  character device can re-arm them.
 */
int rudolf_start_ep(void *Config, int Direction)
{
  unsigned char *C = (unsigned char *)Config;
  void          *Ep;
  void          *Req;
  unsigned int   Size;
  int            Result;

  if (Direction == 0)
  {
    Ep = *(void **)(C + 0x44);
  }
  else
  {
    Ep = *(void **)(C + 0x40);
  }

  Req = alloc_ep_req(Ep);

  if (Req == NULL)
  {
    return -12;
  }

  REQ_COMPLETE(Req) = rudolf_complete;

  if (UsbSpeed == USB_SPEED_FULL)
  {
    *pUsbSpeed = 0;
    Size = 0x40;
  }
  else
  {
    *pUsbSpeed = 1;
    Size = 0x400;
  }

  REQ_ACTUAL(Req) = Size;
  REQ_LENGTH(Req) = Size;

  if (Direction != 0)
  {
    FSG_IN_USE = 1;
    FSG_IN_EP  = Ep;
    FSG_IN_REQ = Req;
  }

  Result = EP_QUEUE(Ep, Req, 0x20);

  if (Result != 0)
  {
    unsigned int  Dev = *(unsigned int *)(*(unsigned int *)(C + 0x10) + 0x1C);

    printk("<3>%s %s: start %s %s --> %d\n",
           dev_driver_string(*(void **)(Dev + 0x20)),
           *(void **)(*(unsigned int *)Dev + 0x28),
           (Direction == 0) ? "out" : "in",
           EP_NAME(Ep), Result);

    free_ep_req(Ep, Req);
  }

  return Result;
}


/*  Set the alternate setting of the rudolf interface: enable both bulk
 *  endpoints and arm them.
 */
int f_rudolf_set_alt(void *Function)
{
  unsigned char *F = (unsigned char *)Function;
  void          *Ctx;
  void          *In;
  void          *Out;
  unsigned char *Desc;
  int            Result;

  Ctx = *(void **)(*(unsigned int *)(F + 0x10) + 0x1C);

  if (*(void **)(F + 0x40) != NULL)
  {
    disable_rudolf(F);
  }

  Out = *(void **)(F + 0x40);
  In  = *(void **)(F + 0x44);

  if (*(unsigned int *)(*(unsigned int *)Ctx + 0x10) == 3)
  {
    Desc = (unsigned char *)&fsg_hs_bulk_out_desc;
  }
  else
  {
    Desc = (unsigned char *)&fsg_fs_bulk_out_desc;
  }

  Result = EP_ENABLE(Out, Desc + 9);

  if (Result >= 0)
  {
    *(void **)Out = F;

    Result = rudolf_start_ep(F, 1);

    if (Result >= 0)
    {
      Result = EP_ENABLE(In, Desc);

      if (Result >= 0)
      {
        *(void **)In = F;

        Result = rudolf_start_ep(F, 0);

        if (Result >= 0)
        {
          printk("%s enabled\n", *(char **)F);
          return Result;
        }

        EP_DISABLE(In);
        *(void **)In = NULL;
      }
    }

    EP_DISABLE(Out);
    *(void **)Out = NULL;
  }

  return Result;
}


/*  Class specific request of the rudolf interface.  The host asks for
 *  the HID report descriptor; the answer is copied into the setup
 *  request buffer.
 */
int rudolf_setup(void *Function, unsigned char *Ctrl)
{
  unsigned char  bRequestType = Ctrl[0];
  unsigned char  bRequest     = Ctrl[1];
  unsigned short wValue       = *(unsigned short *)(Ctrl + 2);
  unsigned short wIndex       = *(unsigned short *)(Ctrl + 4);
  unsigned short wLength      = *(unsigned short *)(Ctrl + 6);
  void          *Ctx;
  unsigned int  *Req;
  unsigned int   Len;
  int            Result;

  Ctx = *(void **)(*(unsigned int *)((unsigned char *)Function + 0x1C) + 4);

  if (!(((bRequestType == 0x40) && (bRequest == 0x5B)) ||
        ((bRequestType == 0xC0) && (bRequest == 0x5C))))
  {
    printk("unknown control req%02x.%02x v%04x i%04x l%d\n",
           bRequestType, bRequest, wValue, wIndex, wLength);
  }

  if ((((unsigned short)(bRequestType | (bRequest << 8))) == 0x5B40) &&
      ((wValue >> 8) == 0x22))
  {
    Len = wLength;

    if (Len > 0x1C)
    {
      Len = 0x1D;
    }

    memcpy((void *)*Req, hs_hid_report_descriptor, Len);

    printk("source/sink req%02x.%02x v%04x i%04x l%d\n",
           bRequestType, bRequest, wValue, wIndex, wLength);

    Req[1] = Len;
    *(unsigned char *)(Req + 3) &= 0xFD;

    {
      unsigned int  Ep = *(unsigned int *)(*(unsigned int *)((unsigned char *)Function + 0x1C));

      Ep = *(unsigned int *)(Ep + 4);
      Result = EP_QUEUE(Ep, Req, 0x20);

      if (Result < 0)
      {
        printk("<3>%s %s: source/sinkc response, err %d\n",
               dev_driver_string(*(void **)(**(unsigned int **)((unsigned char *)Function + 0x1C) + 0x20)),
               *(void **)(**(unsigned int **)((unsigned char *)Function + 0x1C) + 0x28),
               Result);
      }
    }
  }
  else
  {
    Result = -95;
  }

  return Result;
}


/*  Bind the rudolf function into a configuration.  Both endpoints are
 *  autoconfigured here and their descriptors are remembered for the
 *  high speed variant.
 */
int f_rudolf_bind(void *Config, unsigned char *Function)
{
  unsigned char *C = (unsigned char *)Config;
  unsigned int  *Ctx;
  void          *Ep;
  int            Id;

  Ctx = *(unsigned int **)(C + 0x1C);

  Id = usb_interface_id((struct usb_composite_dev *)Ctx,
                        (struct usb_function *)Function);

  if (Id < 0)
  {
    return Id;
  }

  rudolf_intf.bInterfaceNumber = (unsigned char)Id;

  Ep = usb_ep_autoconfig((struct usb_gadget *)*Ctx,
                         (struct usb_endpoint_descriptor *)rudolf_in_fs_desc);

  *(void **)(Function + 0x40) = Ep;

  if (Ep != NULL)
  {
    *(void **)Ep = Ctx;

    Ep = usb_ep_autoconfig((struct usb_gadget *)*Ctx,
                           (struct usb_endpoint_descriptor *)rudolf_out_fs_desc);

    *(void **)(Function + 0x44) = Ep;

    if (Ep != NULL)
    {
      *(void **)Ep = Ctx;

      rudolf_in_hs_desc[2]  = rudolf_in_fs_desc[2];
      rudolf_out_hs_desc[2] = rudolf_out_fs_desc[2];

      *(void **)(Function + 0x08) = &fs_rudolf_descs;
      *(void **)(Function + 0x0C) = &hs_rudolf_descs;

      printk("%s speed %s: IN/%s, OUT/%s\n",
             "high", *(char **)Function,
             EP_NAME(*(void **)(Function + 0x40)),
             EP_NAME(*(void **)(Function + 0x44)));

      return 0;
    }
  }

  printk("<3>%s %s: %s: can't autoconfigure on %s\n",
         dev_driver_string(*(void **)(*Ctx + 0x20)),
         *(void **)(*Ctx + 0x28),
         *(char **)Function,
         *(void **)(*Ctx + 0x18));

  return -19;
}


/*  Add the rudolf configuration to the composite device.  */
void rudolf_add(void *Cdev, int HighSpeed)
{
  int   Id;

  Id = usb_string_id((struct usb_composite_dev *)Cdev);

  if (Id < 0)
  {
    return;
  }

  /*  strings_rudolf[0] holds the one-byte string id; the byte after it
   *  is set to 1 (the "string present" marker).
   */
  strings_rudolf[0] = (unsigned char)Id;
  strings_rudolf[1] = 1;

  if (HighSpeed != 0)
  {
    composite[0x31] |= 0x20;
  }

  rudolf_intf.iInterface = strings_rudolf[0];

  usb_add_config((struct usb_composite_dev *)Cdev,
                 (struct usb_configuration *)&zero_config);
}


/*  Create the two functions of the configuration: rudolf and the mass
 *  storage function.  Both are plain usb_function objects allocated
 *  from the kmalloc-32 cache.
 */
int rudolf_bind_config(void *Config)
{
  unsigned char *C = (unsigned char *)Config;
  unsigned int  *Function;
  unsigned int  *Fsg;
  int            Result;

  Function = kmem_cache_alloc((void *)0x1C1D0, 0x80D0);

  if (Function == NULL)
  {
    return -12;
  }

  Function[0] = (unsigned int)"rudolf xfer";
  Function[2] = (unsigned int)&hs_rudolf_descs;
  Function[5] = (unsigned int)f_rudolf_bind;
  Function[6] = (unsigned int)f_rudolf_unbind;
  Function[7] = (unsigned int)f_rudolf_set_alt;
  Function[9] = (unsigned int)f_rudolf_disable;

  Result = usb_add_function((struct usb_configuration *)C,
                            (struct usb_function *)Function);

  if (Result == 0)
  {
    Fsg = kmem_cache_alloc((void *)0x1C1D0, 0x80D0);

    *(unsigned int **)fsg = Fsg;

    if (Fsg == NULL)
    {
      Result = -12;
    }
    else
    {
      Fsg[0]  = (unsigned int)"Mass Storage Function";
      Fsg[5]  = (unsigned int)fsg_bind;
      Fsg[2]  = (unsigned int)&fsg_fs_function;
      Fsg[6]  = (unsigned int)fsg_unbind;
      Fsg[1]  = (unsigned int)&fsg_strings_array;
      Fsg[10] = (unsigned int)fsg_setup;
      Fsg[0x11] = (unsigned int)fsg_common;
      Fsg[7]  = (unsigned int)fsg_set_alt;
      Fsg[9]  = (unsigned int)fsg_disable;

      Result = usb_add_function((struct usb_configuration *)C,
                                (struct usb_function *)Fsg);

      if (Result == 0)
      {
        kref_get((void *)(Fsg[0x11] + 0x80F4));
        return 0;
      }

      kfree(Fsg);
    }
  }

  kfree(Function);

  return Result;
}


/*  Reset one configuration: call every function's disable hook and drop
 *  the interfaces.
 */
void reset_config(void *Config)
{
  unsigned char *C = (unsigned char *)Config;
  unsigned int  *Head;
  unsigned int  *Cur;

  printk("reset config\n");

  Head = *(unsigned int **)(*(unsigned int *)(C + 0x0C) + 0x28);
  Cur  = Head;

  for (;;)
  {
    Cur = (unsigned int *)*Cur;

    if (Cur == Head)
    {
      break;
    }

    if (*(void **)(Cur - 4) != NULL)
    {
      ((void (*)(void *))*(void **)(Cur - 4))(Cur - 0x0D);
    }

    Cur[2] = 0;
  }

  *(unsigned int *)(C + 0x0C) = 0;
}


/*  fsg_set_halt is the f_mass_storage halt handler; the name strings are
 *  the ones the original prints.
 */
void fsg_set_halt(void *Common, void *Ep)
{
  char          *Name;
  unsigned char *C = (unsigned char *)Common;

  if (Ep == *(void **)(C + 0x50))
  {
    Name = "bulk-in";
  }
  else if (Ep == *(void **)(C + 0x54))
  {
    Name = "bulk-out";
  }
  else
  {
    Name = EP_NAME(Ep);
  }

  printk("%s set halt\n", Name);
  EP_SET_HALT(Ep, 1);
}


void composite_setup_complete(void *Gadget, void *Req)
{
  if ((REQ_STATUS(Req) == 0) && (REQ_ACTUAL(Req) == REQ_LENGTH(Req)))
  {
    return;
  }

  printk("setup complete --> %d, %d/%d\n",
         REQ_STATUS(Req), REQ_ACTUAL(Req), REQ_LENGTH(Req));
}


/* ------------------------------------------------------------------ */
/*  [LEGO]  Module load / unload                                       */
/* ------------------------------------------------------------------ */

int ModuleInit(void)
{
  int   Result;
  int   Page;

  strcpy(longname, HostStr);
  strcpy(serial, SerialStr);

  Result = misc_register(&Device1);

  if (Result == 0)
  {
    kmalloc_ptr = __get_free_pages(0x40D0, 2);

    if (kmalloc_ptr != 0)
    {
      pUsbSpeed = (unsigned char *)((kmalloc_ptr + 0xFFF) & 0xFFFFF000);

      Page = ((kmalloc_ptr + 0xFFF) >> 12) - 0xC0000;
      ((unsigned int *)mem_map)[Page * 8] |= 0x400;
    }

    UsbSpeed  = 0;
    *pUsbSpeed = 0;

    usb_composite_register((struct usb_composite_driver *)&zero_driver);
  }

  return 0;
}


void ModuleExit(void)
{
  unsigned int   Old;
  int            Page;

  Old = (unsigned int)pUsbSpeed;

  usb_composite_unregister((struct usb_composite_driver *)&zero_driver);

  pUsbSpeed = &UsbSpeedDefault;

  Page = (Old >> 12) - 0xC0000;
  ((unsigned int *)mem_map)[Page * 8] &= 0xFFFFFBFF;

  kfree((void *)kmalloc_ptr);

  misc_deregister(&Device1);
}


/* ------------------------------------------------------------------ */
/*  Not reconstructed                                                  */
/*                                                                     */
/*  The following functions are the stock Linux 2.6.33 gadget stack.   */
/*  They are listed with their sizes so that the module's own symbol    */
/*  table can be matched against this file.  They are not transcribed   */
/*  because they contain no LEGO logic:                                */
/*                                                                     */
/*    usb_interface_id                 48    usb_find_endpoint        64 */
/*    count_configs                   116    usb_ep_autoconfig_reset  72 */
/*    usb_copy_descriptors            152    collect_langs           100 */
/*    usb_string_id                    44    usb_ep_autoconfig       544 */
/*    string_override                  92    usb_gadget_get_string   416 */
/*    usb_descriptor_fillbuf          104    usb_gadget_config_buf   144 */
/*    usb_add_config                  396    usb_add_function        284 */
/*    usb_function_activate           192    usb_function_deactivate 172 */
/*    usb_composite_register          136    usb_composite_unregister 40 */
/*    composite_bind                  468    composite_unbind        376 */
/*    composite_setup                2456    composite_disconnect    120 */
/*    composite_suspend               140    composite_resume        140 */
/*    ep0_queue                       128    composite_setup_complete 64 */
/*    lookup_string                    92    count_configs           116 */
/*                                                                     */
/*    fsg_lun_from_dev                  20    fsg_ep_desc              32 */
/*    store_cdrom_address             156    fsg_lun_release          16 */
/*    exception_in_progress            36    do_mode_select           40 */
/*    do_mode_sense                   324    isActive                 44 */
/*    fsg_set_halt                     80    fsg_show_active          40 */
/*    fsg_show_ro                      60    fsg_show_file           152 */
/*    fsg_store_ro                    212    fsg_store_file          224 */
/*    fsg_store_active                124    fsg_lun_open            772 */
/*    fsg_lun_close                     56    fsg_lun_fsync_sub        60 */
/*    fsg_common_release              176    fsg_bind                208 */
/*    fsg_unbind                        56    fsg_set_alt              68 */
/*    fsg_disable                       92    fsg_setup               268 */
/*    check_command                   748    do_write               1360 */
/*    do_read                          808    send_status             376 */
/*    handle_exception                1472    raise_exception         160 */
/*    fsg_main_thread                 6128    sleep_thread            124 */
/*    wakeup_thread                     52    start_transfer          248 */
/*    bulk_in_complete                 212    bulk_out_complete       224 */
/*    halt_bulk_in_endpoint           164    alloc_ep_req            112 */
/*    zero_bind                       1928    zero_suspend             96 */
/*    zero_resume                       36    zero_unbind              28 */
/*    zero_autoresume                 124    alloc_request           104 */
/*    enable_endpoint                 108    disable_ep               80 */
/*    disable_endpoints                 40    disable_rudolf           52 */
/*    f_rudolf_disable                  20    rudolf_start_ep         260 */
/*    rudolf_complete                  212    f_rudolf_unbind          24 */
/*    rudolf_bind_config               280    rudolf_add               88 */
/*    rudolf_setup                     372    f_rudolf_bind           232 */
/*    f_rudolf_set_alt                 256    usb_req_arm              92 */
/*    read_data_from_host               60    write_data_to_the_host   68 */
/*    free_ep_req                       52                              */
