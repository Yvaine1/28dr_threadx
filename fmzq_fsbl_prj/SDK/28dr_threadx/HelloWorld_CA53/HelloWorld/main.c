#include <stdlib.h>

#include "bspconfig.h"
#include "fmsh_common.h"
#include "platform.h"

#include "tx_api.h"

extern void init_timer(void);

#define DEMO_STACK_SIZE         1024
#define DEMO_BYTE_POOL_SIZE     9120 * 4
#define DEMO_BLOCK_POOL_SIZE    100
#define DEMO_QUEUE_SIZE         100

/* 定义核心掩码 */
#define CORE_0_MASK             0x01           /* 核心 0 */
#define CORE_1_MASK             0x02           /* 核心 1 */
#define CORE_2_MASK             0x04           /* 核心 2 */
#define CORE_3_MASK             0x08           /* 核心 3 */
#define ALL_CORES_MASK          0x0F           /* 所有核心 */

TX_BYTE_POOL            byte_pool_0;
UCHAR                   memory_area[DEMO_BYTE_POOL_SIZE];

TX_THREAD               t0, t1, t2, t3;

void    t0_entry(ULONG thread_input);
void    t1_entry(ULONG thread_input);
void    t2_entry(ULONG thread_input);
void    t3_entry(ULONG thread_input);

static unsigned int get_core_id(void)
{
    unsigned long id;
    __asm volatile ("mrs %0, MPIDR_EL1" : "=r" (id));
    return (unsigned int)(id & 0xFF);
}

void    tx_application_define(void *first_unused_memory)
{
    CHAR    *pointer_t0 = TX_NULL;
    CHAR    *pointer_t1 = TX_NULL;
    CHAR    *pointer_t2 = TX_NULL;
    CHAR    *pointer_t3 = TX_NULL;
    
    tx_byte_pool_create(&byte_pool_0, "byte pool 0", memory_area, DEMO_BYTE_POOL_SIZE);
    tx_byte_allocate(&byte_pool_0, (VOID **)&pointer_t0, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_byte_allocate(&byte_pool_0, (VOID **)&pointer_t1, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_byte_allocate(&byte_pool_0, (VOID **)&pointer_t2, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_byte_allocate(&byte_pool_0, (VOID **)&pointer_t3, DEMO_STACK_SIZE, TX_NO_WAIT);

    tx_thread_create(&t0, "t0", t0_entry, 0, pointer_t0, DEMO_STACK_SIZE,1, 1, 4, TX_AUTO_START);
    tx_thread_smp_core_exclude(&t0, 0xE);
    tx_thread_create(&t1, "t1", t1_entry, 1, pointer_t1, DEMO_STACK_SIZE,1, 1, 4, TX_AUTO_START);
    tx_thread_smp_core_exclude(&t1, 0xD);
    tx_thread_create(&t2, "t2", t2_entry, 2, pointer_t2, DEMO_STACK_SIZE,1, 1, 4, TX_AUTO_START);
    tx_thread_smp_core_exclude(&t2, 0xB);
    tx_thread_create(&t3, "t3", t3_entry, 3, pointer_t3, DEMO_STACK_SIZE,1, 1, 4, TX_AUTO_START);
    tx_thread_smp_core_exclude(&t3, 0x7);
}

static int a=0,b=0,c=0,d=0;

void    t0_entry(ULONG thread_input)
{
    ULONG tick_count = 0;
    const ULONG PRINT_INTERVAL = 100;
    
    while(1)
    {
        if(get_core_id()==0)
        {
            a++;
            tick_count++;
            
            if (tick_count >= PRINT_INTERVAL)
            {
                tick_count = 0;
                fmsh_print("a=%d, b=%d, c=%d, d=%d (core %d)\r\n", 
                    a, b, c, d, get_core_id());
            }
            tx_thread_sleep(100);
        }
    }
}

void    t1_entry(ULONG thread_input)
{

    while(1)
    {
      if(get_core_id()==1)
      {
        b++;
        tx_thread_sleep(100);
      }
    }
}

void    t2_entry(ULONG thread_input)
{

    while(1)
    {
      if(get_core_id()==2)
      {
        c++;
        tx_thread_sleep(100);
      }
    }
}

void    t3_entry(ULONG thread_input)
{

    while(1)
    {
      if(get_core_id()==3)
      {
        d++;
        tx_thread_sleep(100);
      }
    }
}

int main (void)
{
    init_platform();
    init_timer();
    tx_kernel_enter();

    return 0;
}
