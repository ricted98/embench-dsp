/* Board support for the Cheshire SoC

   SPDX-License-Identifier: GPL-3.0-or-later */

#include <stdint.h>

#include "dif/uart.h"
#include "params.h"
#include "regs/cheshire.h"
#include "support.h"
#include "util.h"

#ifndef CHS_CORE_FREQ
#define CHS_CORE_FREQ 200000000
#endif

/* Scratch register that gates the profiler around the timed region */
#define ROI_SCRATCH_IDX 8

static uint64_t cycles_start, cycles;

void
init_board (void)
{
  uart_init (&__uart_base_addr__, CHS_CORE_FREQ, __BOOT_BAUDRATE);
}

void __attribute__ ((noinline))
start_trigger (void)
{
  CHS_REGS->scratch[ROI_SCRATCH_IDX].w = 1;
  cycles_start = get_mcycle ();
}

void __attribute__ ((noinline))
stop_trigger (void)
{
  cycles = get_mcycle () - cycles_start;
  CHS_REGS->scratch[ROI_SCRATCH_IDX].w = 0;
}

int __attribute__ ((noinline))
get_ccnt (void)
{
  return (int) cycles;
}

int __real_main (int argc, char *argv[]);

int
__wrap_main (int argc, char *argv[])
{
  int ret = __real_main (argc, argv);
  uart_write_flush (&__uart_base_addr__);
  return ret;
}
