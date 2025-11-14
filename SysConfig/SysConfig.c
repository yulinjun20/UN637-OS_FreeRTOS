#include "MyCustomConfig.h"
#include "SysConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

void SysClk_Init(unsigned long sysfrequency)
{
#if (MH1903_SELECT_EXT12MHZ_ENABLE == 1)
       SYSCTRL_SYSCLKSourceSelect(SELECT_EXT12M);
#else
      SYSCTRL_SYSCLKSourceSelect(SELECT_INC12M);
#endif

    switch(sysfrequency)
    {
        case SYS_FREQUENCY_108MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_108MHz);
        }
        break;
        case SYS_FREQUENCY_120MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_120MHz);
        }
        break;
        case SYS_FREQUENCY_132MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_132MHz);
        }
        break;
        case SYS_FREQUENCY_144MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_144MHz);
        }
        break;
        case SYS_FREQUENCY_156MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_156MHz);
        }
        break;
        case SYS_FREQUENCY_168MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_168MHz);
        }
        break;
        case SYS_FREQUENCY_180MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_180MHz);
        }
        break;
        case SYS_FREQUENCY_192MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_192MHz);
        }
        break;
        case SYS_FREQUENCY_204MHZ:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_204MHz);
        }
        break;
        default:
        {
            SYSCTRL_PLLConfig(SYSCTRL_PLL_180MHz);
        }
        break;
    }
    SYSCTRL_PLLDivConfig(SYSCTRL_PLL_Div_None);
    SYSCTRL_HCLKConfig(SYSCTRL_HCLK_Div2);
    SYSCTRL_PCLKConfig(SYSCTRL_PCLK_Div2);	/* PCLK >= 48M */
}

void PrintSystemInfo(void)
{
    SYSCTRL_ClocksTypeDef ClocksStructure;

    printf("Unifou demo on mh1903\r\n");
    printf("compiler:");
#ifdef __ARMCC_VERSION
    printf("ARMCC\r\n");
#elif defined(__ICCARM__)
    printf("ICCARM\r\n");
#elif defined(__GNUC__)
    printf("GNUC\r\n");
#endif
    printf("build time:%s %s\r\n", __DATE__, __TIME__);
    SYSCTRL_GetClocksFreq(&ClocksStructure);
    printf("PLL_Frequency :%dHz\r\n", ClocksStructure.PLL_Frequency);
    printf("CPU_Frequency :%dHz\r\n", ClocksStructure.CPU_Frequency);
    printf("HCLK_Frequency:%dHz\r\n", ClocksStructure.HCLK_Frequency);
    printf("PCLK_Frequency:%dHz\r\n", ClocksStructure.PCLK_Frequency);
    printf("SYSCTRL->FREQ_SEL=0x%08X\r\n", SYSCTRL->FREQ_SEL);
}


#endif

