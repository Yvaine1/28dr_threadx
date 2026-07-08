
#include "fmsh_common.h"
#include "tx_port.h"
#include "fmsh_gic.h"
#include "fmsh_gic_hw.h"
#include "fmsh_ttc_public.h"
FTtcPs_T timer;
#define timer_n    1

void TickHandler();
extern void   _tx_timer_interrupt(void);
void FGicPs_CommonInit (FGicPs *IntcInstance)
{
    FGicPs_SetupInterruptSystem(IntcInstance);
    FMSH_ExceptionRegisterHandler(
        FMSH_EXCEPTION_ID_IRQ_INT,
        (FMSH_ExceptionHandler)FGicPs_InterruptHandler_IRQ, IntcInstance);
}

static int32_t prvInitialiseTimer (FTtcPs_T *timer)
{
    FTtcPs_Config *pxTimerConfig;

    /* Initialize triple-timer driver */
    pxTimerConfig = FTtcPs_LookupConfig(FPAR_TTCPS_0_DEVICE_ID);
    FTtcPs_init(timer, pxTimerConfig);

    /* Stop timer */
    FTtcPs_setTimerEnble(timer, timer_n, FMSH_clear);
    FTtcPs_setTimerMode(timer, timer_n, user_DefinedCount_mode);
    FTtcPs_setTIMERPWM(timer, timer_n, FMSH_clear);
    FTtcPs_TimerNLoadCount(timer, timer_n, FPAR_TTCPS_0_TTC_CLK_FREQ_HZ/1000);
    FTtcPs_setTimerInterruptMask(timer, timer_n, FMSH_clear);

    /* Start Timer */
    FTtcPs_setTimerEnble(timer, timer_n, FMSH_set);

    return 0;
}

static int prvInstallTickInterrupt (FGicPs *IntcInstance)
{
    FGicPs_Connect(IntcInstance, TTC0_1_INT_ID,
                    (FMSH_InterruptHandler)TickHandler, 0);
    
    FGicPs_SetPriorityTriggerType(IntcInstance, TTC0_1_INT_ID, 0, 0);
    FGicPs_Enable(IntcInstance, TTC0_1_INT_ID);
    return 0;
}

void TickHandler (void)
{
    FTtcPs_ClearTimerNInterrupt(&timer, timer_n);
    _tx_timer_interrupt();
}

void init_timer()
{
    FGicPs_CommonInit(&IntcInstance);
    prvInitialiseTimer(&timer);
    prvInstallTickInterrupt(&IntcInstance);
}

void vStartCore()
{
    uint32_t value;
    value = FMSH_ReadReg(0xfd1a0000, 0x104);
    value &= ~((0x1 << 1) | (0x1 << 2) | (0x1 << 3) |   // 清除 APU_RST[3:1]
           (0x1 << 11) | (0x1 << 12) | (0x1 << 13)); // 清除 APU_PWRON[3:1]
    FMSH_WriteReg(0xfd1a0000, 0x104, value);
}

void secondary_core_early_init()
{
    FGicPs_CPUWriteReg(&IntcInstance, FGicPs_CPU_PRIOR_OFFSET, 0xF0U);
    FGicPs_CPUWriteReg(&IntcInstance, FGicPs_CONTROL_OFFSET, 0xA3U);
}