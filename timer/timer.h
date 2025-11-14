#ifndef _TIMER_H_
#define _TIMER_H_

#ifdef MH1903_MY_CUSTOM_BUILD

void s_SetPwrKbTimerEvent(void(*handler)(void),unsigned int timeMs);
void s_SetBeepTimerEvent(void(*handler)(void),unsigned int timeus);


void s_SetTimer(unsigned char TimerNo, unsigned long count);
unsigned long s_CheckTimer(unsigned char TimerNo);




#endif
#endif

