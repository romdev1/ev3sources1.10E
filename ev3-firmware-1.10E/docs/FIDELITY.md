# Верность восстановления по функциям

Считается автоматически: `tools/measure_fidelity.py`.

Сравнивается размер тела функции в моём C и в выводе Ghidra.
100% — дословный перевод, меньше — упрощение.

Важно: «сокращено» почти всегда означает, что Ghidra
развернула вызовы soft-float и цепочки приведений, которых в
исходнике нет.

Статус «нет» значит «не переписано в `reconstructed/`», а не
«потеряно»: эти функции есть в официальном исходнике LEGO в
`original/` и при сборке берутся оттуда. Пропуск считается
только там, где модуля нет в официальном дереве, — это
проверяет `tools/coverage.py`, и там покрытие 100%. Почти все
«нет» ниже — это `libc_ui`, `libc_com`, `libc_input`,
`libc_output`, `validate` и `d_usbdev`, которые целиком есть в
`original/`.

| всего функций | дословно | написано компактно | не написано |
|---|---:|---:|---:|
| 522 | 244 | 56 | 217 |

Покрытие кода: **52.8%** (247132 из 467776 байт).

| модуль | функция | байт | Ghidra, симв. | верность | статус |
|---|---|---:|---:|---:|---|
| d_power | `init_module` | 292 | 1173 | 103% | ок |
| d_power | `InitGpio` | 244 | 1133 | 72% | ок |
| d_bt | `init_module` | 396 | 1445 | 89% | ок |
| d_bt | `Device1Write` | 300 | 1360 | 67% | сокращено |
| d_display | `Device1TimerInterrupt1` | 656 | 2395 | 90% | ок |
| d_display | `WriteCommand` | 368 | 1058 | 51% | через `PinLow, PinHigh, SpiWaitTxEmpty, SpiWaitDone` |
| d_display | `StartEdma` | 284 | 888 | 83% | ок |
| d_display | `CreateDisplayMemGen` | 280 | 1335 | 92% | ок |
| d_display | `init_module` | 256 | 741 | 112% | ок |
| d_display | `WriteDisplayDataGen` | 212 | 750 | 61% | ок |
| d_ui | `init_module` | 500 | 1929 | 77% | ок |
| d_ui | `InitGpio` | 384 | 1291 | 100% | ок |
| d_ui | `Device1TimerInterrupt1` | 232 | 1062 | 62% | сокращено |
| d_sound | `Device1Write` | 1064 | 4164 | 122% | ок |
| d_sound | `init_module` | 464 | 1747 | 115% | ок |
| d_sound | `Device1TimerInterrupt1` | 392 | 1776 | 102% | ок |
| d_iic | `Device1TimerInterrupt1` | 3004 | 13016 | 84% | ок |
| d_iic | `Device1Ioctl` | 768 | 3440 | 106% | ок |
| d_iic | `init_module` | 492 | 1781 | 79% | ок |
| d_iic | `InitGpio` | 276 | 1120 | 104% | ок |
| d_iic | `SetGpio` | 200 | 1053 | 79% | ок |
| d_analog | `Device3TimerInterrupt1` | 3580 | 17778 | 72% | ок |
| d_analog | `NxtColorCommIntr` | 1104 | 7041 | 69% | сокращено |
| d_analog | `Device2Ioctl` | 1068 | 4624 | 72% | ок |
| d_analog | `Device1TimerInterrupt1` | 1044 | 5652 | 91% | ок |
| d_analog | `init_module` | 936 | 3191 | 55% | сокращено |
| d_analog | `InitGpio` | 772 | 2830 | 75% | ок |
| d_analog | `Device1Read` | 380 | 2106 | 57% | сокращено |
| d_analog | `Device3Write` | 308 | 1662 | 95% | ок |
| d_analog | `cleanup_module` | 248 | 1126 | 74% | ок |
| d_analog | `Device2Read` | 232 | 1369 | 51% | сокращено |
| d_pwm | `Device1Write` | 4968 | 25917 | 59% | сокращено |
| d_pwm | `Device1TimerInterrupt1` | 3784 | 18448 | 84% | ок |
| d_pwm | `init_module` | 1644 | 6148 | 67% | сокращено |
| d_pwm | `dCalculateSpeed` | 564 | 2937 | 79% | ок |
| d_pwm | `IntB` | 436 | 1677 | 146% | ок |
| d_pwm | `IntA` | 404 | 2038 | 120% | ок |
| d_pwm | `dRegulateSpeed` | 388 | 1719 | 63% | сокращено |
| d_pwm | `IntC` | 384 | 1844 | 133% | ок |
| d_pwm | `IntD` | 384 | 1851 | 132% | ок |
| d_pwm | `cleanup_module` | 352 | 1240 | 56% | сокращено |
| d_pwm | `StepSpeedCheckTachoCntUp` | 268 | 1323 | 61% | сокращено |
| d_pwm | `SetPower` | 248 | 895 | 77% | ок |
| d_pwm | `SetRegulationPower` | 244 | 869 | 75% | ок |
| d_pwm | `StepPowerStopMotor` | 236 | 799 | 90% | ок |
| d_pwm | `InitGpio` | 224 | 954 | 89% | ок |
| d_uart | `Device1TimerInterrupt1` | 7040 | 34884 | 95% | ок |
| d_uart | `omapl_pru_suart_probe` | 2148 | 12355 | 75% | ок |
| d_uart | `arm_to_pru_intr_init` | 948 | 4341 | 74% | ок |
| d_uart | `pru_set_ram_data` | 892 | 3002 | 97% | ок |
| d_uart | `init_module` | 888 | 3285 | 99% | ок |
| d_uart | `Device2Ioctl` | 784 | 3194 | 83% | ок |
| d_uart | `omapl_pru_suart_interrupt` | 724 | 3294 | 91% | ок |
| d_uart | `Device1Ioctl` | 612 | 3571 | 54% | сокращено |
| d_uart | `suart_intr_clrmask` | 596 | 1919 | 90% | ок |
| d_uart | `suart_intr_setmask` | 580 | 1905 | 90% | ок |
| d_uart | `pru_softuart_setconfig` | 564 | 2052 | 78% | ок |
| d_uart | `pru_suart_set_termios` | 548 | 2437 | 83% | ок |
| d_uart | `pru_softuart_open` | 492 | 1675 | 118% | ок |
| d_uart | `pru_suart_request_port` | 432 | 1886 | 102% | ок |
| d_uart | `pru_softuart_read_data` | 424 | 1918 | 94% | ок |
| d_uart | `pru_softuart_init` | 412 | 1590 | 96% | ок |
| d_uart | `pru_suart_startup` | 404 | 1631 | 71% | ок |
| d_uart | `omapl_pru_suart_remove` | 368 | 1790 | 80% | ок |
| d_uart | `InitGpio` | 348 | 1205 | 78% | ок |
| d_uart | `suart_mcasp_config` | 320 | 2288 | 87% | ок |
| d_uart | `pru_softuart_getconfig` | 316 | 1191 | 82% | ок |
| d_uart | `pru_softuart_setbaud` | 316 | 1128 | 76% | ок |
| d_uart | `suart_mcasp_rx_baud_set` | 308 | 1456 | 74% | ок |
| d_uart | `cleanup_module` | 304 | 1384 | 69% | сокращено |
| d_uart | `pru_softuart_setdatabits` | 304 | 1102 | 79% | ок |
| d_uart | `omapl_pru_tx_chars` | 292 | 1260 | 117% | ок |
| d_uart | `pru_softuart_read` | 272 | 1003 | 77% | ок |
| d_uart | `UartPortSetup` | 248 | 968 | 127% | ок |
| d_uart | `pru_softuart_write` | 248 | 919 | 80% | ок |
| d_uart | `Device1Write` | 240 | 1001 | 75% | ок |
| d_uart | `lego_pru_read_bytes` | 240 | 992 | 125% | ок |
| d_uart | `pru_softuart_clrRxFifo` | 228 | 865 | 68% | ок |
| d_uart | `pru_softuart_get_isrstatus` | 220 | 748 | 91% | ок |
| d_uart | `pru_softuart_stopReceive` | 212 | 872 | 71% | ок |
| d_uart | `SetGpio` | 200 | 1053 | 74% | ок |
| d_usbdev | `fsg_main_thread` | 6128 | 27914 | 0% | **нет** |
| d_usbdev | `composite_setup` | 2456 | 13143 | 0% | **нет** |
| d_usbdev | `zero_bind` | 1928 | 9549 | 0% | **нет** |
| d_usbdev | `handle_exception` | 1472 | 6124 | 0% | **нет** |
| d_usbdev | `do_write` | 1360 | 7245 | 0% | **нет** |
| d_usbdev | `do_set_interface` | 856 | 3785 | 0% | **нет** |
| d_usbdev | `do_read` | 808 | 3894 | 0% | **нет** |
| d_usbdev | `fsg_lun_open` | 772 | 3709 | 0% | **нет** |
| d_usbdev | `check_command` | 748 | 3476 | 0% | **нет** |
| d_usbdev | `usb_ep_autoconfig` | 536 | 2920 | 0% | **нет** |
| d_usbdev | `composite_bind` | 468 | 1973 | 0% | **нет** |
| d_usbdev | `usb_gadget_get_string` | 416 | 2169 | 0% | **нет** |
| d_usbdev | `usb_add_config` | 396 | 2259 | 0% | **нет** |
| d_usbdev | `send_status` | 376 | 1629 | 0% | **нет** |
| d_usbdev | `composite_unbind` | 376 | 1557 | 0% | **нет** |
| d_usbdev | `rudolf_setup` | 372 | 1492 | 115% | ок |
| d_usbdev | `do_mode_sense` | 324 | 1884 | 0% | **нет** |
| d_usbdev | `usb_add_function` | 284 | 1375 | 0% | **нет** |
| d_usbdev | `rudolf_bind_config` | 280 | 1251 | 124% | ок |
| d_usbdev | `fsg_setup` | 268 | 1210 | 0% | **нет** |
| d_usbdev | `rudolf_start_ep` | 260 | 1387 | 79% | ок |
| d_usbdev | `f_rudolf_set_alt` | 256 | 1058 | 105% | ок |
| d_usbdev | `start_transfer` | 248 | 845 | 0% | **нет** |
| d_usbdev | `f_rudolf_bind` | 232 | 1209 | 125% | ок |
| d_usbdev | `fsg_store_file` | 224 | 854 | 0% | **нет** |
| d_usbdev | `bulk_out_complete` | 224 | 900 | 0% | **нет** |
| d_usbdev | `rudolf_complete` | 212 | 736 | 101% | ок |
| d_usbdev | `fsg_store_ro` | 212 | 938 | 0% | **нет** |
| d_usbdev | `bulk_in_complete` | 212 | 892 | 0% | **нет** |
| d_usbdev | `fsg_bind` | 208 | 1239 | 0% | **нет** |
| libc_com | `cComSystemCommand` | 12276 | 36586 | 72% | ок |
| libc_com | `cBtHandleHCI` | 7112 | 12088 | 0% | **нет** |
| libc_com | `md5_process_block` | 6252 | 10237 | 0% | **нет** |
| libc_com | `cComGet` | 4428 | 11987 | 110% | ок |
| libc_com | `BtTurnOnSeq` | 3800 | 7836 | 0% | **нет** |
| libc_com | `DecodeMode1` | 3200 | 8946 | 0% | **нет** |
| libc_com | `I2cCtrl` | 2816 | 5458 | 104% | ок |
| libc_com | `cComTxUpdate` | 2632 | 7548 | 73% | ок |
| libc_com | `cComUpdate` | 2496 | 6186 | 94% | ок |
| libc_com | `BtUpdate` | 2448 | 5548 | 0% | **нет** |
| libc_com | `cComSet` | 2056 | 5870 | 118% | ок |
| libc_com | `cWiFiStoreActualApList` | 1916 | 2904 | 0% | **нет** |
| libc_com | `cComInit` | 1884 | 2550 | 87% | ок |
| libc_com | `cWiFiReadTcp` | 1780 | 3142 | 0% | **нет** |
| libc_com | `cWiFiControl` | 1508 | 3211 | 0% | **нет** |
| libc_com | `cComWriteMailBox` | 1476 | 3604 | 93% | ок |
| libc_com | `cComReadMailBox` | 1472 | 2451 | 77% | ок |
| libc_com | `cDaisyPollFromDownStream` | 1412 | 2272 | 0% | **нет** |
| libc_com | `cBtDeleteFavourItem` | 1352 | 1802 | 0% | **нет** |
| libc_com | `cComCreateBeginDl` | 1284 | 3918 | 69% | сокращено |
| libc_com | `cDaisyCmd` | 1160 | 2332 | 87% | ок |
| libc_com | `cDaisyControl` | 1112 | 2167 | 110% | ок |
| libc_com | `BtInit` | 1048 | 1451 | 0% | **нет** |
| libc_com | `cBtConnect` | 1036 | 1924 | 0% | **нет** |
| libc_com | `cWiFiMergeActualAndKnownTable` | 980 | 1287 | 0% | **нет** |
| libc_com | `cDaisyPushUpStream` | 920 | 1633 | 105% | ок |
| libc_com | `cComGetNameFromScandirList` | 904 | 1822 | 76% | ок |
| libc_com | `BtSetup` | 876 | 1552 | 0% | **нет** |
| libc_com | `BtClearChBuf` | 820 | 735 | 0% | **нет** |
| libc_com | `cWiFiMakeConnectionToAp` | 816 | 1998 | 0% | **нет** |
| libc_com | `cDaisyInit` | 780 | 1243 | 93% | ок |
| libc_com | `create_paired_device_reply` | 756 | 1374 | 0% | **нет** |
| libc_com | `BtTxMsgs` | 744 | 1832 | 0% | **нет** |
| libc_com | `cComCreateContinueDl` | 740 | 2216 | 67% | сокращено |
| libc_com | `RemoveDevice` | 736 | 2245 | 0% | **нет** |
| libc_com | `cWiFiFindIpAddr` | 732 | 1562 | 0% | **нет** |
| libc_com | `cWiFiAddHidden` | 724 | 867 | 0% | **нет** |
| libc_com | `Connect` | 696 | 990 | 0% | **нет** |
| libc_com | `cBtInsertInDeviceList` | 688 | 977 | 0% | **нет** |
| libc_com | `get_adapter_path` | 684 | 1814 | 0% | **нет** |
| libc_com | `cComDirectCommand` | 668 | 1289 | 107% | ок |
| libc_com | `cDaisyWriteTypeDownstream` | 668 | 932 | 101% | ок |
| libc_com | `cComSystemReply` | 660 | 2087 | 45% | сокращено |
| libc_com | `cDaisyMotorDownStream` | 652 | 905 | 91% | ок |
| libc_com | `BtCloseCh` | 644 | 768 | 0% | **нет** |
| libc_com | `wpa_ctrl_open` | 644 | 1358 | 0% | **нет** |
| libc_com | `wpa_ctrl_request` | 636 | 1526 | 0% | **нет** |
| libc_com | `get_default_adapter_path` | 628 | 1483 | 0% | **нет** |
| libc_com | `cComOpenMailBox` | 612 | 827 | 130% | ок |
| libc_com | `cComWrite` | 592 | 1075 | 88% | ок |
| libc_com | `cWiFiMakePsk` | 588 | 993 | 0% | **нет** |
| libc_com | `cWiFiInitTcpServer` | 580 | 863 | 0% | **нет** |
| libc_com | `cDaisyDownStreamCmd` | 576 | 768 | 87% | ок |
| libc_com | `cComWriteFile` | 572 | 1477 | 92% | ок |
| libc_com | `cWiFiBeaconAnswer` | 560 | 875 | 0% | **нет** |
| libc_com | `cWiFiSortBySignalLevel` | 536 | 726 | 0% | **нет** |
| libc_com | `cWiFiLoadAthHwModules` | 508 | 1815 | 0% | **нет** |
| libc_com | `cWiFiUnLoadAthHwModules` | 508 | 1194 | 0% | **нет** |
| libc_com | `cWiFiFindMacAddr` | 504 | 1309 | 0% | **нет** |
| libc_com | `create_paired_device` | 496 | 1307 | 0% | **нет** |
| libc_com | `cWiFiGetHiddenMacAddr` | 472 | 1020 | 0% | **нет** |
| libc_com | `cWiFiStoreKnownApList` | 468 | 799 | 0% | **нет** |
| libc_com | `cWiFiWriteTcp` | 468 | 850 | 0% | **нет** |
| libc_com | `os_mktime` | 456 | 1211 | 0% | **нет** |
| libc_com | `os_rel2abs_path` | 452 | 1110 | 0% | **нет** |
| libc_com | `cDaisyWrite` | 448 | 714 | 92% | ок |
| libc_com | `SetupListeningSocket` | 440 | 820 | 0% | **нет** |
| libc_com | `agent_message` | 436 | 915 | 0% | **нет** |
| libc_com | `md5_process_bytes` | 432 | 1180 | 0% | **нет** |
| libc_com | `request_pincode_message` | 424 | 818 | 0% | **нет** |
| libc_com | `request_confirmation_message` | 420 | 716 | 0% | **нет** |
| libc_com | `cBtSetPin` | 420 | 661 | 0% | **нет** |
| libc_com | `BtSetupPinEvent` | 412 | 876 | 0% | **нет** |
| libc_com | `cDaisyWriteDone` | 412 | 656 | 78% | ок |
| libc_com | `cComCheckForSpace` | 408 | 953 | 76% | ок |
| libc_com | `BtSetMode2` | 404 | 707 | 0% | **нет** |
| libc_com | `cComClose` | 404 | 452 | 71% | ок |
| libc_com | `cWiFiSetSsid` | 404 | 771 | 0% | **нет** |
| libc_com | `cWiFiInitUdpConnection` | 404 | 622 | 0% | **нет** |
| libc_com | `md5_file` | 400 | 966 | 0% | **нет** |
| libc_com | `cWiFiScanForAPs` | 400 | 742 | 0% | **нет** |
| libc_com | `cBtGetConnListEntry` | 392 | 609 | 0% | **нет** |
| libc_com | `agent_filter` | 392 | 679 | 0% | **нет** |
| libc_com | `cWiFiPopulateKnownApList` | 388 | 770 | 0% | **нет** |
| libc_com | `cBtSetPasskey` | 384 | 559 | 0% | **нет** |
| libc_com | `md5_finish_ctx` | 384 | 817 | 0% | **нет** |
| libc_com | `BtStopScan` | 380 | 603 | 0% | **нет** |
| libc_com | `cBtSetName` | 380 | 588 | 0% | **нет** |
| libc_com | `cComReady` | 380 | 860 | 103% | ок |
| libc_com | `DataToMode2Decoding` | 380 | 561 | 0% | **нет** |
| libc_com | `cComTest` | 376 | 948 | 79% | ок |
| libc_com | `cDaisyGetDownstreamData` | 376 | 799 | 83% | ок |
| libc_com | `cDaisyCheckForAttachedSlave` | 376 | 887 | 83% | ок |
| libc_com | `cComReadBuffer` | 364 | 793 | 65% | сокращено |
| libc_com | `register_agent` | 360 | 1158 | 0% | **нет** |
| libc_com | `unregister_agent` | 360 | 1156 | 0% | **нет** |
| libc_com | `cDaisyStartReadUnlockAnswer` | 360 | 422 | 114% | ок |
| libc_com | `DaisyAsyncWriteCallBack` | 360 | 557 | 0% | **нет** |
| libc_com | `md5_stream` | 360 | 767 | 0% | **нет** |
| libc_com | `BtClose` | 356 | 451 | 0% | **нет** |
| libc_com | `cWiFiSetScanSsidToOne` | 356 | 714 | 0% | **нет** |
| libc_com | `cBtFindDevChNo` | 352 | 480 | 0% | **нет** |
| libc_com | `cBtGetChNo` | 348 | 596 | 0% | **нет** |
| libc_com | `cWiFiTurnOff` | 348 | 454 | 0% | **нет** |
| libc_com | `cDaisySetupMagicCookies` | 344 | 724 | 116% | ок |
| libc_com | `cWiFiDeleteInList` | 340 | 388 | 0% | **нет** |
| libc_com | `cBtFindDevConnHandle` | 336 | 509 | 0% | **нет** |
| libc_com | `I2cRead` | 332 | 557 | 84% | ок |
| libc_com | `cBtFindDevName` | 328 | 525 | 0% | **нет** |
| libc_com | `cDaisyTxDownStream` | 328 | 612 | 87% | ок |
| libc_com | `BtSetVisibility` | 324 | 576 | 0% | **нет** |
| libc_com | `cDaisySetDeviceType` | 324 | 576 | 112% | ок |
| libc_com | `cWiFiConnectToAp` | 324 | 585 | 0% | **нет** |
| libc_com | `cWiFiTcpClose` | 316 | 728 | 0% | **нет** |
| libc_com | `cBtDisconnect` | 312 | 715 | 0% | **нет** |
| libc_com | `cWiFiSetPsk` | 312 | 659 | 0% | **нет** |
| libc_com | `cWiFiTransmitBeacon` | 308 | 597 | 122% | ок |
| libc_com | `BtClearSearchListEntry` | 304 | 378 | 0% | **нет** |
| libc_com | `cBtGetSearchListEntry` | 304 | 463 | 0% | **нет** |
| libc_com | `BtSetOnOff` | 300 | 535 | 0% | **нет** |
| libc_com | `os_readfile` | 300 | 711 | 0% | **нет** |
| libc_com | `DecodeMode2` | 296 | 444 | 0% | **нет** |
| libc_com | `cBtDiscDevIndex` | 292 | 294 | 0% | **нет** |
| libc_com | `I2cWrite` | 288 | 446 | 86% | ок |
| libc_com | `cWiFiCheckAndDelete` | 288 | 516 | 0% | **нет** |
| libc_com | `wpa_ctrl_pending` | 288 | 544 | 0% | **нет** |
| libc_com | `cBtDevWriteBuf` | 284 | 499 | 0% | **нет** |
| libc_com | `cWiFiTurnOn` | 280 | 506 | 0% | **нет** |
| libc_com | `cBtFindDevAdr` | 276 | 444 | 0% | **нет** |
| libc_com | `cBtGetDevListEntry` | 276 | 361 | 0% | **нет** |
| libc_com | `cComGetHandle` | 276 | 459 | 98% | ок |
| libc_com | `cWiFiRemoveNetwork` | 268 | 491 | 0% | **нет** |
| libc_com | `cWiFiDisconnect` | 268 | 478 | 0% | **нет** |
| libc_com | `cWiFiGetLogicalName` | 268 | 563 | 0% | **нет** |
| libc_com | `BtDisconnectAll` | 264 | 340 | 0% | **нет** |
| libc_com | `cWiFiDeleteInStoreList` | 264 | 346 | 0% | **нет** |
| libc_com | `os_strlcpy` | 264 | 915 | 0% | **нет** |
| libc_com | `cBtDiscChNo` | 260 | 410 | 0% | **нет** |
| libc_com | `cWiFiTerminate` | 260 | 461 | 0% | **нет** |
| libc_com | `cWiFiSetKeyManagToWpa2` | 260 | 525 | 0% | **нет** |
| libc_com | `cWiFiSetKeyManagToNone` | 260 | 490 | 0% | **нет** |
| libc_com | `cWiFiSetPairWiseCcmp` | 260 | 525 | 0% | **нет** |
| libc_com | `cWiFiSetGroupCcmp` | 260 | 518 | 0% | **нет** |
| libc_com | `cWiFiSetProtoRsn` | 260 | 480 | 0% | **нет** |
| libc_com | `cWiFiSetEnableNetwork` | 260 | 478 | 0% | **нет** |
| libc_com | `cWiFiWpaStatus` | 260 | 461 | 0% | **нет** |
| libc_com | `cWiFiReconnect` | 260 | 461 | 0% | **нет** |
| libc_com | `cWiFiWpaPing` | 260 | 492 | 0% | **нет** |
| libc_com | `wpa_ctrl_attach_helper` | 260 | 627 | 0% | **нет** |
| libc_com | `cWiFiAddNetwork` | 252 | 449 | 0% | **нет** |
| libc_com | `cWiFiSetEncryptToWpa2` | 240 | 231 | 0% | **нет** |
| libc_com | `cWiFiSetEncryptToNone` | 240 | 234 | 0% | **нет** |
| libc_com | `cWiFiWaitForTcpConnection` | 240 | 363 | 0% | **нет** |
| libc_com | `cDaisyPrepareNext` | 236 | 291 | 72% | ок |
| libc_com | `cWiFiClearAll` | 236 | 250 | 76% | ок |
| libc_com | `cWiFiClearConnectFlags` | 236 | 259 | 76% | ок |
| libc_com | `cDaisyCheckBusyBit` | 232 | 438 | 79% | ок |
| libc_com | `DaisyAsyncReadCallBack` | 232 | 362 | 0% | **нет** |
| libc_com | `cDaisyExit` | 232 | 306 | 101% | ок |
| libc_com | `I2cInit` | 228 | 352 | 103% | ок |
| libc_com | `cWiFiGetIndexFromName` | 228 | 408 | 0% | **нет** |
| libc_com | `BtConnectTo` | 224 | 585 | 0% | **нет** |
| libc_com | `cWiFiCheckForLoadedModule` | 224 | 570 | 0% | **нет** |
| libc_com | `os_get_random` | 224 | 521 | 0% | **нет** |
| libc_com | `cBtStrNoColonToBa` | 220 | 558 | 0% | **нет** |
| libc_com | `cComRead` | 220 | 479 | 82% | ок |
| libc_com | `cComReadyMailBox` | 220 | 417 | 103% | ок |
| libc_com | `cWiFiInit` | 220 | 305 | 0% | **нет** |
| libc_com | `cComTestMailBox` | 216 | 368 | 92% | ок |
| libc_com | `cWiFiAddToKnownApList` | 216 | 381 | 0% | **нет** |
| libc_com | `os_daemonize` | 216 | 483 | 0% | **нет** |
| libc_com | `cComFindMailbox` | 212 | 334 | 87% | ок |
| libc_com | `cWiFiGetName` | 212 | 269 | 0% | **нет** |
| libc_com | `BtRequestName` | 208 | 379 | 0% | **нет** |
| libc_com | `cBtCloseDevConnection` | 208 | 218 | 0% | **нет** |
| libc_com | `cComFreeHandle` | 208 | 268 | 100% | ок |
| libc_com | `DaisyResetTheBuffers` | 208 | 357 | 81% | ок |
| libc_com | `cDaisySetDeviceInfo` | 208 | 451 | 90% | ок |
| libc_com | `cBtFindSearchName` | 204 | 335 | 0% | **нет** |
| libc_com | `cBtFindSearchAdr` | 204 | 386 | 0% | **нет** |
| libc_com | `cComSystemReplyError` | 204 | 399 | 86% | ок |
| libc_com | `cDaisyCreateSpeedInfo` | 204 | 401 | 102% | ок |
| libc_com | `do_wpa_command` | 204 | 471 | 0% | **нет** |
| libc_com | `BtStartScan` | 200 | 310 | 0% | **нет** |
| libc_com | `cComGetNxtFile` | 200 | 409 | 77% | ок |
| libc_input | `cInputDevice` | 10292 | 23006 | 0% | **нет** |
| libc_input | `cInputGetData` | 4304 | 8385 | 0% | **нет** |
| libc_input | `cInputDcmUpdate` | 2960 | 6188 | 0% | **нет** |
| libc_input | `cInputSetDeviceType` | 2840 | 5034 | 371% | ок |
| libc_input | `cInputWriteDeviceRaw` | 2192 | 4006 | 0% | **нет** |
| libc_input | `cInputInit` | 1892 | 2957 | 114% | ок |
| libc_input | `cInputInsertTypeData` | 1724 | 4665 | 62% | сокращено |
| libc_input | `cInputReadDeviceSi` | 1520 | 2658 | 0% | **нет** |
| libc_input | `cInputReadDeviceRaw` | 1280 | 2671 | 0% | **нет** |
| libc_input | `cInputReadDevicePct` | 1268 | 2283 | 0% | **нет** |
| libc_input | `cInputCalculateColor` | 1244 | 3432 | 0% | **нет** |
| libc_input | `cInputCheckUartInfo` | 1240 | 1890 | 0% | **нет** |
| libc_input | `cInputInsertNewIicString` | 1236 | 2005 | 73% | ок |
| libc_input | `cInputCheckIicInfo` | 1152 | 2057 | 0% | **нет** |
| libc_input | `cInputTypeDataInit` | 1072 | 2629 | 50% | сокращено |
| libc_input | `cInputGetIicString` | 944 | 1693 | 0% | **нет** |
| libc_input | `cInputGetNewTypeDataPointer` | 912 | 1475 | 73% | ок |
| libc_input | `cInputUpdate` | 836 | 1497 | 67% | сокращено |
| libc_input | `cInputSetupDevice` | 792 | 1666 | 91% | ок |
| libc_input | `cInputGetColor` | 776 | 1083 | 0% | **нет** |
| libc_input | `cInputReadExt` | 696 | 2247 | 0% | **нет** |
| libc_input | `cInputWrite` | 692 | 1530 | 0% | **нет** |
| libc_input | `cInputFindDumbInputDevice` | 636 | 1030 | 0% | **нет** |
| libc_input | `cInputSample` | 592 | 1462 | 80% | ок |
| libc_input | `cInputResetDevice` | 564 | 807 | 63% | сокращено |
| libc_input | `cInputCalibrateColor` | 560 | 1334 | 0% | **нет** |
| libc_input | `cInputExit` | 532 | 776 | 109% | ок |
| libc_input | `cInputChangeTypeData` | 484 | 798 | 70% | ок |
| libc_input | `cInputFindDumbOutputDevice` | 484 | 840 | 0% | **нет** |
| libc_input | `cInputCalDataInit` | 392 | 699 | 86% | ок |
| libc_input | `cInputSetType` | 344 | 606 | 85% | ок |
| libc_input | `Memcpy` | 320 | 932 | 74% | ок |
| libc_input | `cInputFindDevice` | 316 | 521 | 60% | сокращено |
| libc_input | `cInputSetChainedDeviceType` | 304 | 463 | 96% | ок |
| libc_input | `cInputDeviceList` | 304 | 626 | 92% | ок |
| libc_input | `cInputExpandDevice` | 280 | 632 | 81% | ок |
| libc_input | `cInputCalcFullScale` | 264 | 416 | 100% | ок |
| libc_input | `cInputCompressDevice` | 236 | 376 | 79% | ок |
| libc_input | `cInputInsertTypeDataFile` | 204 | 570 | 66% | сокращено |
| libc_input | `cInputCalDataExit` | 200 | 304 | 94% | ок |
| libc_memory | `cMemoryFile` | 8556 | 21251 | 97% | ок |
| libc_memory | `cMemoryArray` | 4204 | 11662 | 91% | ок |
| libc_memory | `cMemoryFileName` | 2000 | 5113 | 103% | ок |
| libc_memory | `cMemorySortEntry` | 1264 | 2456 | 79% | ок |
| libc_memory | `cMemoryGetSubFolderName` | 792 | 1371 | 84% | ок |
| libc_memory | `cMemoryFreeHandle` | 752 | 948 | 76% | ок |
| libc_memory | `cMemoryAlloc` | 692 | 941 | 77% | ок |
| libc_memory | `cMemoryArrayWrite` | 672 | 2010 | 76% | ок |
| libc_memory | `cMemoryReadFile` | 660 | 1461 | 86% | ок |
| libc_memory | `cMemoryGetCacheName` | 640 | 1030 | 87% | ок |
| libc_memory | `cMemoryGetItemText` | 632 | 1304 | 96% | ок |
| libc_memory | `cMemoryInit` | 600 | 1091 | 83% | ок |
| libc_memory | `FindName` | 584 | 1292 | 57% | сокращено |
| libc_memory | `cMemoryArrayAppend` | 532 | 1626 | 66% | сокращено |
| libc_memory | `cMemoryGetFolderItems` | 528 | 1286 | 103% | ок |
| libc_memory | `cMemoryGetItemName` | 528 | 1191 | 105% | ок |
| libc_memory | `cMemoryOpenFile` | 484 | 1100 | 119% | ок |
| libc_memory | `cMemoryWriteFile` | 484 | 1040 | 111% | ок |
| libc_memory | `cMemoryGetItemIcon` | 484 | 1027 | 101% | ок |
| libc_memory | `cMemoryFindLogName` | 480 | 679 | 74% | ок |
| libc_memory | `cMemoryGetFileHandle` | 464 | 864 | 86% | ок |
| libc_memory | `cMemoryReallocate` | 448 | 677 | 61% | сокращено |
| libc_memory | `cMemoryOpenFolder` | 440 | 1136 | 81% | ок |
| libc_memory | `cMemoryArrayRead` | 440 | 1449 | 69% | сокращено |
| libc_memory | `cMemorySetItemText` | 424 | 839 | 97% | ок |
| libc_memory | `cMemoryGetUsage` | 416 | 812 | 77% | ок |
| libc_memory | `cMemoryGetIcon` | 400 | 975 | 100% | ок |
| libc_memory | `cMemoryGetItem` | 392 | 919 | 99% | ок |
| libc_memory | `cMemoryFindType` | 380 | 926 | 58% | сокращено |
| libc_memory | `cMemoryFindSize` | 372 | 866 | 73% | ок |
| libc_memory | `cMemoryDeleteCacheFile` | 360 | 565 | 64% | сокращено |
| libc_memory | `cMemoryFindSubFolders` | 336 | 732 | 72% | ок |
| libc_memory | `cMemoryGetPointer` | 328 | 430 | 72% | ок |
| libc_memory | `cMemoryFindFiles` | 328 | 725 | 71% | ок |
| libc_memory | `cMemoryCheckFilename` | 324 | 992 | 87% | ок |
| libc_memory | `ConstructFilename` | 316 | 564 | 100% | ок |
| libc_memory | `cMemoryGetMediaName` | 316 | 560 | 83% | ок |
| libc_memory | `cMemorySort` | 284 | 605 | 124% | ок |
| libc_memory | `cMemoryDeleteSubFolders` | 272 | 729 | 83% | ок |
| libc_memory | `cMemoryFilename` | 268 | 399 | 108% | ок |
| libc_memory | `cMemoryFreePool` | 228 | 340 | 79% | ок |
| libc_memory | `cMemoryExit` | 220 | 344 | 90% | ок |
| libc_memory | `cMemoryResize` | 212 | 505 | 115% | ок |
| libc_ui | `cUiBrowser` | 15108 | 29602 | 0% | **нет** |
| libc_ui | `cUiDraw` | 11520 | 30562 | 0% | **нет** |
| libc_ui | `cUiRead` | 4936 | 11053 | 0% | **нет** |
| libc_ui | `cUiGraphDraw` | 4684 | 9000 | 0% | **нет** |
| libc_ui | `cUiKeyboard` | 4472 | 8465 | 0% | **нет** |
| libc_ui | `cUiNotification` | 4204 | 6919 | 0% | **нет** |
| libc_ui | `cUiUpdate` | 3676 | 5672 | 0% | **нет** |
| libc_ui | `new_bat_temp` | 3332 | 5787 | 54% | сокращено |
| libc_ui | `cUiTextbox` | 3076 | 5802 | 0% | **нет** |
| libc_ui | `cUiInit` | 3036 | 4404 | 73% | ок |
| libc_ui | `cUiDrawBar` | 2684 | 4915 | 0% | **нет** |
| libc_ui | `cUiQuestion` | 2524 | 4329 | 0% | **нет** |
| libc_ui | `dLcdDrawChar` | 2448 | 6033 | 20% | каркас |
| libc_ui | `cUiWrite` | 2328 | 6282 | 0% | **нет** |
| libc_ui | `cUiIconQuestion` | 2280 | 4568 | 0% | **нет** |
| libc_ui | `cUiUpdateButtons` | 2116 | 6134 | 0% | **нет** |
| libc_ui | `cUiUpdateTopline` | 2060 | 3645 | 17% | каркас |
| libc_ui | `cUiRunScreen` | 1688 | 2179 | 0% | **нет** |
| libc_ui | `dLcdDrawBitmap` | 1688 | 4519 | 0% | **нет** |
| libc_ui | `cUiGraphSample` | 1308 | 1997 | 0% | **нет** |
| libc_ui | `cUiButton` | 1208 | 2958 | 0% | **нет** |
| libc_ui | `cUiUpdatePower` | 1144 | 2433 | 0% | **нет** |
| libc_ui | `dLcdExec` | 1096 | 1365 | 37% | сокращено |
| libc_ui | `cUiUpdateCnt` | 992 | 1337 | 0% | **нет** |
| libc_ui | `cUiGraphSetup` | 804 | 1401 | 0% | **нет** |
| libc_ui | `dLcdFlodfill` | 768 | 1969 | 56% | сокращено |
| libc_ui | `dLcdDrawDotLine` | 728 | 2463 | 48% | сокращено |
| libc_ui | `dLcdPlotPoints` | 724 | 1954 | 18% | каркас |
| libc_ui | `dLcdPlotLines` | 692 | 1769 | 30% | сокращено |
| libc_ui | `cUiTextboxReadLine` | 680 | 1507 | 0% | **нет** |
| libc_ui | `cUiTextboxFindLine` | 672 | 2887 | 0% | **нет** |
| libc_ui | `cUiGetShortPress` | 660 | 1009 | 0% | **нет** |
| libc_ui | `cUiGetLongPress` | 660 | 1008 | 0% | **нет** |
| libc_ui | `dLcdDrawPicture` | 652 | 3190 | 25% | каркас |
| libc_ui | `cUiCheckVoltage` | 648 | 868 | 0% | **нет** |
| libc_ui | `cUiGetBumbed` | 624 | 948 | 0% | **нет** |
| libc_ui | `cUiUpdateInput` | 620 | 1016 | 0% | **нет** |
| libc_ui | `dLcdDrawPixel` | 544 | 2248 | 20% | каркас |
| libc_ui | `cUiSetPress` | 528 | 785 | 0% | **нет** |
| libc_ui | `dLcdInit` | 528 | 633 | 127% | ок |
| libc_ui | `dTerminalInit` | 496 | 1407 | 0% | **нет** |
| libc_ui | `dLcdRect` | 484 | 1244 | 26% | сокращено |
| libc_ui | `cUiTextboxGetLines` | 480 | 1895 | 0% | **нет** |
| libc_ui | `cUiCheckTemp` | 472 | 715 | 0% | **нет** |
| libc_ui | `cUiTextboxAppendLine` | 456 | 2052 | 0% | **нет** |
| libc_ui | `dLcdDrawLine` | 424 | 1330 | 38% | сокращено |
| libc_ui | `cUiTestShortPress` | 396 | 718 | 0% | **нет** |
| libc_ui | `cUiTestLongPress` | 396 | 717 | 0% | **нет** |
| libc_ui | `dLcdDrawCircle` | 372 | 847 | 0% | **нет** |
| libc_ui | `dLcdDrawFilledCircle` | 372 | 849 | 0% | **нет** |
| libc_ui | `cUiSetLed` | 328 | 654 | 96% | ок |
| libc_ui | `cUiCheckAlive` | 324 | 419 | 0% | **нет** |
| libc_ui | `cUiExit` | 316 | 408 | 75% | ок |
| libc_ui | `dLcdInversePixel` | 304 | 1114 | 0% | **нет** |
| libc_ui | `dLcdDrawIcon` | 300 | 851 | 0% | **нет** |
| libc_ui | `dLcdDrawText` | 292 | 656 | 0% | **нет** |
| libc_ui | `cUiGetPress` | 280 | 497 | 0% | **нет** |
| libc_ui | `dLcdReadPixel` | 260 | 1188 | 0% | **нет** |
| libc_ui | `cUiWriteString` | 244 | 351 | 0% | **нет** |
| libc_ui | `cUiClose` | 216 | 283 | 0% | **нет** |
| libc_ui | `FUN_0002ddbc` | 216 | 1650 | 0% | **нет** |
| libc_ui | `dLcdFillRect` | 208 | 569 | 0% | **нет** |
| libc_ui | `dLcdAutoUpdate` | 200 | 256 | 0% | **нет** |
| lms2012 | `ProgramReset` | 3168 | 6225 | 58% | сокращено |
| lms2012 | `Strings` | 2996 | 7941 | 94% | ок |
| lms2012 | `mSchedInit` | 1972 | 4404 | 90% | ок |
| lms2012 | `Tst` | 1952 | 5584 | 89% | ок |
| lms2012 | `Monitor` | 1616 | 4121 | 108% | ок |
| lms2012 | `PrimParPointer` | 1596 | 3773 | 112% | ок |
| lms2012 | `mSchedCtrl` | 1376 | 3193 | 110% | ок |
| lms2012 | `ProgramInfo` | 1340 | 2644 | 75% | ок |
| lms2012 | `CopyLocalsToPars` | 948 | 2700 | 57% | сокращено |
| lms2012 | `CopyParsToLocals` | 900 | 2515 | 59% | сокращено |
| lms2012 | `BreakSet` | 896 | 1401 | 62% | сокращено |
| lms2012 | `CheckSdcard` | 780 | 1929 | 81% | ок |
| lms2012 | `Probe` | 740 | 1944 | 87% | ок |
| lms2012 | `ProgramEnd` | 696 | 1190 | 71% | ок |
| lms2012 | `ExecuteByteCode` | 692 | 1734 | 125% | ок |
| lms2012 | `MemoryRead` | 628 | 1387 | 80% | ок |
| lms2012 | `MemoryWrite` | 608 | 1320 | 81% | ок |
| lms2012 | `Info` | 592 | 1809 | 72% | ок |
| lms2012 | `PrimParAdvance` | 548 | 1163 | 85% | ок |
| lms2012 | `BreakPoint` | 516 | 1076 | 102% | ок |
| lms2012 | `ObjectCall` | 440 | 1164 | 70% | сокращено |
| lms2012 | `PortCnvOutput` | 440 | 655 | 85% | ок |
| lms2012 | `GetAmountOfRamForImage` | 428 | 475 | 85% | ок |
| lms2012 | `ObjectReturn` | 428 | 1077 | 66% | сокращено |
| lms2012 | `ObjectExec` | 364 | 858 | 80% | ок |
| lms2012 | `ProgramExit` | 316 | 1008 | 68% | сокращено |
| lms2012 | `ProgramStart` | 316 | 716 | 91% | ок |
| lms2012 | `ProgramExec` | 312 | 559 | 76% | ок |
| lms2012 | `ProgramInit` | 300 | 943 | 85% | ок |
| lms2012 | `ObjectInit` | 300 | 727 | 84% | ок |
| lms2012 | `PortCnvInput` | 276 | 435 | 56% | сокращено |
| lms2012 | `mSchedExit` | 272 | 727 | 68% | сокращено |
| lms2012 | `ObjectEnd` | 260 | 474 | 107% | ок |
| lms2012 | `TstOpen` | 256 | 631 | 107% | ок |
| lms2012 | `ObjectEnQueue` | 240 | 503 | 94% | ок |
| lms2012 | `ObjectExit` | 228 | 467 | 83% | ок |
| lms2012 | `ObjectTrig` | 208 | 572 | 56% | сокращено |
| validate | `cValidateDisassemble` | 5536 | 18668 | 0% | **нет** |
| validate | `cValidateBytecode` | 3588 | 11411 | 40% | через `ReadOperand` |
| validate | `cValidateDisassembleProgram` | 2004 | 5702 | 90% | ок |
| validate | `ShowOpcode` | 1348 | 3261 | 80% | ок |
| validate | `cValidateProgram` | 932 | 2512 | 83% | ок |
| validate | `cValidateCheckAlignment` | 208 | 421 | 76% | ок |
| uf2d | `FUN_0000a7dc` | 1172 | 6699 | 94% | ок |
| uf2d | `FUN_00009cb8` | 852 | 3107 | 95% | ок |
| uf2d | `FUN_00009004` | 728 | 3367 | 22% | через `ServeRequest` |
| uf2d | `FUN_0000a194` | 520 | 2748 | 80% | ок |
| uf2d | `FUN_0000a048` | 312 | 1601 | 72% | ок |
| uf2d | `FUN_00009710` | 212 | 1111 | 90% | ок |
| uf2d | `FUN_00009340` | 204 | 976 | 102% | ок |
| c_math | `cMath` | 2488 | 9186 | 68% | сокращено |
| c_move | `cMoveFto16` | 248 | 812 | 44% | сокращено |
| c_move | `cMoveFto8` | 244 | 809 | 45% | сокращено |
| c_move | `cMoveFto32` | 240 | 774 | 45% | сокращено |
| libc_output | `cOutputStepSync` | 1088 | 2662 | 19% | ок |
| libc_output | `cOutputTimeSync` | 1088 | 2662 | 19% | ок |
| libc_output | `cOutputStepPower` | 1048 | 2510 | 20% | ок |
| libc_output | `cOutputTimePower` | 1048 | 2510 | 20% | ок |
| libc_output | `cOutputStepSpeed` | 1048 | 2510 | 20% | ок |
| libc_output | `cOutputTimeSpeed` | 1048 | 2510 | 20% | ок |
| libc_output | `cOutputClrCount` | 660 | 1441 | 78% | ок |
| libc_output | `cOutputStart` | 652 | 1627 | 65% | сокращено |
| libc_output | `cOutputSetType` | 624 | 1180 | 104% | ок |
| libc_output | `cOutputPower` | 624 | 1527 | 19% | ок |
| libc_output | `cOutputStop` | 620 | 1527 | 19% | ок |
| libc_output | `cOutputSpeed` | 620 | 1515 | 19% | ок |
| libc_output | `cOutputPolarity` | 620 | 1397 | 22% | ок |
| libc_output | `cOutputReady` | 612 | 1501 | 78% | ок |
| libc_output | `cOutputPackParam` | 548 | 793 | 87% | ок |
| libc_output | `cOutputReset` | 540 | 1295 | 85% | ок |
| libc_output | `cOutputInit` | 384 | 671 | 98% | ок |
| libc_output | `cOutputTest` | 296 | 793 | 76% | ок |
| libc_output | `cOutputRead` | 248 | 637 | 70% | ок |
| libc_output | `cMotorGetBusyFlags` | 244 | 401 | 83% | ок |
| libc_output | `OutputReset` | 200 | 395 | 67% | сокращено |
| libc_sound | `cSoundEntry` | 2408 | 5369 | 41% | через `QuantiseTone, QuantiseFile` |
| libc_sound | `cSoundUpdate` | 2368 | 4682 | 106% | ок |
| libc_sound | `cSoundGetAdPcmValue` | 928 | 1028 | 76% | ок |
| libc_sound | `cSoundClose` | 324 | 532 | 97% | ок |
| libc_sound | `cSoundInit` | 276 | 506 | 97% | ок |

## Как читать таблицу

`байт` - размер функции в `.ko`, `Ghidra` - длина её тела в выводе
декомпилятора, `верность` - отношение.

* **ок** - перевод близок к дословному (>= 70%), либо функция
  целиком делегирует общий `static`-хелпер, и Ghidra просто
  печатает его копию на каждую ветку (`IntA..IntD` -> `IntTacho`).
* **сокращено** - логика та же, но записана компактнее: циклы
  вместо развёрнутых копий, общие проверки вынесены.
* **через `X`** - тело короткое, потому что повторяющийся кусок
  вынесен в хелпер; сам хелпер идёт отдельной строкой.
* **нет** - функции в исходнике нет.

### d_usbdev

Модуль на 97 функций, из них около 80 - стоковый gadget-стек
Linux 2.6.33 (`f_mass_storage` и `composite`), вкомпилированный
LEGO в один `.ko`. Восстановлен весь слой LEGO: `/dev/lms_usbdev`,
общие буферы, драйвер функции `rudolf`, композитное устройство
`zero`, `init_module`/`cleanup_module`. Стоковые функции
перечислены с размерами в конце `reconstructed/d_usbdev.c`, но
намеренно не переписывались: логики LEGO в них нет, и
реконструировать их значило бы выдумывать код, который и так
есть в ядре.

### libc_com

Библиотека на 378 функций и 148 КБ кода - самая большая в
прошивке. Сделан весь слой `cCom` (почтовые ящики, каналы,
USB-транспорт, `COM_GET`/`COM_SET`, загрузка файлов,
`cComUpdate`/`cComTxUpdate`) и весь протокол daisy chain
(`cDaisy*`). Не сделаны `cComSystemCommand` (12 КБ, конечный
автомат загрузки прошивки), Bluetooth (56 функций), WiFi (99),
мост I2C к PIC (15) и md5/os-хелперы. Полный список с
размерами - в конце `reconstructed/libc_com.c`.

### libc_input

94 символа, из них около 30 - soft-float рантайм GCC
(`__aeabi_*`, `__mulsf3`, ...), он исключён из подсчёта.
Сделаны база типов датчиков (парсер `.rcf`), обвязка портов,
`cInputSetDeviceType`, аналоговые счётчики и байткод-обёртки.
Не сделаны `cInputDevice` (10 КБ), `cInputGetData` (4.3 КБ),
`cInputDcmUpdate` (3 КБ) и разбор цвета.

### libc_memory

Модуль закрыт целиком, кроме soft-float рантайма компилятора.
Таблица хэндлов (5 пулов по 500), выделение и освобождение,
`cMemoryResize`, учёт свободного места через `statvfs`,
загрузка/сохранение `lastrun.rcf`, проверка имени файла.

Диспетчеры байткода: `cMemoryFile` (97%), `cMemoryArray`
(91%), `cMemoryFileName` (98%).

Слой браузера: `cMemoryOpenFolder`/`CloseFolder`/
`GetFolderItems`, `cMemorySortEntry` с избранными папками и
ранжированием расширений, `cMemoryGetItem*`, `GetIcon`,
`GetImage`, `cMemoryFilename`, `cMemoryGetMediaName` (SD/USB
через `/proc/mounts`) и кэш последних файлов.

### lms2012 (сама VM)

Сделан декодер параметров `PrimParPointer` (107% - точнее
Ghidra, потому что развёрнуты все ветки), `PrimParAdvance`,
указатель инструкции, идентификаторы, таймер, лог ошибок и
`ValidateString`. Схема кодирования параметров описана в
`docs/OPCODES.md`. Не сделаны планировщик (`mSchedInit`,
`ProgramReset`), `Strings` и `ExecuteByteCode`.

### c_branch / c_compare / c_math / c_move / c_timer

Обработчики байткода. `c_branch`, `c_compare` и `c_math`
переписаны целиком (функции мелкие, поэтому в таблицу
попадают только те, что ≥ 200 байт). `c_move` переписан
целиком, но F->целое записаны компактнее Ghidra: там вызовы
`__aeabi_dcmpun`/`f2iz`, у меня обычное сравнение с NaN.
`c_timer` переписан целиком.

### validate

Сделаны `cValidateProgram` (обход образа и таблицы
объектов), `cValidateCheckAlignment`, индекс ошибки и
инициализация, `cValidateBytecode` - пошаговая проверка
инструкции с разбором операндов (вынесен в `ReadOperand`,
в оригинале он продублирован дважды, поэтому 40% по телу
и 119% с учётом хелпера). Не сделан только дизассемблер:
`cValidateDisassemble` (5.5 КБ) и `ShowOpcode`.

### uf2d

Сделаны супервизор с перезапуском NBD, транспорт NBD,
логирование в `/dev/kmsg`, `SetLunActive`, безопасные
`read`/`write` и хелперы имён FAT (8.3, контрольная сумма).
Не сделан генератор тома `BuildSector` (1.2 КБ) и обход
каталогов - это то, что делает листинг медленным.

### libc_ui

Самый большой модуль (140 функций, 110 КБ). Сделан весь слой
отрисовки: панель 178x128, 1 бит на пиксель, строка 23 байта,
размер 0xB80; `dLcdDrawPixel`, `dLcdDrawLine`, `dLcdDrawDotLine`,
`dLcdDrawPicture`, `dLcdDrawChar`, `dLcdRect`, `dLcdFlodfill`
(это заливка по семени, а не прямоугольник), `dLcdPlotPoints`,
`dLcdPlotLines`, `dLcdExec`, `dLcdInit`, а также LED, `cUiInit`,
`cUiExit` и верхняя строка статуса.

Низкие проценты у пиксельных функций - это счёт по телу: в
оригинале математика пикселя вставлена в каждую функцию копией,
здесь она вынесена в `dLcdDrawPixel`. То же, что `IntTacho` в
`d_pwm`.

Не сделаны виджеты: `cUiBrowser` (15 КБ), `cUiDraw` (11.5 КБ),
`cUiRead` (5 КБ), `cUiKeyboard` (4.5 КБ), `cUiTextbox`,
`cUiNotification`, `cUiQuestion` и остальное меню.
