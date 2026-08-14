#include <errno.h>
#include <stdint.h>

static uint8_t *__sbrk_heap_end;
extern uint8_t _end; /* Defined by linker */
extern uint8_t _estack; /* Defined by linker */

void *_sbrk(ptrdiff_t incr)
{
  if (__sbrk_heap_end == 0) {
    __sbrk_heap_end = &_end;
  }

  uint8_t *prev_heap_end = __sbrk_heap_end;
  if (__sbrk_heap_end + incr > &_estack) {
    errno = ENOMEM;
    return (void *)-1;
  }

  __sbrk_heap_end += incr;
  return prev_heap_end;
}
