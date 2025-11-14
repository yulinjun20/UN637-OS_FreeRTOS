#ifndef __COMMANDPRO_H__
#define __COMMANDPRO_H__

#ifdef __cplusplus
extern "C" {
#endif
	
                     //602 bytes 
	

#define PCI_ACTIVE_MODULE           0xb9	
#define PCI_KEY_LOAD_MODULE         0xb3
#define PCI_KEY_USING_MODULE         0xb6
#define PCI_RND_MODULE              		0xbc



#define SAMCARD_CODE				0xc1
#define MSR_CODE			      0xc2
#define PICC_CODE                   0xba  //0xc3
#define PICC_CODE2                  0xc3


#define SYS_CODE                    0xd1




#define PCI_KEY_LOAD_MASTER 		0x22
#define PCI_KEY_LOAD_SESSION 		0x24
#define PCI_KEY_LOAD_DUKPTK 		0x26
#define PCI_CHECK_STATUS 			0x03
#define PCI_ACTIVE 					0x0d

#define PCI_PIN_ENC_TPK 			0x01
#define PCI_MAC_ENC_TAK 			0x03
#define PCI_DATA_ENC_TDK 			0x05
#define PCI_ACCOUN_ENC_TCHDK          0x07
#define PCI_PIN_ENC_AES_TPK 		0x09
#define PCI_MAC_ENC_AES_TAK 		0x0b
#define PCI_DATA_ENC_AES_TDK 		0x0d
#define PCI_ACCOUNT_ENC_AES_TCHDK 0x0f
#define PCI_PIN_ENC_DUKPT 			0x11
#define PCI_MAC_ENC_DUKPT 			0x13
#define PCI_DATA_ENC_DUKPT 		0x15
#define PCI_OFFLINE_ENC_VER 		0x17
#define PCI_OFFLINE_CLR_VER 		0x19
#define PCI_CLEAR_APP_KEYS               0x1b
#define PCI_CLEAR_ALL_APPS_KEYS     0x1d



#define CMD_ACTIVATE     0x55
#define CMD_KEYLOAD     0x51
#define CMD_PCITEST     0x52
#define CMD_VERSION				 0x1e
#define CMD_MENU				 0x1f
#define CMD_ENTER                0x0d
#define CMD_OTHER       0xee
#define CMD_CANCEL		0xfe
#define CMD_OK			0x00
#define CMD_ABORT		0x01

#define CMD_MAX_BUFLEN		3000 //512//5120


#define PCI_KEY_LOAD_AUTH_STEP1               0x16
#define PCI_KEY_LOAD_AUTH_STEP2                0x18

#define DUKPTKEY_MAXNUM     1

int Active_Pro();
//void GetRand();
//void KeyLoad_Pro();
int System_Pro();
//int  KeyUsing_Pro();
//void SamCard_Pro();
//void Magcard_Pro();
int Picc_Pro();
void EmvL2_Pro(void);
void InitKeyLoad_Pro();
void SessionKeyLoad_Pro();
int DukptLoadKey(unsigned char app_no,unsigned char KeyId,unsigned char BdkLen,unsigned char KsnLen,unsigned char *BdkKsn);

void SendingCommand();
int WaitingCommand();

int command_handler(void);


#endif

