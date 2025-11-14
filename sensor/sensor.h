#ifndef _SENSOR_H_
#define _SENSOR_H_

#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (SENSOR_ENABLE == 1)



#include <string.h>
#include <stdio.h>
#include "mhscpu.h"
#include "mhscpu_sensor.h"
#include "mhscpu_ssc.h"
#include "user.h"
#define EXT_ANA_ATTACK_TEST
// #define SOFT_ATTACK_TEST

#define EXT_ATTACK_TEST
#define EXT_ATTACK_ALL_STATIC_HIGH	
//#define EXT_ATTACK_ALL_STATIC_LOW_WITH_PULL_UP	
// #define EXT_ATTACK_ALL_STATIC_LOW_WITHOUT_PULL_UP	
//#define EXT_ATTACK_ALL_DYNAMIC		
// #define EXT_ATTACK_DYNAMIC_AND_STATIC_WITH_PULL_UP
// #define EXT_ATTACK_DYNAMIC_AND_STATIC_WITHOUT_PULL_UP


#define ANA_ATTACK_TEST

#define ANA_ATTACK_VOL_HIGH
#define ANA_ATTACK_VOL_LOW
#define ANA_ATTACK_TEMPER_HIGH
#define ANA_ATTACK_TEMPER_LOW
// #define ANA_ATTACK_MESH 
//#define ANA_ATTACK_VOLGLITCH
//#define ANA_ATTACK_XTAL32K
// #define ANA_ATTACK_ALL




#define EXTSCN_0							0x1
#define EXTSCN_1							0x2
#define EXTSCN_2							0x4
#define EXTSCN_3							0x8
#define EXTSCN_VL							(0x1<<13)
#define EXTSCN_VH							(0x1<<12)
#define EXTSCN_TL							(0x1<<15)
#define EXTSCN_TH							(0x1<<14)

void SENSOR_Configuration(void);

void clearBPK(void);


void SENSOR_IRQHandler(void);

void SSC_IRQHandler(void);


void NVIC_Configuration(void);

void SENSOR_NVIC_Enable(void);

void SENSOR_NVIC_Disenable(void);


#endif

#endif

#endif



















