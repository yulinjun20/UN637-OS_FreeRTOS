#ifndef _ICC_H_
#define _ICC_H_

#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD


#define SUCCESS                    0
#define ICC_VCCMODEERR             (-2500)  
#define ICC_INPUTSLOTERR           (-2501)  
#define ICC_VCCOPENERR             (-2502)  
#define ICC_ICCMESERR              (-2503)  

#define ICC_T0_TIMEOUT             (-2200)  
#define ICC_T0_MORESENDERR         (-2201)  
#define ICC_T0_MORERECEERR         (-2202)  
#define ICC_T0_PARERR              (-2203)  
#define ICC_T0_INVALIDSW           (-2204)  

#define ICC_DATA_LENTHERR          (-2400)  
#define ICC_PARERR                 (-2401)  
#define ICC_PARAMETERERR           (-2402)  
#define ICC_SLOTERR                (-2403)  
#define ICC_PROTOCALERR            (-2404)  
#define ICC_CARD_OUT               (-2405)  
#define ICC_NO_INITERR             (-2406)  
#define ICC_ICCMESSOVERTIME        (-2407)  

#define ICC_ATR_TSERR              (-2100)  
#define ICC_ATR_TCKERR             (-2101)  
#define ICC_ATR_TIMEOUT            (-2102)  
#define ICC_TS_TIMEOUT             (-2115)  
#define ICC_ATR_TA1ERR             (-2103)  
#define ICC_ATR_TA2ERR             (-2104)  
#define ICC_ATR_TA3ERR             (-2105)  
#define ICC_ATR_TB1ERR             (-2106)  
#define ICC_ATR_TB2ERR             (-2107)  
#define ICC_ATR_TB3ERR             (-2108)  
#define ICC_ATR_TC1ERR             (-2109)  
#define ICC_ATR_TC2ERR             (-2110)  
#define ICC_ATR_TC3ERR             (-2111)  
#define ICC_ATR_TD1ERR             (-2112)  
#define ICC_ATR_TD2ERR             (-2113)  
#define ICC_ATR_LENGTHERR          (-2114)  

#define ICC_T1_BWTERR              (-2300)  
#define ICC_T1_CWTERR              (-2301)  
#define ICC_T1_ABORTERR            (-2302)  
#define ICC_T1_EDCERR              (-2303)  
#define ICC_T1_SYNCHERR            (-2304)  
#define ICC_T1_EGTERR              (-2305)  
#define ICC_T1_BGTERR              (-2306)  
#define ICC_T1_NADERR              (-2307)  
#define ICC_T1_PCBERR              (-2308)  
#define ICC_T1_LENGTHERR           (-2309)  
#define ICC_T1_IFSCERR             (-2310)  
#define ICC_T1_IFSDERR             (-2311)  
#define ICC_T1_MOREERR             (-2312)  
#define ICC_T1_PARITYERR           (-2313)  
#define ICC_T1_INVALIDBLOCK        (-2314)  

#define ICC_ER_DAIN                (-2600)  
#define ICC_ER_DNIN                (-2601)  
#define ICC_ER_NOCD                (-2602)  
#define ICC_ER_SYSF                (-2603)  
#define ICC_ER_TMOT                (-2604)  
#define ICC_ER_AFTM                (-2605)  
#define ICC_ER_INVA                (-2606)  
#define ICC_ER_PAER                (-2607)  
#define ICC_ER_FRAM                (-2608)  
#define ICC_ER_EDCO                (-2609)  
#define ICC_ER_INFR                (-2610)  
#define ICC_ER_INFN                (-2611)  
#define ICC_ER_INDN                (-2612)  
#define ICC_ER_INPA                (-2613)  
#define ICC_ER_TOPS                (-2614)  
#define ICC_ER_INPS                (-2615)  
#define ICC_ER_DOVR                (-2616)  
#define ICC_ER_NSFN                (-2617)  
#define ICC_ER_NSDN                (-2618)  
#define ICC_ER_NSPR                (-2619)  
#define ICC_ER_MEMF                (-2620)  

#define   CRD_VCC_0V       0
#define   CRD_VCC_5V       1
#define   CRD_VCC_3V       2
#define   CRD_VCC_1_8V     3



#define  USER_CARD   0
#define  SAM1_CARD   2
#define  SAM2_CARD   1



void s_IccInit(void);

#endif

#endif

