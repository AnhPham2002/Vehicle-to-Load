#ifndef _LPF_H_
#define _LPF_H_

#include <math.h>

typedef struct
{
    float In;       // Variable: Input
    float In_1;     // History: Previous Input
    float Out;      // Variable: Output
    float Out_1;    // History: Previous Output
    float K_In;     // Input Coefficient
    float K_Out;    // Output Coefficient
} LPF;

#define LPF_INIT_MACRO(v,fc,Ts)\
        v.In = 0;\
        v.In_1 = 0;\
        v.Out = 0;\
        v.Out_1 = 0;\
        v.K_In = Ts / (2 / (2 * M_PI * fc) + Ts);\
        v.K_Out = (2 / (2 * M_PI * fc) - Ts) / (2 / (2 * M_PI * fc) + Ts);

#define LPF_CALC_MACRO(v)\
        v.Out = v.K_Out * v.Out_1 + v.K_In * (v.In + v.In_1);\
        v.Out_1 = v.Out;\
        v.In_1 = v.In;

#define LPF_RST_MACRO(v)\
        v.In = 0;\
        v.In_1 = 0;\
        v.Out = 0;\
        v.Out_1 = 0;

#endif /* _LPF_H_ */
