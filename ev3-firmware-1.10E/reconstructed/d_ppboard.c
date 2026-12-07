/*
 *  d_ppboard.c  --  placeholder module for the "pp board" (production test board)
 *
 *  Reconstructed from d_ppboard.ko of firmware 1.10E.
 *
 *  The module is a stub: it registers nothing, maps nothing and does not
 *  touch the hardware.  It exists only so that insmod/rmmod of the standard
 *  driver set succeeds on boards that have no pp board fitted.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Tommy Christian Pedersen");
MODULE_DESCRIPTION(MODULE_NAME);

module_init(ModuleInit);
module_exit(ModuleExit);

#define   MODULE_NAME         "ppboard_module"


/*  No state, no tables: .data and .bss are empty in the binary.  */


int ModuleInit(void)
{
  return 0;
}


void ModuleExit(void)
{
}
