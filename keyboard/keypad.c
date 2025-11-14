#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (KEYBOARD_ENABLE == 1)


#include <stdlib.h>
#include <stdio.h>
//#include "uart.h"
#include "mhscpu.h"
#include "keypad.h"
#include "mhscpu_exti.h"
#include "user.h"
//#include "timer.h"
#include "hardware.h"
//#include "sys_lcd.h"

//#define printf

unsigned short g_iStartX,g_iStartY;
//extern int  g_byStartX, g_byStartY;

DWORD g_dwPreDisplayLen = 0;

// Á§∫‰æãÔºöÂÖ®Â±ÄÂèòÈáèÊù•Â≠òÂÇ®ÊåâÈîÆÊùøÁöÑÊúÄÊñ∞Áä∂ÊÄÅ

static  const unsigned char Key_Tab[26]={
       KEYFN, KEY0, KEYALPHA,    // 0  1 2
    	KEYCANCEL,   KEYCLEAR,       KEYENTER,     // 3  4  5
    	KEY7,   KEY8,       KEY9,     // 6 7 8
    	KEY4,   KEY5,       KEY6,    // 9 10 11
    	KEY1,         KEY2,      KEY3,       // 12  13 14
    	KEYUP,         KEYDOWN,       KEYMENU,  // 15 16 17
    	0,         0,       0,         0,
    	0,         0 
    	};


#define  KB_BUF_MAX      27
volatile static unsigned char kb_buf[KB_BUF_MAX];
volatile static unsigned char kb_in_ptr;   
volatile static unsigned char kb_out_ptr;
volatile static unsigned char kb_buf_over;
volatile static int  kb_Buffer_Busy;   

static unsigned char KeyEnable_Flag = 0;

BYTE g_iKbStopSoundFlag = 1;  

//static void KB_Pushed_Isr( int event);
//static void key_timer_interrupt(void);

typedef enum
{
     BUTTON_IDLE,
     BUTTON_DEBOUNCE,     
     BUTTON_RELEASE,
};

static unsigned char key_status;
static unsigned char keybutton_value_back = 0x0f;



//extern unsigned char guc_KB_Module_Is_OK;

void keybutton_isr(void);

#define Lcd_SetFont
#define Lcd_SetAttr
#define Lcd_Printf
#define Lcd_Gotoxy
#define Lcd_ClrLine

//#define Lib_LcdCls()    Lcd_Cls()
//#define Lib_Lcdprintf    Lcd_Printf
//#define Lib_LcdSetFont   Lcd_SetFont
//#define Lib_LcdGotoxy    Lcd_Gotoxy
//#define Lib_LcdDrawLine   Lcd_DrawLine
//#define Lcd_Restore


//#define printf  

#if (KCU_ENABLE == 1)

void enable_kb()
{ 
//    KCU_Cmd(ENABLE);
//KCU_ITConfig(KCU_IT_PUSH  | KCU_IT_RELEASE, ENABLE); 
  KeyEnable_Flag = 1;
printf("enable kb\r\n");
}

void disable_kb()
{
//    KCU_Cmd(DISABLE);
//KCU_ITConfig(KCU_IT_PUSH  | KCU_IT_RELEASE, DISABLE); 
printf("disable kb\r\n");
    KeyEnable_Flag = 0;
}

void s_KbInit(void)
{
    int i;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_KBD, ENABLE);
    SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_KBD, ENABLE);

    for(i=0;i<KB_BUF_MAX;i++)
    {
        kb_buf[i]=0xff;
    }

    kb_in_ptr = 0;
    kb_out_ptr = 0;
    kb_buf_over = 0;
    kb_Buffer_Busy = 0;

    g_iKbStopSoundFlag = 0;

    KeyBoard_GpioPin_Config();
    
    NVIC_InitStructure.NVIC_IRQChannel = KBD_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = KB_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = KB_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    key_status = BUTTON_IDLE;

    Lib_KbFlush();
    //  disable_kb();
    KCU_Cmd(ENABLE);
    enable_kb();
    //disable_kb();
}

void KEYBOARD_IRQHandler(void)
{
	uint32_t tmpEvenReg = 0;
       unsigned  char row = 0, col = 0;
       
	 if (KCU_GetITStatus(KCU_IT_RELEASE))
        {
        		printf("kcu release interrput in\r\n");
        	//read Even register to clear The Interrup
        	tmpEvenReg = KCU_GetEvenReg();
        //	printf("kcu event is : %08X\r\n",tmpEvenReg);
      //      printf("output pin %d\n", (tmpEvenReg >> 4) & 0x0F);
      //      printf("input  pin %d\n", (tmpEvenReg) & 0x0F);
            s_KeyReleased();
        }
        else if (KCU_GetITStatus(KCU_IT_PUSH))
        {
            printf("kcu push get in\r\n");
            //read Even register to clear The status reg
            tmpEvenReg = KCU_GetEvenReg();
       //     printf("kcu event is : %08X\r\n",tmpEvenReg);
      //      printf("output pin %d\r\n", (tmpEvenReg >> 4) & 0x0F);
       //     printf("input  pin %d\r\n", (tmpEvenReg) & 0x0F);
            row = (tmpEvenReg >> 4) & 0x0F;
            col = (tmpEvenReg) & 0x0F;

            if(KeyEnable_Flag && (key_status == BUTTON_IDLE) )
            {
                    if (!g_iKbStopSoundFlag)
                    {
                     //   printf("g_iKbStopSoundFlag\r\n");
#if  (BEEP_ENABLE == 1)
                        Pwm_Beep();
#endif
                    }
                    if((kb_buf_over==0)&&(kb_Buffer_Busy==0))
                    {
                    #ifdef KB_ROW_START
                            row -= KB_ROW_START;
              //              printf("i=%d\r\n", row * KB_COL_SIZE + col);
                            kb_buf[kb_in_ptr]=Key_Tab[row * KB_COL_SIZE + col];
                    #else
                           row -= KB_COL_SIZE; //row -= 3;
                //           printf("i=%d\r\n", row * KB_COL_SIZE + col); //printf("i=%d\r\n", row * 3 + col);
                           kb_buf[kb_in_ptr]=Key_Tab[row * KB_COL_SIZE + col];  // kb_buf[kb_in_ptr]=Key_Tab[row * 3 + col]; 
					#endif

				        s_KeyPressed();
				        s_SetKeyValue(Key_Tab[row * KB_COL_SIZE + col]);
						
                           kb_in_ptr++;
                    	if(kb_in_ptr>=KB_BUF_MAX)
                    		kb_in_ptr=0;
                    	if(kb_in_ptr==kb_out_ptr)
                    		kb_buf_over=1;
                    }
					else
					{
					#ifdef KB_ROW_START
                            row -= KB_ROW_START;
               //             printf("i=%d\r\n", row * KB_COL_SIZE + col);
                            kb_buf[kb_in_ptr]=Key_Tab[row * KB_COL_SIZE + col];
                    #else
                           row -= KB_COL_SIZE; //row -= 3;
               //            printf("i=%d\r\n", row * KB_COL_SIZE + col); //printf("i=%d\r\n", row * 3 + col);
                           kb_buf[kb_in_ptr]=Key_Tab[row * KB_COL_SIZE + col];  // kb_buf[kb_in_ptr]=Key_Tab[row * 3 + col]; 
					#endif

				        s_KeyPressed();
				        s_SetKeyValue(Key_Tab[row * KB_COL_SIZE + col]);
					}
            }
        }
	
    NVIC_ClearPendingIRQ(KBD_IRQn);	
}

void s_KeyConvertToLVKey(uint32_t in, uint32_t *out)
{
	switch(in)
	{
		case KEYUP:
		{
			//*out = 0x11;
			*out = 0x0b;
		}
		break;
		case KEYDOWN:
		{
			//*out = 0x12;
			*out = 0x09;
		}
		break;
		case KEYENTER:
		{
			*out = 0x0A;
		}
		break;
		case KEYBACKSPACE:
		case KEYCANCEL:
		{
			*out = 0x08;
		}
		break;
		default:
			*out = in;
		break;
	}
}

#else

BYTE keystatus;
#define KEY_UNSURE    0
#define KEY_UP        1
#define KEY_DOWN      2

static void  key_timer_interrupt(void);


void enable_kb()
{ 
#if (KB_COL_SIZE == 1)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN, EXTI_Trigger_Falling);
#elif (KB_COL_SIZE == 2)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN, EXTI_Trigger_Falling);
#elif (KB_COL_SIZE == 3)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN, EXTI_Trigger_Falling);
#elif (KB_COL_SIZE == 4)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN, EXTI_Trigger_Falling);
#elif (KB_COL_SIZE == 5)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN | KB_4_GPIO_PIN, EXTI_Trigger_Falling);
#elif (KB_COL_SIZE == 6)
    EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN | KB_4_GPIO_PIN | KB_5_GPIO_PIN, EXTI_Trigger_Falling);
#endif
}

void disable_kb()
{
#if (KB_COL_SIZE == 1)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN, EXTI_Trigger_Off);
#elif (KB_COL_SIZE == 2)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN, EXTI_Trigger_Off);
#elif (KB_COL_SIZE == 3)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN, EXTI_Trigger_Off);
#elif (KB_COL_SIZE == 4)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN, EXTI_Trigger_Off);
#elif (KB_COL_SIZE == 5)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN | KB_4_GPIO_PIN, EXTI_Trigger_Off);
#elif (KB_COL_SIZE == 6)
        EXTI_LineConfig(KB_IN_EXTI_LINE, KB_0_GPIO_PIN | KB_1_GPIO_PIN | KB_2_GPIO_PIN | KB_3_GPIO_PIN | KB_4_GPIO_PIN  | KB_5_GPIO_PIN, EXTI_Trigger_Off);
#endif
}

void s_KbInit(void)
{
    int i;
    KCU_InitTypeDef KCU_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    for(i=0;i<KB_BUF_MAX;i++)
    {
        kb_buf[i]=0xff;
    }

    kb_in_ptr = 0;
    kb_out_ptr = 0;
    kb_buf_over = 0;
    kb_Buffer_Busy = 0;

    g_iKbStopSoundFlag =  0;

    KeyBoard_GpioPin_Config();

    for(i = 0; i < KB_ROW_SIZE; i++)
    {
        KB_GpioPin_Write(KB_ROW_START_PIN+i, 0);
    }
    

    Lib_KbFlush();
    //  disable_kb();
  //  KCU_Cmd(ENABLE);
    enable_kb();
   // disable_kb();
    Lib_KbFlush();
}

void KB_IN_EXTI_IRQHandler(void)
{
    unsigned char inputs;
    int i;

    //  printf("EXTI1_IRQHandler In\r\n");
    //  printf("EXTI1_GPIO_Status %08X\r\n", EXTI_GetITLineStatus(EXTI_Line2));
        EXTI_ClearITPendingBit(KB_IN_EXTI_LINE);
        NVIC_ClearPendingIRQ(KB_IN_EXTI_IRQ);


       disable_kb();

    keystatus = KEY_UNSURE;
    //   inputs = (GPIO_ReadInputData(GPIOC) >> 5) & 0xff;

    inputs = 0;
  //  inputs = (KB_2_PIN_VALUE << 2) | (KB_1_PIN_VALUE << 1) |(KB_0_PIN_VALUE << 0);
    
    for(i = 0; i < KB_COL_SIZE; i++)   
    {
          inputs <<= 1;
          inputs |=KB_GpioPin_Read(KB_COL_SIZE - i - 1);
    }
    
    printf("%s %d %08x\r\n",__FUNCTION__,__LINE__,inputs);  

    s_SetKbTimerEvent(key_timer_interrupt,10);

}

int JudgeZeroBitNo(unsigned int value, unsigned char col_width)
{
    int i;
    int zero_cnt;
    unsigned int temp;

    temp = value;
    for(i = 0; i < col_width; i++)
    {
         if((temp & 0x01) == 0)
         {
              return (1 << i);
         }
         temp >>= 1;
    }

    return 0;
}

int JudgeZeroBitCnt(unsigned int value, unsigned char col_width)
{
    int i;
    int zero_cnt;
    unsigned int temp;

    temp = value;
    zero_cnt = 0;
    for(i = 0; i < col_width; i++)
    {
         if((temp & 0x01) == 0)
         {
              zero_cnt++;
         }
         temp >>= 1;
    }

    return zero_cnt;
}

int IsMultiKeyPressed(unsigned int value, unsigned char col_width)
{
    int ret;
    ret = JudgeZeroBitCnt(value, col_width);

    if(ret > 2)
    {
          return 1;
    }

    return 0;
}

static void  key_timer_interrupt(void) 
{
	unsigned  char row = 0, col, count=0, found = 0;
	unsigned char state, inputs;
	static BYTE i = 0;
	int j,k;
	
	for (i=0;i<KB_ROW_SIZE;i++)
	{
        //    KB_3_PIN_HIGH;
        //    KB_4_PIN_HIGH;
       //     KB_5_PIN_HIGH;
        //    KB_6_PIN_HIGH;
        //    KB_7_PIN_HIGH;
         //   KB_8_PIN_HIGH;

                for(k = 0; k < KB_ROW_SIZE; k++)
                {
                    KB_GpioPin_Write(KB_ROW_START_PIN + k, 1);
                }
                
                KB_GpioPin_Write(KB_ROW_START_PIN + i, 0);
                

                inputs = 0;
                for(k = 0; k < KB_COL_SIZE; k++)   
                {
                    inputs <<= 1;
                    inputs |=KB_GpioPin_Read(KB_COL_SIZE - k - 1);
                }
        
	//	printf("i:%d %02x\r\n",i,inputs);
		// Check if a column is low
		
		//lite_printf("i:%d %02x\r\n",i,inputs);
              if(IsMultiKeyPressed(inputs, KB_COL_SIZE))
		{
			found = 2;//∂‡∏ˆ∞¥º¸
		}
		else if(JudgeZeroBitCnt(inputs, KB_COL_SIZE) != 0)  //else if( ( inputs & 0x07) != 0x07)
		{
			if(found!=0) found = 2;//∂‡∏ˆ∞¥º¸
			else 
			{
				found=1;
				row = i;
			//	printf("row:%d\r\n",row);
				col = inputs;
			}
		}
	}
	//lite_printf("found:%d\r\n",found);

	if(!found)// if no key press, return
	{

		if(keystatus == KEY_DOWN)//À…ø™ÀÕº¸÷µ£¨Ω´º¸÷µ¥Êbufµƒ¥˙¬Î∑≈‘⁄’‚
		{

		}
		keystatus = KEY_UP;
		
                for(k = 0; k < KB_ROW_SIZE; k++)
                {
                    KB_GpioPin_Write(KB_ROW_START_PIN + k, 0);
                }
                enable_kb();

		return;
	}
	else
	{
		if(found==1)
		{
	//	printf("keystatus=%d\r\n", keystatus);
			if(keystatus == KEY_UNSURE)
			{
				keystatus = KEY_DOWN;

                             inputs = JudgeZeroBitNo(col, KB_COL_SIZE);
                        //     printf("INPUT:%02x\r\n",inputs);
                             switch(inputs)
                             {
#if (KB_COL_SIZE >= 1) 
                                case 0x01:
                                    i = row * KB_COL_SIZE + 0;
                                    break;
#endif
#if (KB_COL_SIZE >= 2)
                                case 0x02:
                                    i = row * KB_COL_SIZE + 1;
                                    break;
#endif
#if (KB_COL_SIZE >= 3) 
                                case 0x04:
                                    i = row * KB_COL_SIZE + 2;
                                    break;
#endif
#if (KB_COL_SIZE >= 4)
                                case 0x08:
                                    i = row * KB_COL_SIZE + 3;
                                    break;
#endif
#if (KB_COL_SIZE >= 5)
                                case 0x10:
                                    i = row * KB_COL_SIZE + 4;
                                    break;
#endif
#if (KB_COL_SIZE >= 6)
                                case 0x20:
                                    i = row * KB_COL_SIZE + 5;
                                    break;
#endif
                             }

                  //           printf("i = %d\r\n", i);
			//	if (!g_iKbStopSoundFlag&&Key_Tab[i]!=0x00)
			       if (Key_Tab[i]!=0x00)
				{
					//lite_printf("g_iKbStopSoundFlag\r\n");
                                    if(!g_iKbStopSoundFlag)
                                    {              
#if  (BEEP_ENABLE == 1)
                                        Lib_Beep();
#endif
                                    }
				
				
					if((kb_buf_over==0)&&(kb_Buffer_Busy==0))
					{
						kb_buf[kb_in_ptr]=Key_Tab[i];
						printf("---%d %02x\r\n",i,Key_Tab[i]);
						kb_in_ptr++;
						if(kb_in_ptr>=KB_BUF_MAX)
							kb_in_ptr=0;
						if(kb_in_ptr==kb_out_ptr)
							kb_buf_over=1;
						//return;
					} 
				}


				s_SetKbTimerEvent(key_timer_interrupt,10);
				
			}
			else
			{
				s_SetKbTimerEvent(key_timer_interrupt,10);
			}
		}
		else 
		{
			s_SetKbTimerEvent(key_timer_interrupt,10);
		}
	}


}

#endif

int Lib_KbCheck(void)
{
    if(kb_buf[kb_out_ptr]!=NOKEY)
            return 0x00;
    return KB_NoKey_Err;
}


BYTE Lib_KbGetCh(void)
{
    BYTE kbcode;

    for(;;)
    {
        kb_buf_over = 0;
        if (kb_buf[kb_out_ptr] != NOKEY)
        {
            kbcode = kb_buf[kb_out_ptr];
            kb_buf[kb_out_ptr] = NOKEY;
            kb_out_ptr++;
            if (kb_out_ptr >= KB_BUF_MAX)
                    kb_out_ptr = 0;
            return kbcode;
        }
        kb_out_ptr++;
        if (kb_out_ptr >= KB_BUF_MAX)
                kb_out_ptr = 0;
    }
}
int DLL_KbGetCh(void)
{
        
	if(!Lib_KbCheck())
		return Lib_KbGetCh();
	else return 0xff;
}

void Lib_KbFlush(void)
{
    BYTE i;
    kb_Buffer_Busy=1;
    for(i=0;i<KB_BUF_MAX;i++)
            kb_buf[i]=0xff;
    kb_in_ptr=0;
    kb_out_ptr=0;
    kb_buf_over=0;
    kb_Buffer_Busy=0;
}

const BYTE g_abyVisualAsciiTable[] =
{"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.*, #:;+-=?$&%!~@^()|/_[]{}<>`\'\"\\"};

const BYTE g_abyKeyTableUpper[9][6]={"1.,","2ABC","3DEF","4GHI","5JKL","6MNO","7PQRS","8TUV","9WXYZ"};
const BYTE g_abyKeyTableLower[9][6]={"1.,","2abc","3def","4ghi","5jkl","6mno","7pqrs","8tuv","9wxyz"};
const BYTE g_abyKeyIndexLen[9]={3,4,4,4,4,4,5,4,5};
const BYTE g_abyKeySymbol[33]="0\\* #:;+-=?$&%!~@^()|/_[]{}<>`\'\"";
const BYTE KeyTable[6][3]={"1A","2B","3C","4D","5E","6F"};

void GetEyeableString(BYTE *pbyInString, BYTE *pbyOutString)
{
    int iLen, i, j, iTemp, k;

    iTemp = strlen((char*)g_abyVisualAsciiTable);
    iLen = strlen((char*)pbyInString);
    k = 0;
    for (i=0; i<iLen; i++)
    {
        for (j=0; j<iTemp; j++)
        {
            if (pbyInString[i] == g_abyVisualAsciiTable[j])
            {
                pbyOutString[k++] = pbyInString[i];
                break;
            }
        }
    }
    pbyOutString[k] = 0;
}

void StringToNumber(BYTE *pbyInString, BYTE *pbyOutNumber)
{
    int i = 0, j, k, l = 0;

    while (0 != pbyInString[i])
    {
        for (j=0; j<9; j++)
        {
            for (k=0; k<g_abyKeyIndexLen[j]; k++)
            {
                if (g_abyKeyTableUpper[j][k] == pbyInString[i])
                {
                    pbyOutNumber[l++] = g_abyKeyTableUpper[j][0];
                    goto MyStop;
                }
                else if (g_abyKeyTableLower[j][k] == pbyInString[i])
                {
                    pbyOutNumber[l++] = g_abyKeyTableLower[j][0];
                    goto MyStop;
                }
            }
        }
        for (j=0; j<32; j++)
        {
            if (g_abyKeySymbol[j] == pbyInString[i])
            {
                pbyOutNumber[l++] = g_abyKeySymbol[0];
                goto MyStop;
            }
        }
MyStop:
        i++;
    }
    pbyOutNumber[l] = 0;
}

void s_DisplayString(BYTE x, BYTE y, BYTE mode, BYTE *pbyStr, BYTE byClearLastFlag)
{
    BYTE byStartX, byWidth, byLen, byDisplayOff, byDisplayCut;
    int iTemp;
	  BYTE sBuf[100];

    byDisplayOff = 0;
    byLen = strlen((char*)pbyStr);
    if (0 != (mode&IS_FONT_WIDTH_8))  // ◊÷∑˚¥Û–°
    {
        byWidth = 8;
        if (byLen > BIG_STRING_NUM)
        {
            byDisplayOff = BIG_STRING_NUM - 1;
        }
        (void)Lcd_SetFont(16, 16, 0);
    }
    else
    {
        byWidth = 6;
        if (byLen > SMALL_STRING_NUM)
        {
            byDisplayOff = SMALL_STRING_NUM - 1;
        }
        (void)Lcd_SetFont(8, 16, 0);
    }

    byDisplayCut = 0;
    if (0 != (mode&IS_FLUSH_LEFT))
    {  // ◊Û∂‘∆Î
        byStartX = x;
        if (0 != (mode&IS_FONT_WIDTH_8))
        {
            byDisplayCut = (byStartX+7)/8;
            if ((byLen+byDisplayCut) > BIG_STRING_NUM)
            {
                byDisplayOff = BIG_STRING_NUM - 1 + byDisplayCut;
            }
        }
        else
        {
            byDisplayCut = (byStartX+5)/6;
            if ((byLen+byDisplayCut) > SMALL_STRING_NUM)
            {
                byDisplayOff = SMALL_STRING_NUM - 1 + byDisplayCut;
            }
        }
    }
    else
    { // ”“∂‘∆Î
        byStartX = 122-(byLen+1-byDisplayOff)*byWidth;
    }

    if (0 != byClearLastFlag)
    {
        iTemp = byStartX;
        iTemp -= byWidth;
        if ((0==(mode&IS_FLUSH_LEFT)) && (iTemp>=0))
        {
            (void)Lcd_SetAttr(0);
            Lcd_Gotoxy(byStartX-byWidth, y);
            Lcd_Printf(" ");
        }
    }
    if (0 == (mode&DISPLAY_NOT_REVER))
    {
        (void)Lcd_SetAttr(1);
    }
    else
    {
        (void)Lcd_SetAttr(0);
    }
    Lcd_Gotoxy(byStartX, y);
    (void)Lcd_Printf("%s", &pbyStr[byDisplayOff]);
    (void)Lcd_SetAttr(0);
    (void)Lcd_Printf("_");
    if (0 != byClearLastFlag)
    {
        if (0 != (mode&IS_FLUSH_LEFT))
        {
            if ((g_iStartX+byWidth) <= 122)
            {
                (void)Lcd_Printf(" ");
            }
        }
    }
    g_dwPreDisplayLen = byLen+1;
    //g_dwPreDisplayLen = strlen((char*)(&pbyStr[byDisplayOff]))+1;
}

int s_KbGetString(BYTE *strOut, BYTE byMinLen, BYTE byMaxLen, BYTE byMode,
                 DWORD dwTimeOut10ms)
{
    BYTE byRet, byLen, byStartY, byStartX, byBackSpaceFlag = 0,
        strTemp[130]; // ±£¥Ê◊÷∑˚¥Æ÷–√ø∏ˆ◊÷∑˚À˘‘⁄∞¥º¸µƒ ˝◊÷
    int iFlag, iAlphaLowerFlag, iIndex=0;
	int AsciiIndex = -1,AsciiSel=0;
	BYTE tmpCh;

    byStartY = g_iStartY;
    byStartX = g_iStartX;

    strOut[byMaxLen] = 0;
    iFlag = 0;
    iAlphaLowerFlag = 0;

    // »•µÙ≤ªø…º˚◊÷∑˚
    GetEyeableString(strOut, strTemp);
    strcpy((char*)strOut, (char*)strTemp);
    byLen = strlen((char*)strOut);

    g_dwPreDisplayLen = byLen;

    StringToNumber(strOut, strTemp);

    s_SetTimer(KB_INPUT_TIMOUT_EXTEND_TIMER, dwTimeOut10ms);
    while (1)
    {
        if(0 == s_CheckTimer(KB_INPUT_TIMOUT_EXTEND_TIMER))
        {
            return KB_InputTimeOut_Err;
        }
        if (0 == iFlag)
        {
            s_DisplayString(byStartX, byStartY, byMode, strOut, byBackSpaceFlag);
            byBackSpaceFlag = 0;
            iFlag = 1;
        }
        if (0 != Lib_KbCheck())
        {
            continue;
        }

        s_SetTimer(KB_INPUT_TIMOUT_EXTEND_TIMER, dwTimeOut10ms);  // ∂® ±∆˜÷ÿ–¬º∆ ±
        byRet = Lib_KbGetCh();
        switch(byRet)
        {
        case KEYENTER:
            if ((0==byLen) && (0!=(byMode&CAN_ENTER_EXIT)))
            {
                strOut[0] = 0;
                return KB_UserEnter_Exit;
            }
            if((byLen>=byMinLen) && (byLen<=byMaxLen))
            {
                strOut[byLen] = 0;
                return 0;
            }
 #if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
            break;
        case KEYCANCEL:
            strOut[0] = KEYCANCEL;
            strOut[1] = 0;
            return KB_UserCancel_Err;
        case KEYCLEAR:      // «Â≥˝
            if (0 == byLen)
            {
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
            }
            else
            {
                byLen = 0;
                strOut[0] = 0;
                strTemp[byLen] = 0;
                iIndex = 0;
                ClearString(byStartX, byStartY, byMode);
           }
            break;
        case KEYBACKSPACE:  // ÕÀ∏Ò
            if (0 != byLen)
            {
                byLen--;
                byBackSpaceFlag = 1;
                strOut[byLen] = 0;
                strTemp[byLen] = 0;
                iIndex = 0;
		  ClearString(byStartX, byStartY, byMode);
           }
            else
            {
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
            }			
            break;
       /* case KEYF5:
            if (0 == iAlphaLowerFlag)
            {
                if ('0' != strTemp[byLen-1])
                {
                    strOut[byLen-1] = g_abyKeyTableLower[strTemp[byLen-1]-'1'][iIndex];
                }
                iAlphaLowerFlag = 1;
            }
            else
            {
                if ('0' != strTemp[byLen-1])
                {
                    strOut[byLen-1] = g_abyKeyTableUpper[strTemp[byLen-1]-'1'][iIndex];
                }
                iAlphaLowerFlag = 0;
            }
            break;
        case KEYF3:
		case KEY00:
            if (0 == byLen)
            {
                Lib_Beep();
                Lib_Beep();
            }
            else
            {
                if ('0' == strTemp[byLen-1])
                {
                    iIndex++;
                    iIndex %= 32;
                    strOut[byLen-1] = g_abyKeySymbol[iIndex];
                }
                else if ((strTemp[byLen-1]>='1') || (strTemp[byLen-1]<='9'))
                {
                    iIndex++;
                    iIndex %= g_abyKeyIndexLen[strTemp[byLen-1]-'1'];
                    if (0 == iAlphaLowerFlag)
                    {
                        strOut[byLen-1] = g_abyKeyTableUpper[strTemp[byLen-1]-'1'][iIndex];
                    }
                    else
                    {
                        strOut[byLen-1] = g_abyKeyTableLower[strTemp[byLen-1]-'1'][iIndex];
                    }
                }
                else
                {
                    Lib_Beep();
                    Lib_Beep();
                }
            }
            break;*/
        default:
            if ((byRet>='0') && (byRet<='9') && (byLen<=byMaxLen))
            {
	            	if(((byRet>='1') && (byRet<='6')))
	        {
				 if(s_CheckTimer(KB_INPUT_TIMOUT2_EXTEND_TIMER) && AsciiIndex==byRet-'1')
				{	
					AsciiSel++;
					if(!KeyTable[AsciiIndex][AsciiSel]) AsciiSel=0;
					tmpCh=KeyTable[AsciiIndex][AsciiSel];
					 strTemp[byLen-1] = tmpCh;  //  ˝◊÷
			                strOut[byLen-1] = tmpCh;   // ◊÷∑˚
			                /*byLen++;
			                strOut[byLen] = 0;
			                strTemp[byLen] = 0;
			                iIndex = 0;*/
				}
				else
				{
					if(byLen==byMaxLen) 
                                    {
#if (BEEP_ENABLE)
                                        Lib_Beep();
                                        Lib_Beep();
#endif
                                    continue;
                                    }
					AsciiSel=0;
					AsciiIndex=byRet-'1';
					tmpCh=KeyTable[AsciiIndex][AsciiSel];
					 strTemp[byLen] = tmpCh;  //  ˝◊÷
			                strOut[byLen] = tmpCh;   // ◊÷∑˚
			                byLen++;
			                strOut[byLen] = 0;
			                strTemp[byLen] = 0;
			                iIndex = 0;
				}    
				s_SetTimer(KB_INPUT_TIMOUT2_EXTEND_TIMER, 5);
			}
			else
			{	
				  if(byLen==byMaxLen) 
                               {
#if (BEEP_ENABLE)
                                      Lib_Beep();
                                      Lib_Beep();
#endif
                                   continue;
                               }
		                strTemp[byLen] = byRet;  //  ˝◊÷
		                strOut[byLen] = byRet;   // ◊÷∑˚
		                byLen++;
		                strOut[byLen] = 0;
		                strTemp[byLen] = 0;
		                iIndex = 0;
			}
            }
            else
            {
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
            }
            break;
        }
        iFlag = 0;
    }
}

uint8_t g_commandserver;

int s_KbGetStrPwd(BYTE *strOutPwd, BYTE byMinLen, BYTE byMaxLen, BYTE byMode,
        DWORD dwTimeOut10ms)
{
      BYTE byStartY, byStartX, byBackSpaceFlag=0;
      BYTE byRet, byLen;
      BYTE iFlag,iCount;
      BYTE iret;
      BYTE strTemp[50];
      memset(strTemp,' ',sizeof(strTemp));
      
      byStartY = g_iStartY;
      byStartX = g_iStartX;
      
      strOutPwd[0] = 0;
      iFlag = 0;
      byLen = 0;
      iCount = 0;
      s_SetTimer(KB_INPUT_TIMOUT_EXTEND_TIMER, dwTimeOut10ms);
      while (1)
      {
		  if(g_commandserver == 1)
		  {
			  if(0 == s_CheckTimer(0))
			  {
				 memset(strOutPwd,0,byMaxLen);
				 PortSend(0,0x3b);
				 return KB_InputTimeOut_Err;
			  }
		  }

         if(0 == s_CheckTimer(KB_INPUT_TIMOUT_EXTEND_TIMER))
         {               
              memset(strOutPwd,0,byMaxLen);
              return KB_InputTimeOut_Err;
         }
          if (0 == iFlag)
          {                  
              s_DisplayPwd(byStartX, byStartY, byMode, byLen,strTemp, byBackSpaceFlag);
              //s_DisplayPwd(byStartX, byStartY, byMode, byLen, byBackSpaceFlag);
              iFlag = 1;
          }
          if (0 != Lib_KbCheck())
          {
              iCount++;
              if(iCount>100)
              {
                  iFlag = 0;
                  iCount = 0;
              }
              delay_ms(5);
              continue;
          }
          
       
          byRet = Lib_KbGetCh();    
          switch(byRet)
          {
          case KEYENTER:
                if ((0==byLen) && (0!=(byMode&CAN_ENTER_EXIT)))
                {
                    strOutPwd[0] = 0;
                    return KB_UserEnter_Exit;
                }
                if((byLen>=byMinLen) && (byLen<=byMaxLen))
                {
                    strOutPwd[byLen] = 0;
                    return 0;
                }
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
                break;
		  case KEYBACKSPACE:
              if (0 == byLen)
              {
                  strOutPwd[0] = KEYCANCEL;
	              strOutPwd[1] = 0;
	              return KB_UserCancel_Err;
                  //Lib_Beep();
                  //Lib_Beep();
              }
              else
              {
                  byLen--;
                  strOutPwd[byLen] = 0;
                  strTemp[byLen] = 0;
                  ClearString(byStartX, byStartY, byMode);
              }
		  	  break;
          case KEYCANCEL:
              strOutPwd[0] = KEYCANCEL;
              strOutPwd[1] = 0;
              return KB_UserCancel_Err;
          case KEYCLEAR:      
              if (0 == byLen)
              {
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
              }
              else
              {
                  byLen = 0;
                  strOutPwd[0] = 0;
                  strTemp[byLen] = 0;
                  ClearString(byStartX, byStartY, byMode);
              }
              break;
          default:
              if ((byRet>='0') && (byRet<='9') && (byLen<byMaxLen))
              {
                  strTemp[byLen] = '*';
                  strOutPwd[byLen++] = byRet;
                  strOutPwd[byLen] = 0;
                  memset(strTemp,'*',byLen);
                  strTemp[byLen] = 0;
              }
              else
              {
#if (BEEP_ENABLE)
                Lib_Beep();
                Lib_Beep();
#endif
              }
              break;
          }
          iFlag = 0;
      }
}


void s_DisplayPwd(BYTE x, BYTE y, BYTE byMode, BYTE byLen,BYTE *buf, BYTE byClearLastFlag)
{
    BYTE i, byStartX, byWidth, byDisplayCut;
    int iTemp;
    static char turn=0;
    if (0 != (byMode&IS_FONT_WIDTH_8))  //
    {
        byWidth = 8;
        if (byLen >= BIG_STRING_NUM)
        {
            byLen = BIG_STRING_NUM-1;
        }
        (void)Lcd_SetFont(16, 16, 0);
    }
    else
    {
        byWidth = 6;
        if (byLen >= SMALL_STRING_NUM)
        {
            byLen = SMALL_STRING_NUM-1;
        }
        (void)Lcd_SetFont(8, 16, 0);
      //  Lib_LcdClrLine(byDisplayLine, byDisplayLine+7);
    }

    if (0 != (byMode&IS_FLUSH_LEFT))
    { 
        byStartX = x;
        if (0 != (byMode&IS_FONT_WIDTH_8))
        {
            byDisplayCut = (byStartX+7)/8;
            if ((byLen+byDisplayCut) >= BIG_STRING_NUM)
            {
                byLen = BIG_STRING_NUM-1-byDisplayCut;
            }
        }
        else
        {
            byDisplayCut = (byStartX+5)/6;
            if ((byLen+byDisplayCut) >= SMALL_STRING_NUM)
            {
                byLen = SMALL_STRING_NUM-1-byDisplayCut;
            }
        }
    }
    else
    { // 
        byStartX = 122-(byLen+1)*byWidth;
    }

    if (0 != byClearLastFlag)
    {
        iTemp = byStartX;
        iTemp -= byWidth;
        if ((0==(byMode&IS_FLUSH_LEFT)) && (iTemp>=0))
        {
            (void)Lcd_SetAttr(0);
            Lcd_Gotoxy(iTemp, y);
            (void)Lcd_Printf(" ");
        }
    }
    Lcd_Gotoxy(byStartX, y);

    if (0 == (byMode&DISPLAY_NOT_REVER))
    {
        (void)Lcd_SetAttr(1);
    }
    else
    {
        (void)Lcd_SetAttr(0);
    }

    if(byLen > 0) (void)Lcd_Printf(buf);//modify by tangdy20110326
    (void)Lcd_SetAttr(0);

    if(turn)
    {
        Lcd_Printf("_");
        turn = 0;
    }
    else
    {
        Lcd_Printf(" ");
        turn = 1;
    }
    if (0 != byClearLastFlag)
    {
        if (0 != (byMode&IS_FLUSH_LEFT))
        {
            if ((g_iStartX/2+byWidth) <= 122)
            {
                    (void)Lcd_Printf(" ");
            }
        }
    }
    g_dwPreDisplayLen = byLen+1;
}

void ClearString(BYTE x, BYTE y,  BYTE byMode)
{
    DWORD i;
    BYTE byWidth;
    if (0 != (byMode&IS_FONT_WIDTH_8))
    {
        Lcd_SetFont(16, 16, 0);
        byWidth = 8;
    }
    else
    {
        Lcd_SetFont(8, 16, 0);
        byWidth = 6;
    }

    if (0 != (byMode&IS_FLUSH_LEFT))
    { 
        Lcd_Gotoxy(x, y);
    }
    else
    { 
       Lcd_Gotoxy(122-g_dwPreDisplayLen*byWidth, y);
    }

    for (i=0; i<g_dwPreDisplayLen; i++)
    {
        Lcd_Printf(" ");
    }
}

int Lib_KbGetStr(BYTE *str, BYTE minlen, BYTE maxlen, BYTE mode,
        DWORD timeoutsec)
{
    DWORD dwTimeOut10ms;
    BYTE iRet = 0;
    g_iKbStopSoundFlag = 0;
    
    if ((minlen>maxlen) || (0==maxlen) || (NULL==str)
            || (0==(mode&0x38)))
    {
        return KB_InputPara_Err;
    }

    if (0 == timeoutsec)
    {
        dwTimeOut10ms = 60 * 10;  // 60s:60*200
    }
    else
    {
        dwTimeOut10ms = timeoutsec*10;
    }

    if (0 != (mode&CAN_INPUT_PASSWORD))
    {
    	//enable_kb();
        iRet = s_KbGetStrPwd(str, minlen, maxlen, (mode&0xc5), dwTimeOut10ms);//
        //disable_kb();
    }
    else if (0 != (mode&CAN_INPUT_CHAR))
    {
        iRet = s_KbGetString(str, minlen, maxlen, mode, dwTimeOut10ms);
    }

    g_iKbStopSoundFlag = 1;//
  
    return iRet;//iRet
}


int  KbTest()
{
    BYTE key_value;
    unsigned char S_Buf[20];
    unsigned int i=0;
    unsigned int j=0;

    s_KbInit();

    enable_kb();
    g_iKbStopSoundFlag = 0;
    Lib_KbFlush();
	
printf("kb test\r\n");
#if (BEEP_ENABLE)
                Lib_Beep();
#endif
    while (1) 
    {
        if(!PortCheck(0)) 
        {
            PortReset(0);
            g_iKbStopSoundFlag = 1;
            disable_kb();
            printf("quit key test\r\n");
            return 0;
        }
        if (!Lib_KbCheck()) 
        {
            key_value = Lib_KbGetCh();
            printf("key_value is %02x\r\n",key_value);
            // PortSend(PCI_COM, key_value);
        }
    }
}


/*void LcdTestKb()
{
    BYTE key_value;
    unsigned char S_Buf[20];
    unsigned int i=0;
    unsigned int j=0;

    Lcd_Printf("  Enter Key\n");
    Lib_KbFlush();
	
    while (1) {
        if (!Lib_KbCheck()) {
            key_value = Lib_KbGetCh();
			Lcd_ClrLine(8,63);
            if (key_value == KEYCANCEL) {
                Lcd_Printf("  Cancel\n");
				break;
            } else {
                sprintf(S_Buf, "  KEY %02x\r\n",(BYTE)key_value);  
                Lcd_Printf(S_Buf);
            }
        }
    }
}
*/

#endif

#endif


