/*
 *  c_timer.c  --  bytecode timer opcodes
 *
 *  Reconstructed from c_timer.o of firmware 1.10E.
 *
 *  The VM keeps a millisecond clock and a microsecond clock.  TIMER_WAIT
 *  stores "now + interval", TIMER_READY blocks until that deadline, and
 *  TIMER_READ returns the time since the program started.
 *  Официальный исходник этого модуля лежит в original/ и покрывает
 *  его целиком. Этот файл — независимая реконструкция по дизассемблеру,
 *  оставленная как перекрёстная проверка, а не как источник сборки.
 */

#include  <sys/time.h>

#include  "lms2012.h"


/*  Milliseconds since the epoch.  */
long cTimerGetmS(void)
{
  struct timeval  Now;

  gettimeofday(&Now, NULL);

  return (long)Now.tv_sec * 1000 + (long)Now.tv_usec / 1000;
}


/*  Microseconds since the epoch.  */
int cTimerGetuS(void)
{
  struct timeval  Now;

  gettimeofday(&Now, NULL);

  return (int)(Now.tv_sec * 1000000 + Now.tv_usec);
}


/*  TIMER_WAIT: remember the deadline.  */
void cTimerWait(void)
{
  int  Interval = *(int *)PrimParPointer();

  *(int *)PrimParPointer() = (int)cTimerGetmS() + Interval;
}


/*  TIMER_READY: block until the deadline has passed.  */
void cTimerReady(void)
{
  unsigned int  Status = 0x1000;
  int           Ip     = GetObjectIp();
  unsigned int  Deadline = *(unsigned int *)PrimParPointer();
  unsigned int  Now      = (unsigned int)cTimerGetmS();

  if (Deadline <= Now)
  {
    Status = 0x100;
  }

  if (Status == 0x1000)
  {
    SetObjectIp(Ip - 1);
  }

  SetDispatchStatus(Status);
}


/*  TIMER_READ: milliseconds since the program started.  */
void cTimerRead(void)
{
  int  *Dst  = (int *)PrimParPointer();
  int   Now  = (int)cTimerGetmS();
  int   Prog = CurrentProgramId();

  *Dst = Now - *(int *)(Prog * 0x114 + 0x11130);
}


/*  TIMER_READ_US: the raw microsecond clock.  */
void cTimerReaduS(void)
{
  *(int *)PrimParPointer() = cTimerGetuS();
}
