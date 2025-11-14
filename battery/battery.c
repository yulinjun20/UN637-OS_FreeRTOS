#include "mhscpu.h"

#include <stdio.h>
#include "hardware.h"
#include "user.h"
#include "battery.h"

#define ADC_BUFFER_SIZE     200            //

uint16_t ADC_Buffer[ADC_BUFFER_SIZE];


void BatteryDetect_Init(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  ADC_InitTypeDef ADC_InitStruct;

  Battery_Chrg_ConfigInput();
  // Adc_Init();
}


void Adc_DeInit(void)
{
  SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_ADC, ENABLE);
}

uint32_t Get_BatteryVoltage(void)
{
  uint32_t adc_val;
  uint32_t vol;
  ADC_ChannelSwitch(BAT_DET_ADC_CHANNEL);
  adc_val = ADC_GetResult();
  vol = ADC_CalVoltage(adc_val, BAT_ADC_REF_VOL_VALUE);
  vol = (uint32_t)(((float)vol / BAT_R_L) * (BAT_R_L + BAT_R_H));
  return vol;
}

void test_adc(void)
{
  uint32_t i, u32_PointNumber = 200;

  BatteryDetect_Init();

  while (1)
  {
    for (i = 0; i < u32_PointNumber; i++)
    {
      ADC_Buffer[i] = ADC_GetResult();
    }

    for (i = 0; i < u32_PointNumber; i++)
    {
      printf("ADC %d Value is :%d \t %.3fV \r\n", i, ADC_Buffer[i], ((float)ADC_CalVoltage(ADC_Buffer[i], BAT_ADC_REF_VOL_VALUE)) / 1000);
    }

    delay_ms(2000);
  }
}

const float BatteryPercentage[101][2] =
{
  {4.113, 100},
  {4.104, 99},
  {4.095, 98},
  {4.086, 97},
  {4.077, 96},
  {4.068, 95},
  {4.059, 94},
  {4.050, 93},
  {4.041, 92},
  {4.032, 91},
  {4.023, 90},
  {4.014, 89},
  {4.005, 88},
  {3.996, 87},
  {3.987, 86},
  {3.978, 85},
  {3.969, 84},
  {3.960, 83},
  {3.951, 82},
  {3.942, 81},
  {3.933, 80},
  {3.924, 79},
  {3.915, 78},
  {3.906, 77},
  {3.897, 76},
  {3.888, 75},
  {3.879, 74},
  {3.870, 73},
  {3.861, 72},
  {3.852, 71},
  {3.843, 70},
  {3.834, 69},
  {3.825, 68},
  {3.816, 67},
  {3.807, 66},
  {3.798, 65},
  {3.789, 64},
  {3.780, 63},
  {3.771, 62},
  {3.762, 61},
  {3.753, 60},
  {3.744, 59},
  {3.735, 58},
  {3.726, 57},
  {3.717, 56},
  {3.708, 55},
  {3.699, 54},
  {3.690, 53},
  {3.681, 52},
  {3.672, 51},
  {3.663, 50},
  {3.654, 49},
  {3.645, 48},
  {3.636, 47},
  {3.627, 46},
  {3.618, 45},
  {3.609, 44},
  {3.600, 43},
  {3.591, 42},
  {3.582, 41},
  {3.573, 40},
  {3.564, 39},
  {3.555, 38},
  {3.546, 37},
  {3.537, 36},
  {3.528, 35},
  {3.519, 34},
  {3.510, 33},
  {3.501, 32},
  {3.494, 31},
  {3.487, 30},
  {3.480, 29},
  {3.473, 28},
  {3.465, 27},
  {3.458, 26},
  {3.451, 25},
  {3.444, 24},
  {3.437, 23},
  {3.430, 22},
  {3.423, 21},
  {3.416, 20},
  {3.409, 19},
  {3.402, 18},
  {3.395, 17},
  {3.388, 16},
  {3.381, 15},
  {3.374, 14},
  {3.367, 13},
  {3.361, 12},
  {3.355, 11},
  {3.349, 10},
  {3.343, 9},
  {3.337, 8},
  {3.331, 7},
  {3.326, 6},
  {3.321, 5},
  {3.316, 4},
  {3.312, 3},
  {3.308, 2},
  {3.304, 1},
  {3.300, 0},
};

const float BatteryVoltage_difference[10][2] =
{
	{4130, 5},
	{4120, 15},
	{4100, 25},
  {4000, 40},
  {3900, 45},
  {3800, 50},
  {3700, 54},
  {3600, 56},
  {3500, 58},
  {3400, 60},
};



uint8_t adc_reset_flag = 1;
int get_VerfMeanNum(int usb_status, int vol)
{
  static int average = 0;
  static uint initial_value = 0;
  static int count = 0;
  static int time = 0;
	static int giveup_times = 0;
  static int temp[10] = {0};
  static int first_dis_1 = 1, first_dis_2 = 1;
  int sum = 0, mean_num = 0;
  int plus = 0;
  int i;
  static int Voltage_difference = 0;
  static int Voltage_difference_sum = 0;
  static int start_charge_flag = 0;
	static int Voltage_difference_match = 0;
	static int PowerOnStatus = 0;

	if(adc_reset_flag == 1)
	{
		adc_reset_flag = 0;
		average = 0;
		initial_value = 0;
		count = 0;
		time = 0;
		giveup_times = 0;
		memset(temp,0,10);
		first_dis_1 = 1, first_dis_2 = 1;
		Voltage_difference = 0;
		Voltage_difference_sum = 0;
		start_charge_flag = 0;
		Voltage_difference_match = 0;
		PowerOnStatus = 0;
	}
	
  if (usb_status == 0)
  {
    time = 1;
		if(PowerOnStatus == 0)
		{
			PowerOnStatus = 1;
		}
		
		if(PowerOnStatus == 1)
		{
			
				for (i = 0; i < 10; i++)
				{
					if (vol >= BatteryVoltage_difference[i][0])
					{
						Voltage_difference_match = (unsigned int)BatteryVoltage_difference[i][1];
						break;
					}
					else if (vol < 3400)
					{
						Voltage_difference_match = 65;
						break;
					}
				}
		//	printf("Voltage_difference_match:[%d]  \r\n",Voltage_difference_match);
			
		}		
		else
		{
			  if (start_charge_flag < 6)
				{
					if (average > 3300 && average < 4200)
					{
						start_charge_flag++;
						Voltage_difference = vol - average;
						Voltage_difference_sum += Voltage_difference;
					//	printf("Voltage_difference_sum:[%d]  ,average %d\r\n",Voltage_difference_sum,average);
					}
				}
				else if (start_charge_flag == 6)
				{
					Voltage_difference = Voltage_difference_sum / 6;
					//	printf("Voltage_difference:[%d]  \r\n",Voltage_difference);
				}
		}

    if (first_dis_1 == 1)
    {
      --first_dis_1;
      average = vol - Voltage_difference_match;
	//		printf("first_dis_1 average:[%d]  \r\n",average);
      return average;
    }

    if (Voltage_difference != 0)
    {
      temp[count] = vol - Voltage_difference;
    }
    else
    {
      temp[count] = vol - Voltage_difference_match;
    }
	//	printf("vol:[%d]  \r\n",temp[count]);
  }
  else
  {
		if(PowerOnStatus == 0)
			PowerOnStatus = 2;
    if ((vol <= average + 20 && vol >= average - 20) || giveup_times >= 10)
    {
      temp[count] = vol;
			if(giveup_times > 0)
				giveup_times--;
    }
    else
    {
  //    printf("give up vol=%d", vol);
			
      if (time == 1)
      {
        average = vol;
        time = 0;
      }

			giveup_times++;
			count--;
    }

    start_charge_flag = 0;
    Voltage_difference = 0;
    Voltage_difference_sum = 0;
  }

  count++;

  if (count == 10)
  {
    for (i = 0; i < 10; i++)
    {
      plus += temp[i];
  //    printf("%d-", temp[i]);
    }

    mean_num = plus / 10;
    count = 0;

    for ( i = 0; i < 10; i++)
    {
      sum += (temp[i] - mean_num) * (temp[i] - mean_num);
      temp[i] = 0;
    }

    sum /= 100;
    average = mean_num + sum;
  //  printf("    average = %d , mean_num = %d  sum = %d \r\n", average, mean_num, sum);
  }

  if (first_dis_1 == 1)
  {
    --first_dis_1;

    if (first_dis_2 == 1)
    {
      --first_dis_2;
      average = vol;
      return average;
    }
  }

  return average;
}
int usb_ins = 0;
unsigned int sta_value = 100;
unsigned int sta_vol = 3800;

int StatusBar_get_AdcSampling_Value(void)
{
  unsigned int i;
  unsigned int value = 0;
  static int BatteryPercentage_old = 0;
  static int BatteryPercentage_old_times = 0;
  int Voltage = 0;
	
	if(adc_reset_flag == 1)
	{
		BatteryPercentage_old = 0;
		BatteryPercentage_old_times = 0;
	}
	
  ADC_ChannelSwitch(BAT_DET_ADC_CHANNEL);
  value = ADC_GetResult() * 3;
  //Voltage = ((float)ADC_CalVoltage(value, BAT_ADC_REF_VOL_VALUE)) / 1000;
  Voltage = ADC_CalVoltage(value, BAT_ADC_REF_VOL_VALUE);
  //printf(" vol 1[%d] ",Voltage);
  Voltage = get_VerfMeanNum(usb_ins, Voltage);

 // if (sta_vol != Voltage)
  {
    sta_vol = Voltage;
  //   printf("get vol :***[%d]***\r\n", Voltage);
  }

  for (i = 0; i < 100; i++)
  {
    if (Voltage > BatteryPercentage[i][0] * 1000)
    {
      value = (unsigned int)BatteryPercentage[i][1];
      break;
    }
    else if (Voltage < BatteryPercentage[100][0] * 1000)
    {
      value = 0;
      break;
    }
  }

  if (value > 100)
  {
    return -1;
  }

 // printf(" value:%d old:%d    ", value, BatteryPercentage_old);

  if (BatteryPercentage_old_times > 200 || BatteryPercentage_old == 0)
  {
   // printf(" BatteryPercentage_old_times[%d] old:%d new:%d\r\n", BatteryPercentage_old_times, BatteryPercentage_old, value);
    BatteryPercentage_old = value;
  }

  if (!usb_ins) //charge
  {
    if (value >= BatteryPercentage_old && value <= BatteryPercentage_old + 1 )
    {
      BatteryPercentage_old_times = 0;
      BatteryPercentage_old = value;
      sta_value = BatteryPercentage_old;
      return sta_value;
    }
    else
    {
      BatteryPercentage_old_times++;
      sta_value = BatteryPercentage_old;
      return sta_value;
    }
  }
  else
  {
    if (value <= BatteryPercentage_old && value >= BatteryPercentage_old - 1)
    {
      BatteryPercentage_old_times = 0;
      BatteryPercentage_old = value;
      sta_value = BatteryPercentage_old;
      return sta_value;
    }
    else
    {
      BatteryPercentage_old_times++;
      sta_value = BatteryPercentage_old;
      return sta_value;
    }
  }

}

int get_AdcSampling_Value(void)
{
  //printf("get percent:*[%d]*\r\n", sta_value);
  return sta_value;
}

int get_AdcSampling_Vol(void)
{
  //printf("get percent:*[%d]*\r\n", sta_value);
  return sta_vol;
}