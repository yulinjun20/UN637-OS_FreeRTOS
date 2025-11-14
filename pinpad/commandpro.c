#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MyCustomConfig.h"

#include "user.h"



//#include "system.h"


#include "commandpro.h"


unsigned char cmdBuf[CMD_MAX_BUFLEN];



extern BYTE g_iKbStopSoundFlag;



//unsigned char g_rand[16];

volatile unsigned char g_Recv_Status = 0;
//int g_CommunicationPort_Mode = 0;   // 1:uart; 2:usb

enum{
RECV_IDLE,
RECV_CMD,
RECV_SUBCMD,
RECV_LEN1,
RECV_LEN2,
RECV_DATA,
RECV_CRC1,
RECV_CRC2,

RECV_ID_PREAM1,
RECV_ID_PREAM2,
RECV_ID_PREAM3,
RECV_ID_PREAM4,
RECV_ID_LEN1,
RECV_ID_LEN2,
RECV_ID_DATA,
RECV_ID_LRC,
};


void StringToHex(BYTE *pbyInData, int iInLen, BYTE *pbyOut)
{
    int i;

    if (0 != (iInLen%2))
    {
        pbyInData[iInLen] = 0;
        iInLen++;
    }
    for (i=0; i<iInLen; i+=2)
    {
        if ((pbyInData[i]>='A') && (pbyInData[i]<='F'))
        {
            pbyOut[i/2] = (BYTE)((pbyInData[i]-'A'+10)*16);
        }
        else if ((pbyInData[i]>='a') && (pbyInData[i]<='f'))
        {
            pbyOut[i/2] = (BYTE)((pbyInData[i]-'a'+10)*16);
        }
        else
        {
            pbyOut[i/2] = (BYTE)((pbyInData[i]-'0')*16);
        }

        if ((pbyInData[i+1]>='A') && (pbyInData[i+1]<='F'))
        {
            pbyOut[i/2] |= (BYTE)((pbyInData[i+1]-'A'+10)&0x0f);
        }
        else if ((pbyInData[i+1]>='a') && (pbyInData[i+1]<='f'))
        {
            pbyOut[i/2] |= (BYTE)((pbyInData[i+1]-'a'+10)&0x0f);
        }
        else
        {
            pbyOut[i/2] |= (BYTE)((pbyInData[i+1]-'0')&0x0f);
        }
    }
}

void HexToString(BYTE *pbyHexIn, int iLen, BYTE *pbyStringOut)
{
    int i;
    BYTE byTemp;

    for (i=0; i<iLen; i++)
    {
        byTemp = (pbyHexIn[i]>>4);
        if (byTemp < 10)
        {
            pbyStringOut[i*2] = byTemp + '0';
        }
        else
        {
            pbyStringOut[i*2] = byTemp - 10 + 'A';
        }

        byTemp = (pbyHexIn[i]&0x0f);
        if (byTemp < 10)
        {
            pbyStringOut[i*2+1] = byTemp + '0';
        }
        else
        {
            pbyStringOut[i*2+1] = byTemp - 10 + 'A';
        }
    }
}


void SendingCommand()
{
    char ch;
    BYTE cRet,crc[3];
    int i,cmdLen;

    cmdLen = ((unsigned int)cmdBuf[2]<<8)+(unsigned int)cmdBuf[3];

    Crc16CCITT((BYTE*)cmdBuf, cmdLen+4, crc);
    memcpy(cmdBuf+cmdLen+4,crc,2);

    PortSend(PCI_COM,0x02);

    for(i=0;i<cmdLen+4+2;i++) //lm
    {
        PortSend(PCI_COM,cmdBuf[i]);
    }
    
    memset(cmdBuf,0,sizeof(cmdBuf));
}

int WaitingCommand(void)
{
    uint8_t cRet, crc[3];
    unsigned char ch;
    unsigned int nRecvCount, cmdLen;
    unsigned char cLrc=0;
    unsigned char cTypeB_ModGsp_back;
    unsigned int nDebugCount;
    unsigned int nRecv_Idle_Cnt;
    int ret;
    
    nRecv_Idle_Cnt = 0;
    nDebugCount = 0;

   
    while(1)
    {             
        if(PortCheck(PCI_COM) == 0)
        {
            cRet = PortRecv(PCI_COM, &ch, 1000);
            nRecv_Idle_Cnt = 0;
        }
        else
        {
             nRecv_Idle_Cnt++;
             if(nRecv_Idle_Cnt > 2000)
             {
                   g_Recv_Status = RECV_IDLE;
                   nRecv_Idle_Cnt = 0;
             }
             delay_ms(1);
             continue;
        }
                
        if(cRet == 0)
        {
            
     //   printf("[%02x]",ch);
            switch(g_Recv_Status)
            {
                case RECV_IDLE:
                {
            //        printf("%02x",ch);
                    if(ch == 0x02)
                    {
                        g_Recv_Status = RECV_CMD;
                        nRecvCount = 0;
                        nDebugCount = 0;
                    }
                    else
                    {       
              
                    }
                }
                break;
                case RECV_CMD:
                {
             //       printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;
                    g_Recv_Status = RECV_SUBCMD;
                }
                break;
                case RECV_SUBCMD:
                {
              //      printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;
                    g_Recv_Status = RECV_LEN1;
                }
                break;
                case RECV_LEN1:
                {
               //     printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;
                    g_Recv_Status = RECV_LEN2;
                }
                break;
                case RECV_LEN2:
                {
                 //   printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;

                    cmdLen = ((unsigned int)cmdBuf[2]) << 8;
                    cmdLen += (unsigned int)cmdBuf[3];
                    if(cmdLen>CMD_MAX_BUFLEN) 
                    {
                        g_Recv_Status = RECV_IDLE;
                        return CMD_ABORT+1;
                    }
                    if(cmdLen == 0)
                    {
                         g_Recv_Status = RECV_CRC1;
                    }
                    else
                    {
                        g_Recv_Status = RECV_DATA;
                    }
                }
                break;
                case RECV_DATA:
                {
               //     printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;
                    if(nRecvCount >= (cmdLen+4)) 
                    {
                        g_Recv_Status = RECV_CRC1;
                    }
                    else
                    {
                        g_Recv_Status = RECV_DATA;
                    }
                }
                break;
                case RECV_CRC1:
                {
           //         printf("%02x",ch);
                    cmdBuf[nRecvCount++] = ch;
                    g_Recv_Status = RECV_CRC2;
             //       printf("crc1=%02x\r\n", ch);
                }
                break;
                case RECV_CRC2:
                {
            //        printf("%02x",ch);
               //     printf("recv crc2 ok\r\n");
            //        printf("len=%d,",cmdLen);
                    cmdBuf[nRecvCount++] = ch;
          //          printf("crc2=%02x\r\n", ch);
                    g_Recv_Status = RECV_IDLE;
            //        g_RecvFrame_OK = 1;
       //             Crc16CCITT((BYTE*)cmdBuf, nRecvCount-2, crc); 
       //             if(!memcmp((cmdBuf+nRecvCount-2),crc,2))
                    {
             //       printf(" crc verify ok\r\n");
                        return CMD_OK;
                    }
          //         printf(" crc verify failed\r\n");
                }
                break;
//---------------------------------------------------------------
                default:
                    g_Recv_Status = RECV_IDLE;
                    break;
//---------------------------------------------------------------
            }
        }
    }
}

int Check_Is_FrameOK(void)
{
    int ret1, ret2;
    uint8_t cRet,crc[3];
    unsigned int i, cmdFlag, cmdLen;
    unsigned char ch;
    cmdFlag = 0;
    cmdLen = 0;
    i = 0;
    
    ret1 = PortCheck(PCI_COM);
    if(ret1)
    {
        return  ret1;
    }

    return 0;//usb hid 通讯时要注释掉这里。
    
    while(1)
    {
        if(ret1 == 0)
        {
            cRet = PortRecv(PCI_COM,&ch,100);//1000
        }
        
        if(cRet == 0)
        {
        	//lite_printf("PortRecv:%2x\n\r",ch);
            if((ch == 0x02) && (!cmdFlag))
            {
                cmdFlag = 1;
                i = 0;
                continue;
            }
            if(cmdFlag)
            {
                cmdBuf[i++] = ch;
                if(i==4)
                {
                    cmdLen = ((unsigned int)cmdBuf[2])<<8;
                    cmdLen += (unsigned int)cmdBuf[3];
                }
                
                if(cmdLen>CMD_MAX_BUFLEN) return CMD_ABORT+1;
                if(i >= (cmdLen+4+2)) 
                {
                    
                	return CMD_OK;
        			Crc16CCITT((BYTE*)cmdBuf, i-2, crc); 
        			if(!memcmp((cmdBuf+i-2),crc,2))
        			{
        			
                                      return CMD_OK;
        			}
        			else 
                             {
        			    break;
        			}
                }
            }
        }
        else
        {
            i = 0;
            cmdFlag = 0;
            return CMD_OTHER;
        }
    }

    return CMD_ABORT;
}

int command_handler(void)
{
    uint8_t cRet,iRet;
    int i,iret;

    PortOpen(PCI_COM, PCI_COM_BAUD);
    while(1)
    {		
        cRet = WaitingCommand(); 

        if(cRet != CMD_OK) continue;  
#if (SENSOR_ENABLE == 1)
        if(Is_TriggerDetected())
        {
            if(cmdBuf[0] != PCI_ACTIVE_MODULE && cmdBuf[0] != PCI_RND_MODULE && cmdBuf[0] != SYS_CODE)
            {
                continue;
            }
        }
#endif
        switch(cmdBuf[0])
        {	
#if (PICC_ENABLE == 1)
            case PICC_CODE:
            case PICC_CODE2:
                Picc_Pro();
                break;
#endif
#if (SYSTEM_PRO_ENABLE == 1)
            case SYS_CODE:
                System_Pro();
                break;
#endif
#if (SENSOR_ENABLE == 1)
            case PCI_ACTIVE_MODULE:
                Active_Pro();
                break;
#endif
            default:			  		
                break;		  			
        } 		
    }						  			
} 

#if (SENSOR_ENABLE == 1)

int Active_Pro()
{
    char subCmd;
    unsigned char admin_type,mode;
    int iret;
    unsigned char flag;
    uint32_t TriggerStatus;
    unsigned char iv[16]={0};
    unsigned char modul[256]={0};
    unsigned char exp[4]={0};
    unsigned char outdata[256]={0};
    unsigned char hashout[256]={0};
    unsigned char resultout[33]={0};
    unsigned char tmpdata[256];

    subCmd = cmdBuf[1];

    switch(subCmd)
    {
       case PCI_CHECK_STATUS:
            cmdBuf[1]++;
            iret = s_ReadTriggerRecord(&TriggerStatus);
            cmdBuf[2] = 0;
            if(iret == 0)
            {
                cmdBuf[3] = 2+4;
            }
            else
            {
                iret = 0;
                cmdBuf[3] = 2 + 4;
                TriggerStatus = 0;
            }
            cmdBuf[4] = HI_BYTE(ABS(iret));
            cmdBuf[5] = LOW_BYTE(ABS(iret));
            cmdBuf[6] = (TriggerStatus >> 24) & 0xff;
            cmdBuf[7] = (TriggerStatus >> 16) & 0xff;
            cmdBuf[8] = (TriggerStatus >> 8) & 0xff;
            cmdBuf[9] = (TriggerStatus >> 0) & 0xff;
            
            SendingCommand();
            break;
        case PCI_ACTIVE:
            cmdBuf[1]++;
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;
	   
	/*     //verify server
	     memcpy(modul,"\xC8\x58\xB7\x84\x08\x3A\x3C\xA6\xD4\x95\x52\xF0\x9A\x1F\x5E\x27\x79\x53\x88\x67\x58\x61\xA5\x6C\x3C\xEE\x58\x9B\x37\x3F\x3F\xEE\xE5\xAC\x07\xC4\x36\x2E\x6A\xE0\x14\xBD\xA1\x0B\x6E\xB2\x24\x22\xEA\xAD\xB8\xCA\x0F\xC0\x6A\x6C\x25\xFD\x18\x63\xE8\x52\xF3\x3F\xBD\x62\x22\x0A\x1C\xC2\x60\x5B\x84\x82\x42\x71\x8A\xA2\x1B\xC4\xB0\x23\x09\xD4\x02\x24\x4F\x26\x52\x04\xE8\xD5\x22\x73\x3F\xCE\xEF\x46\x0C\x90\x6D\x5C\x4A\xB8\x70\x96\x44\x7C\x2E\x52\x4E\x30\x88\xA2\xC3\xEC\xD7\xF5\x3D\xFB\x02\xBE\x50\x49\xB7\x68\x19\x4E\xAB\x1B\x7C\xF4\x83\xCD\x3D\x18\x95\x68\xC6\x2B\x31\x54\x4E\x50\x26\x46\x57\x0F\xE9\x6A\x16\x45\x4B\x56\x50\x2C\xF9\x20\x98\x06\xAD\xF5\x3C\x83\xFF\x34\x2E\x49\xB7\x2F\x5B\x38\x80\x9C\x00\x21\xE4\x57\x58\x58\x2B\xD7\x42\xA5\x98\x0E\x8E\xCF\xFE\x9D\xED\x35\x5B\x26\xEA\x69\x32\x1E\x27\x0D\xA4\xC3\x5F\xC2\x27\xFB\x04\x52\x64\x7C\x39\x50\x13\x38\xBF\x5F\x47\xF4\xF2\x0E\x83\xB4\x44\xD1\x4A\xB8\x95\x84\xEE\x6D\xB5\xE6\xBF\xB2\xE8\x0D\x79\xF9\xF9\xB2\x5F\xD9\x83\xFA\xFB\xF7\x24\xB3\x9D\x97\x4C\x98\xAF\x4D\x8D\x27",256);
	     memcpy(exp,"\x00\x01\x00\x01",4);
	     memset(hashout,0,sizeof(hashout));
	     memset(resultout,0,sizeof(resultout));
	     Lib_Rsa(modul, 256, exp, 4, cmdBuf+4+16, 256, hashout);
	    
	     Lib_Hash_256(cmdBuf+4, 16, resultout);
	     if(memcmp(hashout+224,resultout,32)) //verify failed
     	     {
	     	    cmdBuf[4] = 0x00;
                  cmdBuf[5] = 0x01;
                  SendingCommand();
	    	    memset(resultout,0,sizeof(resultout));
		    memset(hashout,0,sizeof(hashout));
                  return 0;

	     } 
	     memset(resultout,0,sizeof(resultout));
	     memset(hashout,0,sizeof(hashout));
	     memset(iv,0,sizeof(iv));
	     Lib_Aes(iv, cmdBuf+4, outdata, g_rand, 16, 16, 0, DECRYPT);
	     memset(g_rand,0,sizeof(g_rand));
            mode = outdata[0];
	     memset(outdata,0,sizeof(outdata));*/
	     
            if(1) //(mode ==1)
            {
                cmdBuf[4] = 0x00;
                cmdBuf[5] = 0x00;
                SendingCommand();

#if (BEEP_ENABLE)
                Lib_Beep();
#endif
                Trigger_ClearStaus();//????????	
                s_ClearTriggerFlag();
                
                if(CheckTriggerStatus() == 0)
                {
                    flash_read(tmpdata, SENSOR_TRIGGER_ADDR, 16);
                    if(memcmp(tmpdata, SENSOR_TRIGGER_ON, sizeof(SENSOR_TRIGGER_ON)) == 0)	
                    {
                        SENSOR_Configuration();
                        SENSOR_NVIC_Enable();
                    }
                  //  s_PciInitMMK();
                }
                return 1;
            }
            else
            {
                cmdBuf[4] = 0x00;
                cmdBuf[5] = 0x01;
                SendingCommand();
                return 0;
            }
            break;
 	default:
		break;
   }
}
#endif


#if (PICC_ENABLE == 1)
int Picc_Pro()
{
    char subCmd;
    int len,i,j,iRet,flag;
    uint8_t byRet,mode;
    BYTE cardtype[2]={0},serialno[50]={0};
    APDU_SEND ApduSend;
    APDU_RESP ApduResp;
    BYTE buf[50];
    BYTE type,blkno,pwd[7]={0},UpdataBlkNo;
    uint16_t option,ms,TxLen,RxLen;
    BYTE txbuf[256],rxbuf[256],uid[20],sak[2];
    BYTE uidlen = 0,atslen = 0;
    BYTE cAts[40];
	
    len = (((unsigned int)cmdBuf[2])<<8)+(unsigned int)cmdBuf[3];
    subCmd = cmdBuf[1];
    
    switch(subCmd)
    {
    case 0x01:     //picc open
        iRet = Dll_PiccOpen();
        cmdBuf[1] = 0x02;
        cmdBuf[2] = 0;
        cmdBuf[3] = 0x02;
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x03: //picc close
        iRet = Dll_PiccClose();
        cmdBuf[1] = 0x04;
        cmdBuf[2] = 0;
        cmdBuf[3] = 0x02;
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));

        SendingCommand();
        break;
    case 0x05: //picc check
        cmdBuf[1] = 0x06;
        mode = cmdBuf[4];
        iRet = Dll_PiccCheck(mode,cardtype,serialno);
        cmdBuf[2] = 0;
        if(!iRet) cmdBuf[3] = 2+serialno[0]+1+2;
	 else cmdBuf[3] = 2;
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
	 if(!iRet)
	 {
#if (BEEP_ENABLE)
                Lib_Beep();
#endif
	        memcpy(&cmdBuf[6],cardtype,2);
	        memcpy(&cmdBuf[8],serialno,serialno[0]+1);
	 }
        SendingCommand();                           
        break;                        
    case 0x07:   //cmd change           
        memcpy(ApduSend.Command,&cmdBuf[4],4);
        ApduSend.Lc = MAKEWORD(cmdBuf[9],cmdBuf[8]);
        memcpy(ApduSend.DataIn,&cmdBuf[10],ApduSend.Lc);
        ApduSend.Le = MAKEWORD(cmdBuf[10+ApduSend.Lc+1],cmdBuf[10+ApduSend.Lc]);
        iRet = Dll_PiccCommand(&ApduSend,&ApduResp);
        cmdBuf[1] = 0x08;
        if(!iRet)
        {
	        cmdBuf[2] = HI_BYTE(ApduResp.LenOut+4);
	        cmdBuf[3] = LOW_BYTE(ApduResp.LenOut+4);
        }
        else 
        {
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;
        }
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        if(!iRet)
        {
            memcpy(&cmdBuf[6],ApduResp.DataOut,ApduResp.LenOut);
            cmdBuf[6+ApduResp.LenOut] = ApduResp.SWA;
            cmdBuf[6+ApduResp.LenOut+1] = ApduResp.SWB;
        }
        SendingCommand();                              
        break;
    case 0x09:    //remove card
        iRet = Dll_PiccRemove();
        cmdBuf[1] = 0x0a;
        cmdBuf[2] = 0;
        cmdBuf[3] = 0x02;
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
     case 0x0b:    // halt
        iRet = Dll_PiccHaltA();//Lib_PiccHalt();
        cmdBuf[1] = 0x0c;
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
     case 0x0d:
        Dll_PiccReset();//picc_reset();
        iRet = 0;//Lib_PiccReset();
        cmdBuf[1] = 0x0e;
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x11:
        cmdBuf[1] = 0x12;
        type = cmdBuf[4];
        blkno = cmdBuf[5];
        memset(pwd,0,sizeof(pwd));
        memset(serialno,0,sizeof(serialno));
        memcpy(pwd,cmdBuf+6,6);
        memcpy(serialno,cmdBuf+12,4);

        iRet = Dll_MfcAuthenticate(type,blkno,pwd,serialno);
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x13:
        cmdBuf[1] = 0x14;
        blkno = cmdBuf[4];

        iRet = Dll_MfcReadBlock(blkno,buf);
        if(iRet != 0)
        {
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;       
            cmdBuf[4] = HI_BYTE(ABS(iRet));
            cmdBuf[5] = LOW_BYTE(ABS(iRet));
            SendingCommand();
            return 1;
        }
        cmdBuf[2] = 0;
        cmdBuf[3] = 2+16;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        memcpy(cmdBuf+6,buf,16);
        SendingCommand();
        break;
    case 0x15:
        cmdBuf[1] = 0x16;
        blkno = cmdBuf[4];
        memcpy(buf,cmdBuf+5,16);

        iRet = Dll_MfcWriteBlock(blkno,buf);
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x17:
        cmdBuf[1] = 0x18;
        type = cmdBuf[4];
        blkno = cmdBuf[5];
        memcpy(buf,cmdBuf+6,4);
        UpdataBlkNo = cmdBuf[10];

        iRet = Dll_MfcOperate(type,blkno,buf,UpdataBlkNo);
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x19:
        cmdBuf[1] ++;
        memset(cAts, 0, sizeof(cAts));
        iRet =Dll_TypeA_GetATS(cAts);
        if(iRet)
        {
        cmdBuf[2] = 0;
        cmdBuf[3] = 2; 
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
        }

        memcpy(&cmdBuf[6], cAts, cAts[0]);
        cmdBuf[2] = 0;
        cmdBuf[3] = 2 + cAts[0]; 
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x1B://PICC_M1INCREMENT
 		cmdBuf[1] ++;
	blkno = cmdBuf[4];
	memcpy(buf,cmdBuf+5,len-1);

 		iRet = Dll_MfcIncrement(blkno,buf);
	cmdBuf[2] = 0;
	cmdBuf[3] = 2;       
	cmdBuf[4] = HI_BYTE(ABS(iRet));
	cmdBuf[5] = LOW_BYTE(ABS(iRet));
	SendingCommand();
 	break;
    case 0x1D://PICC_M1DECREMENT
     		cmdBuf[1] ++;
		blkno = cmdBuf[4];
		memcpy(buf,cmdBuf+5,len-1);

     		iRet = Dll_MfcDecrement(blkno,buf);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
     case 0x1F://PICC_M1RESTORE
     		cmdBuf[1] ++;
		blkno = cmdBuf[4];

     		iRet = Dll_MfcRestore(blkno);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
    case 0x21://PICC_M1TRANSFER
     		cmdBuf[1]++;
		blkno = cmdBuf[4];

     		iRet = Dll_MfcTransfer(blkno);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x29://PICC_REQA
     		cmdBuf[1] ++;
     		iRet = Dll_PiccReqa(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x2B://PICC_REQB
     		cmdBuf[1] ++;
     		iRet = Dll_PiccReqb(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x2D://PICC_WUPA
     		cmdBuf[1] ++;
     		iRet = Dll_PiccWupa(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+2;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x2F://PICC_WUPB
     		cmdBuf[1] ++;
     		iRet = Dll_PiccWupb(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+13;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
     case 0x31://PICC_ANTICOLLA
     		cmdBuf[1] ++;
     		iRet = Dll_PiccAnticoll_A(&cmdBuf[6],&uidlen,uid,sak);
		memcpy(cmdBuf+7,uid,uidlen);
		cmdBuf[7+uidlen] = sak[0];
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+2+uidlen;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x33://PICC_ANTICOLLB
     		cmdBuf[1] ++;
     		iRet = Dll_PiccAnticoll_B(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+4;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x35://PICC_RATS
     		cmdBuf[1] ++;
     		iRet = Dll_PiccRats(&atslen,&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+atslen;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
     case 0x37://PICC_ATTRIB
     		cmdBuf[1] ++;
     		iRet = Dll_PiccAttrib(&atslen,&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+atslen;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
        case 0x39://PICC_DESELECTA
            cmdBuf[1]++;
            Dll_Deselect(0,0);
            cmdBuf[2] = 0;
            cmdBuf[3] = 2 ;       
            cmdBuf[4] = HI_BYTE(ABS(iRet));
            cmdBuf[5] = LOW_BYTE(ABS(iRet));
            SendingCommand();
            break;
    case 0x41://PICC_GETINFO
     		cmdBuf[1] ++;
     		iRet = Dll_PiccGetInformation(&cmdBuf[6]);
		cmdBuf[2] = 0;
		cmdBuf[3] = 2+cmdBuf[6]+1;       
		cmdBuf[4] = HI_BYTE(ABS(iRet));
		cmdBuf[5] = LOW_BYTE(ABS(iRet));
		SendingCommand();
	 	break;
    case 0x43://PICC_CMDEXCHANGE
        cmdBuf[1] ++;
        TxLen = cmdBuf[4]*256+cmdBuf[5];
        ms = cmdBuf[6+TxLen];
        memcpy(txbuf,cmdBuf+6,TxLen);
        iRet = Dll_PiccApdu(txbuf,TxLen,cmdBuf+6,&RxLen);
        cmdBuf[2] = 0;
        cmdBuf[3] = 2+RxLen;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x51:
        cmdBuf[1]++;

        iRet = Dll_PiccAntennaOff();//pcd_antenna_off();
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
    case 0x53:
        cmdBuf[1]++;

        iRet = Dll_PiccAntennaOn();//pcd_antenna_on();
        cmdBuf[2] = 0;
        cmdBuf[3] = 2;       
        cmdBuf[4] = HI_BYTE(ABS(iRet));
        cmdBuf[5] = LOW_BYTE(ABS(iRet));
        SendingCommand();
        break;
     case 0x55:
            cmdBuf[1]++;

            iRet = Dll_PiccAntennaOn();//pcd_antenna_on();
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;       
            cmdBuf[4] = HI_BYTE(ABS(iRet));
            cmdBuf[5] = LOW_BYTE(ABS(iRet));
            SendingCommand();
            break;
        case 0x59:
        case 0x20:
            iRet = Dll_ID_Command(&cmdBuf[4],len,&cmdBuf[6],&len);
            cmdBuf[1]++;
            cmdBuf[2] = 0;
            cmdBuf[3] = 2+len;       
            cmdBuf[4] = HI_BYTE(ABS(iRet));
            cmdBuf[5] = LOW_BYTE(ABS(iRet));
            SendingCommand();
            break;
     default:
              break;
    }
  
}
#endif


#if (SYSTEM_PRO_ENABLE == 1)
int System_Pro()
{
    char subCmd;
    int ms;
    int len,iret;
    BYTE datebuf[20],mode;
    uint32_t rtc = 0;
    int outdata_len;
    uchar SeriN [32];
	
    len = (((unsigned int)cmdBuf[2])<<8)+(unsigned int)cmdBuf[3];
    subCmd = cmdBuf[1];
    
    switch(subCmd)
    {
#if (RTC_ENABLE == 1)
   	 case 0x01:
			cmdBuf[1] = 0x02;
			cmdBuf[2] = 0;
			cmdBuf[3] = 2;
			iret = Dll_SysSetTime(cmdBuf+4);//set rtc
			cmdBuf[4] = HI_BYTE(ABS(iret));
			cmdBuf[5] = LOW_BYTE(ABS(iret));
			SendingCommand();
			break;
		case 0x03:
			cmdBuf[1] = 0x04;
			cmdBuf[2] = 0;
			cmdBuf[3] = 2+6;
			iret = Dll_SysGetTime(datebuf);
			cmdBuf[4] = HI_BYTE(ABS(iret));
			cmdBuf[5] = LOW_BYTE(ABS(iret));
			memcpy(cmdBuf+6,datebuf,6);
			SendingCommand();
		break;
#endif
		case 0x05://get version
			cmdBuf[1] = 0x06;
			cmdBuf[2] = 0;
			cmdBuf[3] = 0x06+2;
			iret = Dll_SysGetVersion(cmdBuf+6);
			cmdBuf[4] = HI_BYTE(ABS(iret));
			cmdBuf[5] = LOW_BYTE(ABS(iret));
			SendingCommand();
			break;
            
#if (LED_CONTROL_ENABLE == 1)
	 case 0x07:
				 iret = Lib_SetLed(cmdBuf[4],cmdBuf[5]);
				 cmdBuf[1] = 0x08;
				 cmdBuf[2] = 0;
				 cmdBuf[3] = 0x02;
				 cmdBuf[4] = HI_BYTE(ABS(iret));
				 cmdBuf[5] = LOW_BYTE(ABS(iret));
				 SendingCommand();
         break;
#endif
#if (BEEP_ENABLE == 1)
  	case 0x09:
				 Lib_Beep();
				 cmdBuf[1] = 0x0a;
				 cmdBuf[2] = 0;
				 cmdBuf[3] = 0x02;
				 cmdBuf[4] = 0;
				 cmdBuf[5] = 0;
				 SendingCommand();
         break; 
			case 0x0b:
				 ms = (((unsigned int)cmdBuf[5])<<8)+(unsigned int)cmdBuf[6];
				 Dll_SysBeef(cmdBuf[4],ms);
				 cmdBuf[1] = 0x0c;
				 cmdBuf[2] = 0;
				 cmdBuf[3] = 0x02;
				 cmdBuf[4] = 0;
				 cmdBuf[5] = 0;
		                SendingCommand();
         break; 
#endif
			case 0x0d://get cpu sn
       case 0x13:
    	        cmdBuf[1]++;
		 cmdBuf[2] = 0;
		 cmdBuf[3] = 16+2;
		 cmdBuf[4] = 0;
		 cmdBuf[5] = 0;
		 GetUSN(&cmdBuf[6]);
		 SendingCommand();
         break;
       case 0x17:
       case 0x0c:
            cmdBuf[1]++;
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;
            cmdBuf[1] = 0x0d;
            cmdBuf[2] = 0x00;
            cmdBuf[3] = 0x02;
            memcpy(SeriN, &cmdBuf[4], len);
            //iret=0;
            if(len > 20)
                iret = -1001;
            else
                iret = Dll_SysWriteSN(SeriN, (unsigned char)len);
            cmdBuf[4] = HI_BYTE(ABS(iret));
            cmdBuf[5] = LOW_BYTE(ABS(iret));
            SendingCommand();
		break;
	case 0x19:
       case 0x0e:
		cmdBuf[1]++;
		 iret = Dll_SysReadSN(SeriN);
	        outdata_len = 12;
    	        if(iret == 0)
                {   
                    cmdBuf[2] = HI_BYTE(outdata_len + 2);
                    cmdBuf[3] = LOW_BYTE(outdata_len + 2);
                    cmdBuf[4] = HI_BYTE(ABS(iret));
                    cmdBuf[5] = LOW_BYTE(ABS(iret));
                    memcpy(&cmdBuf[6], SeriN, outdata_len);
                }
                else
                {
                        cmdBuf[2] = 0;
                        cmdBuf[3] = 2;
                        cmdBuf[4] = HI_BYTE(ABS(iret));
                        cmdBuf[5] = LOW_BYTE(ABS(iret));
                }
                SendingCommand();
		break;
        case 0x30:
            SYSCTRL_SoftReset();
            break;
#if (SENSOR_ENABLE == 1)
        case 0x31:
            cmdBuf[1]++;
            mode = cmdBuf[4];
            cmdBuf[2] = 0;
            cmdBuf[3] = 2;
            if(mode)
            {
                flash_write_witherase(SENSOR_TRIGGER_ADDR,SENSOR_TRIGGER_ON,sizeof(SENSOR_TRIGGER_ON));
                if(CheckTriggerStatus() == 0)
                {
                    SENSOR_Configuration();
                    SENSOR_NVIC_Enable();
                }
            }
            else
            {
                eraseFlashPage(SENSOR_TRIGGER_ADDR);
                SENSOR_Close();
            }
            iret = 0;
            cmdBuf[4] = HI_BYTE(ABS(iret));
            cmdBuf[5] = LOW_BYTE(ABS(iret));
            SendingCommand();
            break;
        case 0x33:
            cmdBuf[1]++;
            cmdBuf[2] = 0;
            cmdBuf[3] = 3;

            memset(datebuf, 0 , sizeof(datebuf));
            flash_read(datebuf, SENSOR_TRIGGER_ADDR, 16);
            if(memcmp(datebuf, SENSOR_TRIGGER_ON, sizeof(SENSOR_TRIGGER_ON)) == 0)	
            {
                cmdBuf[6] = 1;
            }
            else
            {
                cmdBuf[6] = 0;
            }

            iret = 0;
            cmdBuf[4] = HI_BYTE(ABS(iret));
            cmdBuf[5] = LOW_BYTE(ABS(iret));
            SendingCommand();
            break;
#endif
	default:
		break;
    }
}
#endif



