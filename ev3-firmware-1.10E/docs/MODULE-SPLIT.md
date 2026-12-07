# Что брать из официального кода, а что восстанавливать

Разбивка по модулям, которые в 1.10E изменились. Решение принято по
таблицам символов бинарников, а не по строкам: отладочные `printk`
в 1.10E вырезаны, и сверка по строкам помечает изменённой почти
каждую функцию.

| модуль | всего | из оригинала | только 1.10E | только 1.04 |
|---|---:|---:|---:|---:|
| `libc_ui` | 97 | 96 | 1 | 3 |
| `libc_com` | 372 | 358 | 14 | 9 |
| `libc_input` | 56 | 54 | 2 | 5 |
| `libc_memory` | 59 | 58 | 1 | 1 |
| `d_uart` | 114 | 63 | 51 | 30 |
| `d_usbdev` | 99 | 40 | 59 | 10 |
| `d_pwm` | 54 | 52 | 2 | 4 |
| `d_analog` | 29 | 27 | 2 | 7 |
| `d_iic` | 14 | 12 | 2 | 5 |
| `d_sound` | 14 | 12 | 2 | 5 |
| `d_ui` | 11 | 9 | 2 | 2 |
| `d_power` | 9 | 7 | 2 | 2 |
| `d_bt` | 10 | 8 | 2 | 4 |
| `d_usbhost` | 6 | 4 | 2 | 2 |

«из оригинала» — функция есть и в 1.04, и в 1.10E: официальный текст
годится как спецификация (с поправкой на снятые отладочные строки).

«только 1.10E» — в официальном дереве отсутствует: это надо брать из
`reconstructed/`.

## `libc_ui`

### Только в 1.10E — восстанавливать (1 функций, 3516 байт)

| функция | байт |
|---|---:|
| `new_bat_temp` | 3516 |

### Только в 1.04 — в 1.10E удалено (3)

`cUiCheckPower`, `cUiExitTemp`, `cUiInitTemp`

## `libc_com`

### Только в 1.10E — восстанавливать (14 функций, 1748 байт)

| функция | байт |
|---|---:|
| `cWiFiTransmitBeacon` | 352 |
| `cWiFiClearConnectFlags` | 252 |
| `cWiFiClearAll` | 252 |
| `cComSystemReplyError` | 216 |
| `libusb_fill_interrupt_transfer` | 140 |
| `hci_set_bit` | 100 |
| `hci_filter_set_ptype` | 80 |
| `cComGetUsbStatus` | 60 |
| `hci_filter_set_event` | 56 |
| `bacmp` | 52 |
| `sdp_set_browse_groups` | 52 |
| `sdp_set_service_classes` | 52 |
| `bacpy` | 44 |
| `hci_filter_clear` | 40 |

### Только в 1.04 — в 1.10E удалено (9)

`cComShow`, `cWiFiClearExceptZero`, `getComInstance`, `os_daemon`, `os_free`, `os_malloc`, `os_realloc`, `os_strdup`, `setComInstance`

## `libc_input`

### Только в 1.10E — восстанавливать (2 функций, 712 байт)

| функция | байт |
|---|---:|
| `cInputChangeTypeData` | 500 |
| `cInputInsertTypeDataFile` | 212 |

### Только в 1.04 — в 1.10E удалено (5)

`cInputPrintLine`, `cInputShowTypeData`, `cInputSimulate`, `getInputInstance`, `setInputInstance`

## `libc_memory`

### Только в 1.10E — восстанавливать (1 функций, 56 байт)

| функция | байт |
|---|---:|
| `cMemoryFree` | 56 |

### Только в 1.04 — в 1.10E удалено (1)

`cMemoryMalloc`

## `d_uart`

### Только в 1.10E — восстанавливать (51 функций, 12300 байт)

| функция | байт |
|---|---:|
| `init_module` | 1004 |
| `arm_to_pru_intr_init` | 988 |
| `pru_set_ram_data` | 928 |
| `suart_intr_clrmask` | 600 |
| `suart_intr_setmask` | 584 |
| `pru_softuart_setconfig` | 568 |
| `pru_softuart_open` | 528 |
| `pru_softuart_read_data` | 432 |
| `pru_softuart_init` | 420 |
| `suart_mcasp_config` | 344 |
| `cleanup_module` | 336 |
| `pru_softuart_getconfig` | 320 |
| `pru_softuart_setbaud` | 320 |
| `suart_mcasp_rx_baud_set` | 312 |
| `pru_softuart_setdatabits` | 308 |
| `pru_softuart_read` | 276 |
| `pru_softuart_write` | 252 |
| `pru_softuart_clrRxFifo` | 232 |
| `pru_softuart_get_isrstatus` | 224 |
| `pru_softuart_stopReceive` | 216 |
| `suart_intr_getmask` | 200 |
| `pru_softuart_clrRxStatus` | 172 |
| `pru_softuart_clrTxStatus` | 164 |
| `pru_softuart_deinit` | 156 |
| `pru_enable` | 148 |
| `pru_disable` | 144 |
| `suart_arm_to_pru_intr` | 136 |
| `pru_softuart_getRxDataLen` | 132 |
| `pru_softuart_getRxStatus` | 132 |
| `pru_softuart_getTxStatus` | 124 |
| `pru_softuart_getTxDataLen` | 124 |
| `suart_pru_to_host_intr_enable` | 124 |
| `suart_mcasp_tx_baud_set` | 116 |
| `pru_intr_clr_isrstatus` | 112 |
| `pru_load` | 108 |
| `suart_mcasp_psc_enable` | 100 |
| `suart_mcasp_psc_disable` | 100 |
| `pru_waitForHalt` | 96 |
| `pru_run` | 80 |
| `pru_ram_write_data_4byte` | 80 |
| `pru_ram_read_data_4byte` | 80 |
| `pru_softuart_close` | 68 |
| `suart_asp_baud_set` | 60 |
| `pru_ram_read_data` | 60 |
| `pru_ram_write_data` | 60 |
| `suart_mcasp_reset` | 52 |
| `pru_set_fifo_timeout` | 52 |
| `suart_asp_serializer_deactivate` | 44 |
| `suart_mcasp_tx_serialzier_set` | 36 |
| `pru_mcasp_deinit` | 28 |
| `pru_softuart_pending_tx_request` | 20 |

### Только в 1.04 — в 1.10E удалено (30)

`Device1Exit`, `Device1Init`, `Device2Exit`, `Device2Init`, `Uart1Init`, `Uart1ReadData`, `Uart1Setup`, `Uart1Write`, `Uart2Init`, `Uart2ReadData`, `Uart2Setup`, `Uart2Write`, `Uart3Flush`, `Uart3Init`, `Uart3PortDisable`, `Uart3PortEnable`, `Uart3ReadData`, `Uart3Setup`, `Uart3Write`, `Uart4Flush`, `Uart4Init`, `Uart4PortDisable`, `Uart4PortEnable`, `Uart4ReadData`, `Uart4Setup`, `Uart4Write`, `UartPortReadData`, `UartWrite`, `omapl_pru_rx_chars`, `suart_get_duplex`

## `d_usbdev`

### Только в 1.10E — восстанавливать (59 функций, 23304 байт)

| функция | байт |
|---|---:|
| `fsg_main_thread` | 6436 |
| `composite_setup` | 2516 |
| `handle_exception` | 1604 |
| `do_write` | 1444 |
| `do_set_interface` | 932 |
| `do_read` | 876 |
| `check_command` | 820 |
| `fsg_lun_open` | 816 |
| `usb_ep_autoconfig` | 544 |
| `send_status` | 432 |
| `usb_gadget_get_string` | 420 |
| `composite_unbind` | 404 |
| `do_mode_sense` | 348 |
| `fsg_setup` | 292 |
| `start_transfer` | 252 |
| `f_rudolf_bind` | 248 |
| `fsg_store_file` | 236 |
| `bulk_out_complete` | 236 |
| `fsg_store_ro` | 224 |
| `fsg_bind` | 220 |
| `bulk_in_complete` | 220 |
| `init_module` | 204 |
| `fsg_common_release` | 192 |
| `halt_bulk_in_endpoint` | 172 |
| `raise_exception` | 168 |
| `fsg_show_file` | 156 |
| `store_cdrom_address` | 156 |
| `usb_copy_descriptors` | 152 |
| `composite_resume` | 148 |
| `composite_suspend` | 148 |
| `usb_gadget_config_buf` | 144 |
| `ep0_queue` | 132 |
| `fsg_store_active` | 132 |
| `sleep_thread` | 128 |
| `Device1Ioctl` | 128 |
| `cleanup_module` | 116 |
| `do_set_config` | 116 |
| `enable_endpoint` | 112 |
| `alloc_request` | 108 |
| `usb_descriptor_fillbuf` | 104 |
| `fsg_disable` | 100 |
| `string_override` | 92 |
| `fsg_set_halt` | 92 |
| `usb_ep_autoconfig_reset` | 76 |
| `fsg_set_alt` | 72 |
| `fsg_unbind` | 64 |
| `usb_find_endpoint` | 64 |
| `fsg_show_ro` | 64 |
| `fsg_lun_fsync_sub` | 60 |
| `fsg_lun_close` | 60 |
| `wakeup_thread` | 56 |
| `isActive` | 48 |
| `fsg_show_active` | 44 |
| `do_mode_select` | 44 |
| `exception_in_progress` | 40 |
| `fsg_ep_desc` | 32 |
| `f_rudolf_unbind` | 24 |
| `fsg_lun_from_dev` | 20 |
| `fsg_lun_release` | 16 |

### Только в 1.04 — в 1.10E удалено (10)

`Device1Exit`, `Device1Init`, `config_buf`, `config_desc`, `dUsbExit`, `dUsbInit`, `device_qual`, `func_to_rudolf`, `get_string`, `set_config`

## `d_pwm`

### Только в 1.10E — восстанавливать (2 функций, 2192 байт)

| функция | байт |
|---|---:|
| `init_module` | 1824 |
| `cleanup_module` | 368 |

### Только в 1.04 — в 1.10E удалено (4)

`Device1Exit`, `Device1Init`, `Device2Exit`, `Device2Init`

## `d_analog`

### Только в 1.10E — восстанавливать (2 функций, 1344 байт)

| функция | байт |
|---|---:|
| `init_module` | 1068 |
| `cleanup_module` | 276 |

### Только в 1.04 — в 1.10E удалено (7)

`CtoH`, `Device1Exit`, `Device1Init`, `Device2Exit`, `Device2Init`, `Device3Exit`, `Device3Init`

## `d_iic`

### Только в 1.10E — восстанавливать (2 функций, 732 байт)

| функция | байт |
|---|---:|
| `init_module` | 576 |
| `cleanup_module` | 156 |

### Только в 1.04 — в 1.10E удалено (5)

`Device1Exit`, `Device1Init`, `IicPortBusy`, `IicPortEnable`, `IicWrite`

## `d_sound`

### Только в 1.10E — восстанавливать (2 функций, 712 байт)

| функция | байт |
|---|---:|
| `init_module` | 540 |
| `cleanup_module` | 172 |

### Только в 1.04 — в 1.10E удалено (5)

`Device1Exit`, `Device1Init`, `Device1TimerExit`, `Device1TimerInit8KHz`, `Device1TimerInitDuration`

## `d_ui`

### Только в 1.10E — восстанавливать (2 функций, 740 байт)

| функция | байт |
|---|---:|
| `init_module` | 556 |
| `cleanup_module` | 184 |

### Только в 1.04 — в 1.10E удалено (2)

`Device1Exit`, `Device1Init`

## `d_power`

### Только в 1.10E — восстанавливать (2 функций, 472 байт)

| функция | байт |
|---|---:|
| `init_module` | 320 |
| `cleanup_module` | 152 |

### Только в 1.04 — в 1.10E удалено (2)

`Device1Exit`, `Device1Init`

## `d_bt`

### Только в 1.10E — восстанавливать (2 функций, 596 байт)

| функция | байт |
|---|---:|
| `init_module` | 444 |
| `cleanup_module` | 152 |

### Только в 1.04 — в 1.10E удалено (4)

`Device1Exit`, `Device1Init`, `Device2Exit`, `Device2Init`

## `d_usbhost`

### Только в 1.10E — восстанавливать (2 функций, 88 байт)

| функция | байт |
|---|---:|
| `init_module` | 60 |
| `cleanup_module` | 28 |

### Только в 1.04 — в 1.10E удалено (2)

`Device1Exit`, `Device1Init`

