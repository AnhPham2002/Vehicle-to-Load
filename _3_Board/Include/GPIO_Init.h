#ifndef _GPIO_INIT_H_
#define _GPIO_INIT_H_
#include "F2837xD_Device.h"

//
// Driver GPIO
//
/* Reset Driver */
#define DR1_RST 123U
#define DR2_RST 59U
#define DR3_RST 29U
#define DR4_RST 130U
#define DR5_RST 26U
/* Fault Signal */
#define FLT1H   61U
#define FLT1L   122U
#define FLT2H   58U
#define FLT2L   124U
#define FLT3H   125U
#define FLT3L   66U
#define FLT4H   131U
#define FLT4L   63U
#define FLT5H   64U
#define FLT5L   27U

void GPIO_Init(void);


#endif /* _GPIO_INIT_H_ */
