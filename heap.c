#include "heap.h"
#include "serial.h"

extern char kernel_end;

static unsigned char *heap_start;
static unsigned char *heap_end;
static unsigned char *heap_current;

#define HEAP_SIZE (16 * 1024 * 1024) // 16MB heap مبدئي

static inline unsigned int align4(unsigned int addr)
{
    return (addr + 3) & ~3;
}

void heap_init(void)
{
    heap_start = (unsigned char *)&kernel_end;
    heap_start = (unsigned char *)align4((unsigned int)heap_start);

    heap_current = heap_start;
    heap_end = heap_start + HEAP_SIZE;

    serial_write("Heap initialized\n", 17);
}
void* kmalloc(unsigned int size)
{
    size = align4(size);

    if (heap_current + size >= heap_end)
    {
        serial_write("Heap OOM\n", 9);
        return 0;
    }

    void* ptr = heap_current;
    heap_current += size;

    return ptr;
}
void test_heap()
{
    int *a = (int*)kmalloc(4);
    int *b = (int*)kmalloc(4);

    *a = 10;
    *b = 20;

    serial_write("Heap test done\n", 15);
}