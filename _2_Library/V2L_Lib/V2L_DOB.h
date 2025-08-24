#ifndef _V2L_DOB_H_
#define _V2L_DOB_H_

typedef struct
{
    float In_i;         // Input: Current input
    float In_i_1;       // Variable: Previous current input
    float In_v;         // Input: Voltage input
    float In_v_1;       // Variable: Previous voltage input
    float Out;          // Output: DOB ouput
    float Out_1;        // Variable: Previous output
    float a1;           // Intermediate parameter
    float a2;           // Intermediate parameter
    float a3;           // Intermediate parameter
} V2L_DOB;

#define DOB_INIT_MACRO(v,fc,Cf,Ts)\
        v.In_i = 0;\
        v.In_i_1 = 0;\
        v.In_v = 0;\
        v.In_v_1 = 0;\
        v.Out = 0;\
        v.Out_1 = 0;\
        v.a1 = (2 / (2 * M_PI * fc) - Ts) / (2 / (2 * M_PI * fc) + Ts);\
        v.a2 = Ts / (2 / (2 * M_PI * fc) + Ts);\
        v.a3 = -2 * Cf / (2 / (2 * M_PI * fc) + Ts);

#define DOB_CALC_MACRO(v)\
        v.Out = v.a1 * v.Out_1 + v.a2 * (v.In_i + v.In_i_1) + v.a3 * (v.In_v - v.In_v_1);\
        v.Out_1 = v.Out;\
        v.In_i_1 = v.In_i;\
        v.In_v_1 = v.In_v;


#define DOB_RESET_MACRO(v)\
        v.In_i = 0;\
        v.In_i_1 = 0;\
        v.In_v = 0;\
        v.In_v_1 = 0;\
        v.Out = 0;\
        v.Out_1 = 0;


#endif /* _V2L_DOB_H_ */
