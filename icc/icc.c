#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (ICC_ENABLE == 1)

#include <stdlib.h>
#include <stdio.h>
#include "mhscpu.h"
#include "mhscpu_sci.h"
#include "iso7816_3.h"
#include "emv_errno.h"
#include "emv_hard.h"
#include "hardware.h"
#include "icc.h"
#include "user.h"

//#define SCI_DBG

//#define printf  


#ifdef SCI_DBG
#define DBG_PRINT(format, args...)\
        printf(format, ##args)
#else
#define DBG_PRINT(fmt, args...)
#endif


void s_IccInit(void)
{
    uint8_t SCI_Bitmap;
    NVIC_InitTypeDef NVIC_InitStructure;

    
    
#ifdef SCI0_ENABLE
    
    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_SCI0, ENABLE);
    SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_SCI0, ENABLE);
#if (SCI0_VCC_SELECT_ENABLE == 1)  
    EN_5V_3V_ConfigOutput();
    EN_1_8V_ConfigOutput();

    EN_5V_3V_PIN_LOW;
    EN_1_8V_PIN_LOW;
#endif

#ifndef SCI0_CARD_DETECT_LOW
   //card detect
    SYSCTRL->PHER_CTRL &= ~SCI0_DET_BIT;
#else
    SYSCTRL->PHER_CTRL |= SCI0_DET_BIT;
#endif

#ifdef SCI0_ACTIVE_LEVEL_LOW
    //Choose active level(Low level active).
    SYSCTRL->PHER_CTRL |= SCI0_DETECT_HIGH_LOW;
#else
    SYSCTRL->PHER_CTRL &= ~SCI0_DETECT_HIGH_LOW;
#endif

     //GPIO_PinRemapConfig(GPIOA, GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10, GPIO_Remap_0);
    GPIO_PinRemapConfig(SCI0_VCCEN_GPIO, SCI0_VCCEN_GPIO_PIN, SCI0_VCCEN_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI0_DET_GPIO, SCI0_DET_GPIO_PIN, SCI0_DET_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI0_RSTN_GPIO, SCI0_RSTN_GPIO_PIN, SCI0_RSTN_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI0_CLK_GPIO, SCI0_CLK_GPIO_PIN, SCI0_CLK_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI0_IO_GPIO, SCI0_IO_GPIO_PIN, SCI0_IO_GPIO_RAMAP);
#endif

#ifdef SCI1_ENABLE
    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_SCI1, ENABLE);
    SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_SCI1, ENABLE);
    //card detect
//    SYSCTRL->PHER_CTRL &= ~BIT(17);
    //Choose active level(Low level active).
//    SYSCTRL->PHER_CTRL |= BIT(21);
#ifndef SCI1_CARD_DETECT_LOW
    //card detect
    SYSCTRL->PHER_CTRL &= ~SCI1_DET_BIT;
#else
    SYSCTRL->PHER_CTRL |= SCI1_DET_BIT;
#endif

#ifdef SCI1_ACTIVE_LEVEL_LOW
    //Choose active level(Low level active).
    SYSCTRL->PHER_CTRL |= SCI1_DETECT_HIGH_LOW;
#else
    SYSCTRL->PHER_CTRL &= ~SCI1_DETECT_HIGH_LOW;
#endif
//    GPIO_PinRemapConfig(GPIOA, GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15, GPIO_Remap_0);
#endif 

#ifdef SCI2_ENABLE
    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_SCI2, ENABLE);
    SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_SCI2, ENABLE);

    //card detect
//    SYSCTRL->PHER_CTRL &= ~BIT(18);
    //Choose active level(Low level active).
//    SYSCTRL->PHER_CTRL |= BIT(22);

    //card detect
#ifndef SCI2_CARD_DETECT_LOW
    //card detect
    SYSCTRL->PHER_CTRL &= ~SCI2_DET_BIT;
#else
    SYSCTRL->PHER_CTRL |= SCI2_DET_BIT;
#endif

#ifdef SCI2_ACTIVE_LEVEL_LOW
    //Choose active level(Low level active).
    SYSCTRL->PHER_CTRL |= SCI2_DETECT_HIGH_LOW;
#else
    SYSCTRL->PHER_CTRL &= ~SCI2_DETECT_HIGH_LOW;
#endif
//    GPIO_PinRemapConfig(GPIOE, GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12, GPIO_Remap_0);
    GPIO_PinRemapConfig(SCI2_VCCEN_GPIO, SCI2_VCCEN_GPIO_PIN, SCI2_VCCEN_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI2_DET_GPIO, SCI2_DET_GPIO_PIN, SCI2_DET_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI2_RSTN_GPIO, SCI2_RSTN_GPIO_PIN, SCI2_RSTN_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI2_CLK_GPIO, SCI2_CLK_GPIO_PIN, SCI2_CLK_GPIO_RAMAP);
    GPIO_PinRemapConfig(SCI2_IO_GPIO, SCI2_IO_GPIO_PIN, SCI2_IO_GPIO_RAMAP);

#endif

    SCI_Bitmap = 0;
#ifdef SCI0_ENABLE
    SCI_Bitmap |= 0x01;
#endif
#ifdef SCI1_ENABLE
        SCI_Bitmap |= 0x02;
#endif
#ifdef SCI2_ENABLE
        SCI_Bitmap |= 0x04;
#endif


    SCI_ConfigEMV(SCI_Bitmap, 4800000);

#ifdef SCI0_ENABLE    
    NVIC_InitStructure.NVIC_IRQChannel = SCI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif    

#ifdef SCI1_ENABLE
    NVIC_InitStructure.NVIC_IRQChannel = SCI1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif

#ifdef SCI2_ENABLE
    NVIC_InitStructure.NVIC_IRQChannel = SCI2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
#endif
    iso7816_device_init();
}

int Dll_IccCheck(uchar slot)
{
    int ret;
	
    if(slot == 0)
    {
#if (SCI0_VCC_SELECT_ENABLE == 1)  
        if((Get_VCC1_8_Level() == 0) && (Get_VCC5V_3V_Level() == 0))
        {
            Icc_Vcc_Select(2);
            delay_ms(100);
        }
#endif
    }
       
    ret = iso7816_detect(slot);

    return (ret == 0) ? SUCCESS : ICC_CARD_OUT;
}

int Dll_IccOpen(uchar slot,uchar VCC_Mode,uchar *ATR)
{
    int	status;
    unsigned int option;

    if((VCC_Mode!=CRD_VCC_5V)&&(VCC_Mode!=CRD_VCC_3V)&&(VCC_Mode!=CRD_VCC_1_8V))
    	{return ICC_VCCMODEERR;}
    
#if (SCI0_VCC_SELECT_ENABLE == 1)  
    if(slot == 0)
    {
        Icc_Vcc_Select(VCC_Mode);
        delay_ms(200);
 //   iso7816_device_init();
    }
#endif

    if(iso7816_detect(slot))
        return ICC_CARD_OUT;

    if(VCC_Mode == CRD_VCC_5V)
    {
       option = VCC_5000mV;
    }
    else if(VCC_Mode == CRD_VCC_3V)
    {
        option = VCC_3000mV;
    }
    else
    {
        option = VCC_1800mV;
    }
        
    status = iso7816_init(slot, option | SPD_1X, ATR);
    if(status)
    {
        iso7816_close(slot);
        return ICC_ATR_TIMEOUT; 
    }
    return SUCCESS;
}

int Dll_IccClose(unsigned char slot)
{
#if (SCI0_VCC_SELECT_ENABLE == 1)  
        if(slot==0)
        {
            Icc_Vcc_Select(0);
        }
#endif		
	if(iso7816_detect(slot))
	{
		return ICC_CARD_OUT;
	}

	iso7816_close(slot);
	
	return 0;
}


int Dll_IccCommand(unsigned char slot,APDU_SEND * ApduSend,APDU_RESP * ApduResp)
{
    ST_APDU_REQ apdu_req;
    ST_APDU_RSP apdu_rsp;

    int ret;
    if(iso7816_detect(slot))
    {
    	return ICC_CARD_OUT;
    }

    memcpy(&apdu_req.cmd[0], (unsigned char *)&ApduSend->Command[0], 4);
    apdu_req.lc = ApduSend->Lc;
    apdu_req.le = ApduSend->Le;
    memcpy(&apdu_req.data_in[0], (unsigned char *)&ApduSend->DataIn[0], ApduSend->Lc);
    ret = iso7816_exchange(slot, AUTO_GET_RSP, &apdu_req, &apdu_rsp);
	
    if(ret)
    {
         return 1; 
    }
//printf("apdu_rsp.len_out=%d,swa:%02x,swb:%02x\r\n",apdu_rsp.len_out,apdu_rsp.swa,apdu_rsp.swb);
    ApduResp->LenOut = apdu_rsp.len_out;
    ApduResp->SWA = apdu_rsp.swa;
    ApduResp->SWB = apdu_rsp.swb;
    memcpy((unsigned char *)&ApduResp->DataOut[0], &apdu_rsp.data_out[0], apdu_rsp.len_out);
    return 0;
}


int Dll_ReadCardNum(unsigned char *CardNum)
{
    int iret,i;
    unsigned char atr[40];
    APDU_SEND	ApduSend;
	APDU_RESP	ApduResp;
    uchar testslot=USER_CARD;
    unsigned char senddata[]={0xD1,0x27,0x82,0x02,0x83,0x81,0x06,0x08,0x91,0x68,0x31,0x08,0x70,0x37,0x05,0xF0,0x8B,0x17,0x04,0x0D,0x91,0x68,0x88,0x54,0x67,0x59,0x88,0xF8,0x7F,0x16,0x80,0x30,0x61,0x22,0x04,0x41,0x23,0x03,0xfe,0xfe,0xfe};
    iret=Dll_IccOpen(testslot,1,atr);
	if(iret!=0)
	{
		Dll_IccClose(0);
		return iret;
	}
    else{
    	ApduSend.Command[0]=0xa0;
    	ApduSend.Command[1]=0xc2;
    	ApduSend.Command[2]=0x00;
    	ApduSend.Command[3]=0x00;
    	ApduSend.Lc=0x29;
    	ApduSend.Le=0x00;
        memcpy(ApduSend.DataIn,senddata,ApduSend.Lc);
    	iret=Dll_IccCommand(testslot,&ApduSend,&ApduResp);
        if(iret==0){
        	ApduSend.Command[0]=0xa0;
        	ApduSend.Command[1]=0x12;
        	ApduSend.Command[2]=0x00;
        	ApduSend.Command[3]=0x00;
        	ApduSend.Lc=0x00;
        	ApduSend.Le=0x12;
        	iret=Dll_IccCommand(testslot,&ApduSend,&ApduResp);
            if (iret==0)
        	{
        	    memcpy(CardNum,&ApduResp.DataOut[ApduResp.LenOut-4],4);
                /*printf("data:");
                for(i=0;i<ApduResp.LenOut;i++)
                    printf("%02x",ApduResp.DataOut[i]);
                printf("\r\n");
        		printf("swa = %02x swb = %02x\r\n", ApduResp.SWA, ApduResp.SWB);*/
        	} 
    		Dll_IccClose(0);
    		return iret; 
        } 
        else{
            Dll_IccClose(0);
    		return iret; 
        }
    }
}


void loop_back(uint8_t u8Slot)
{
    uint8_t i, lrc = 0;
    int32_t s32Stat = 0;
    uint8_t  atr[65];
    ST_APDU_RSP     rsp;
    ST_APDU_REQ     apdu_req;
    
    while (1)
    {
        //Init emv_devs param.
        iso7816_device_init();
        
        //ÂËÃ«´ÌÊ¹ÄÜ
  //      SYSCTRL->SCI_GLF &= ~BIT(31);
        
        DBG_PRINT("Waiting for insert IC card\n");
        while (0 != iso7816_detect(u8Slot));
        delay_ms(1000);
        if (0 == (s32Stat = iso7816_init(u8Slot, VCC_3000mV | SPD_1X, atr)))
        {
            DBG_PRINT("atr:\r\n");
            for(i = 0; i < atr[0]; i++)
            {
                DBG_PRINT("%02x ",atr[1+i]);
            }
            DBG_PRINT("\r\n");
                        
            DBG_PRINT("iso7816_init finished!\n");
            rsp.len_out = 0;
            while (0 == iso7816_detect(u8Slot))
            {
                if (rsp.len_out < 6)
                {
                    DBG_PRINT("Prepare to send select PSE!\n");
                    memcpy(apdu_req.cmd, "\x00\xa4\x04\x00", 4);
                    apdu_req.lc = 14;
                    memcpy( apdu_req.data_in, "1PAY.SYS.DDF01", apdu_req.lc);
                    apdu_req.le = 256;
                }
                else
                {
                    //INS equal 70 then deactivate card.
                    if (0x70 == rsp.data_out[1])
                    {
                        DBG_PRINT("This test Case finished!\n");
                        break;
                    }
                    DBG_PRINT("Prepare to send loopback data!\n");
                    //Copy next C-APDU from this R-APDU.
                    memcpy(apdu_req.cmd, rsp.data_out, sizeof(apdu_req.cmd));
                    apdu_req.lc = rsp.data_out[sizeof(apdu_req.cmd)];
                    memcpy(apdu_req.data_in, rsp.data_out + 1 + sizeof(apdu_req.cmd), apdu_req.lc);
                    apdu_req.le = 256;
                }
                delay_ms(200);
                DBG_PRINT("send:");
                for(i = 0; i < 4; i++)
                {
                    DBG_PRINT("%02x ", apdu_req.cmd[i]);
                }
                DBG_PRINT("Lc=%d",apdu_req.lc);
                for(i = 0; i < apdu_req.lc; i++)
                {
                    DBG_PRINT("%02x ", apdu_req.data_in[i]);
                }
                DBG_PRINT("Le=%d\r\n",apdu_req.le);
                                
                if (0 != iso7816_exchange(u8Slot, AUTO_GET_RSP, &apdu_req, &rsp))
                {
                    rsp.len_out = 0;
                }
                                
                if(rsp.len_out)
                {
                    DBG_PRINT("recv:");
                    for(i = 0; i < rsp.len_out; i++)
                    {
                        DBG_PRINT("%02x ", rsp.data_out[i]);
                    }
                    DBG_PRINT("%02x %02x\r\n",rsp.swa,rsp.swb);
                }
            }
        }
        else
        {
            DBG_PRINT("iso7816_init failed %d!\n", s32Stat);
        }
        DBG_PRINT("Shut down ICC!\n");
        //Deinit struct power down card and.
        iso7816_close(u8Slot);
        //Waiting for card drawn.
        while (0 == iso7816_detect(u8Slot));
        DBG_PRINT("Remove ICC!\n");
    }

}


int TestIcc(int slot)
{
	unsigned char ch,buf[300],atr[40];
	APDU_SEND	ApduSend;
	APDU_RESP	ApduResp;
	int i,j,iret,k;

//slot = 0;
	ApduSend.Command[0]=0x00;
	ApduSend.Command[1]=0xa4;
	ApduSend.Command[2]=0x04;
	ApduSend.Command[3]=0x00;
	ApduSend.Lc=0x0e;
	ApduSend.Le=256;

	delay_ms(500);
	if(Dll_IccCheck(slot)) 
	{
		printf("Icc Card Not Insert\r\n");
		return 1;
	}

	iret=Dll_IccOpen(slot,1,atr);
				   
	printf("Reset()=%d  \r\n",iret);
	if(iret==0)
	{
		for(i=0;i<atr[0];i++)
		{
			printf("%02x ",atr[1+i]);
		}
		printf("\r\n",iret);
	}
	else return 2;

	memcpy(ApduSend.DataIn,"1PAY.SYS.DDF01",ApduSend.Lc);
	iret=Dll_IccCommand(slot,&ApduSend,&ApduResp);
	if (iret==0){
		printf("\r\n[Success]\r\n ");
		printf("ApduResp.lenOut=%d\r\n",ApduResp.LenOut);
		for(i=0;i<ApduResp.LenOut;i++)
		{
			 printf("%02x ",ApduResp.DataOut[i]);
		}
		printf("\r\nSW1=%02x \r\n",ApduResp.SWA);
		printf("SW2=%02x \r\n",ApduResp.SWB);
	}
	else
	{
		printf("[ERROR] %d\r\n",iret);
	}

//--------------------------------------------------
//00 a4 04 00 0f 73 78 31 2e 73 68 2e c9 e7 bb e1 b1 a3 d5 cf
        /*                          ApduSend.Command[0]=0x00;
                                  ApduSend.Command[1]=0xa4;
                                  ApduSend.Command[2]=0x04;
                                  ApduSend.Command[3]=0x00;
                                  ApduSend.Lc=0x0f;
                                  ApduSend.Le=0;
                                  //memcpy(apdusend.DataIn,"\x3f\x00",apdusend.Lc);
                                  memcpy(ApduSend.DataIn,"\x73\x78\x31\x2e\x73\x68\x2e\xc9\xe7\xbb\xe1\xb1\xa3\xd5\xcf",ApduSend.Lc);
                                  iret = Dll_IccCommand(0, &ApduSend, &ApduResp);
                                  printf("command iret:%d\r\n",iret);
                                  if(iret==0)
                                  {
                                         for(i=0;i<ApduResp.LenOut;i++)
                                             printf("%02x ",ApduResp.DataOut[i]);
                                         printf("\r\nSWA:%02x SWB:%02x\r\n",ApduResp.SWA,ApduResp.SWB);
                                         //0084000008
                                          ApduSend.Command[0]=0x00;
                                          ApduSend.Command[1]=0x84;
                                          ApduSend.Command[2]=0x00;
                                          ApduSend.Command[3]=0x00;
                                          ApduSend.Lc=0x00;
                                          ApduSend.Le=8;
                                          iret = Dll_IccCommand(0, &ApduSend, &ApduResp);
                                          printf("command iret:%d\r\n",iret);
                                          if(iret==0)
                                          {
                                                 for(i=0;i<ApduResp.LenOut;i++)
                                                     printf("%02x ",ApduResp.DataOut[i]);
                                                 printf("\r\nSWA:%02x SWB:%02x\r\n",ApduResp.SWA,ApduResp.SWB);
                                          }
                                  }*/
//-----------------------------------------------------
	Dll_IccClose(slot);

}
#endif

#endif

