#ifndef _PR_CONTROLLER_H_
#define _PR_CONTROLLER_H_

typedef struct {
    float  Kp;              // Parameter: Proportional gain
    float  Kr;              // Parameter: Resonant gain
    float  Kc;              // Parameter: Compensation gain
    float  Up;              // Variable: Proportional output
    float  Ur;              // Variable: Resonant output
    float  Ur_1;            // Variable: Previous resonant output
    float  Ur_2;            // Variable: Previous previous resonant output
    float  Uc;              // Variable: Compensation output
    float  OutMax;          // Parameter: Maximum output
    float  OutMin;          // Parameter: Minimum output
    float  OutPreSat;       // Variable: Pre-saturated output
    float  Out;             // Output: PR output
    float  Feedforward;     // Feedforward compensation
    float  Err;             // Input: Error
    float  Err_1;           // Variable: Previous error
    float  Err_2;           // Variable: Previous previous error
    float  a1;              // Intermediate parameter
    float  a2;              // Intermediate parameter
    float  b0;              // Intermediate parameter
    float  b1;              // Intermediate parameter
    float  b2;              // Intermediate parameter
} PR_CTRLR;

#define PR_INIT_MACRO(v,N,h,f1,Ts)\
        v.Kp = 0;\
        v.Kr = 0;\
        v.Kc = 0;\
        v.Up = 0;\
        v.Ur = 0;\
        v.Ur_1 = 0;\
        v.Ur_2 = 0;\
        v.Uc = 0;\
        v.OutPreSat = 0;\
        v.OutMax = 0;\
        v.OutMin = 0;\
        v.Out = 0;\
        v.Feedforward = 0;\
        v.Err = 0;\
        v.Err_1 = 0;\
        v.Err_2 = 0;\
        v.a1 = - (-8 + 2 * h * h * (2 * M_PI * f1) * (2 * M_PI * f1) * Ts * Ts) / (4 + h * h * (2 * M_PI * f1) * (2 * M_PI * f1) * Ts * Ts);\
        v.a2 = -1;\
        v.b0 = (2 * CLAcosPU(N * h * f1 * Ts) - Ts * h * 2 * M_PI * f1 * CLAsinPU(N * h * f1 * Ts)) / (4 + h * h * (2 * M_PI * f1) * (2 * M_PI * f1) * Ts * Ts);\
        v.b1 = -2 * Ts * h * 2 * M_PI * f1 * CLAsinPU(N * h * f1 * Ts) / (4 + h * h * (2 * M_PI * f1) * (2 * M_PI * f1) * Ts * Ts);\
        v.b2 = (-2 * CLAcosPU(N * h * f1 * Ts) - Ts * h * 2 * M_PI * f1 * CLAsinPU(N * h * f1 * Ts)) / (4 + h * h * (2 * M_PI * f1) * (2 * M_PI * f1) * Ts * Ts);

#define PR_CALC_MACRO(v)\
        v.Up = v.Kp * v.Err;\
        v.Ur = v.a1 * v.Ur_1 + v.a2 * v.Ur_2 + v.Kr * (v.b0 * v.Err + v.b1 * v.Err_1 + v.b2 * v.Err_2);\
        v.Uc = v.Kc * (v.Out - v.OutPreSat);\
        v.OutPreSat = v.Up + v.Ur + v.Uc + v.Feedforward;\
        if (v.OutPreSat > v.OutMax) v.Out = v.OutMax;\
        else if (v.OutPreSat < v.OutMin) v.Out = v.OutMin;\
        else v.Out = v.OutPreSat;\
        v.Ur_2 = v.Ur_1;\
        v.Ur_1 = v.Ur;\
        v.Err_2 = v.Err_1;\
        v.Err_1 = v.Err;

#define PR_RESET_MACRO(v)\
        v.Up = 0;\
        v.Ur = 0;\
        v.Ur_1 = 0;\
        v.Ur_2 = 0;\
        v.Uc = 0;\
        v.OutPreSat = 0;\
        v.Out = 0;\
        v.Feedforward = 0;\
        v.Err = 0;\
        v.Err_1 = 0;\
        v.Err_2 = 0;

#endif /* _PR_CONTROLLER_H_ */
