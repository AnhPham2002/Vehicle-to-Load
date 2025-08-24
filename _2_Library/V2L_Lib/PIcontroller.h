#ifndef _PI_CONTROLLER_H_
#define _PI_CONTROLLER_H_

typedef struct
{
    float  Kp;              // Parameter: Proportional gain
    float  Ki;              // Parameter: Integral gain
    float  Kc;              // Parameter: Compensation gain
    float  Up;              // Variable: Proportional output
    float  Ui;              // Variable: Integral output
    float  Uc;              // Variable: Compensation output
    float  OutMax;          // Parameter: Maximum output
    float  OutMin;          // Parameter: Minimum output
    float  OutPreSat;       // Variable: Pre-saturated output
    float  Out;             // Output: PI output
    float  Err;             // Input: Error
    float  Err_1;           // Variable: Previous error
    float  Feedforward;     // Feedforward compensation
} PI_CTRLR;

#define PI_INIT_MACRO(v)\
        v.Kp = 0;\
        v.Ki = 0;\
        v.Kc = 0;\
        v.Up = 0;\
        v.Ui = 0;\
        v.Uc = 0;\
        v.OutMax = 0;\
        v.OutMin = 0;\
        v.OutPreSat = 0;\
        v.Out = 0;\
        v.Err = 0;\
        v.Err_1 = 0;\
        v.Feedforward = 0;

#define PI_CALC_MACRO(v)\
        v.Up = v.Kp * v.Err;\
        v.Ui = v.Ui + v.Ki*(v.Err + v.Err_1);\
        v.Uc = v.Kc * (v.Out - v.OutPreSat);\
        v.OutPreSat = v.Up + v.Ui + v.Uc + v.Feedforward;\
        if (v.OutPreSat > v.OutMax) v.Out = v.OutMax;\
        else if (v.OutPreSat < v.OutMin) v.Out = v.OutMin;\
        else v.Out = v.OutPreSat;\
        v.Err_1 = v.Err;

#define PI_RESET_MACRO(v)\
        v.Up = 0;\
        v.Ui = 0;\
        v.Uc = 0;\
        v.OutPreSat = 0;\
        v.Err = 0;\
        v.Err_1 = 0;\
        v.Out = 0;

#endif /* _PI_CONTROLLER_H_ */
