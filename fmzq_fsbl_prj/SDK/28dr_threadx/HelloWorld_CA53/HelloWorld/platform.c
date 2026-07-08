/*
 * Uncomment one of the following two lines, depending on the target,
 * if ps7/psu init source files are added in the source directory for
 * compiling example outside of IAR.
 */
#include "fmsh_common.h"
#include "fmsh_print.h"
#include "fmsh_psu_parameters.h"
#include "psu_init.h"

void init_platform ()
{
    int ret = PSU_INIT_SUCCESS;

#if PS_PREINITED == 0
    ret = psu_init();
#endif
    init_uart();

    if (ret != PSU_INIT_SUCCESS)
    {
        fmsh_print("PS_INIT_FAIL!\n\r");
        while (1)
        {
        };
    }

#if (USE_DDR == 1) && (PS_PREINITED == 0)
#if (DDR_SIZE >= 0x80000000)
    Fmsh_SetTlbAttributesRange(0x0, 0x7f000000, ATTR_MEM);
    Fmsh_SetTlbAttributesRange(0x7f000000, 0x1000000, ATTR_MEM_NC);
#else  /*DDR_SIZE*/
    Fmsh_SetTlbAttributesRange(0x0, DDR_SIZE - 0x1000000, ATTR_MEM);
    Fmsh_SetTlbAttributesRange(DDR_SIZE - 0x1000000, 0x1000000, ATTR_MEM_NC);
#endif /*DDR_SIZE*/
#endif /*(USE_DDR == 1) && (PS_PREINITED == 0)*/

    Fmsh_ICacheEnable();

#if (DCACHE_ENABLE == 1)
    Fmsh_DCacheEnable();
#endif
}

void cleanup_platform () {}
