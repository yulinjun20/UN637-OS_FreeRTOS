#ifndef _TOUCH_H_
#define _TOUCH_H_


#include <stdbool.h>


typedef struct {
    bool touch;
    bool continueReading;
    uint16_t x;
    uint16_t y;
} TouchStatus_t;


#endif
