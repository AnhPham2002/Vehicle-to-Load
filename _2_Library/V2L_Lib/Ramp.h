#ifndef _RAMP_H_
#define _RAMP_H_

typedef struct
{
    float Target;           // Input: Target value input
    float k;                // Parameter: Coefficient Ramp
    float StepMax;          // Parameter: Max Step
    float StepMin;          // Parameter: Min Step
    float Step;             // Variable: Step
    float SetPoint;         // Output: Reference current
} RAMP;

#define RAMP_CALC_MACRO(v)\
        if ((v.Target - v.SetPoint >= -v.StepMin) && (v.Target - v.SetPoint <= v.StepMin)) v.SetPoint = v.Target;\
        else\
        {\
            v.Step = v.k * (v.Target - v.SetPoint);\
            if ((v.Target > v.SetPoint) && (v.Step > v.StepMax)) v.Step = v.StepMax;\
            if ((v.Target < v.SetPoint) && (v.Step < -v.StepMax)) v.Step = -v.StepMax;\
            if ((v.Target > v.SetPoint) && (v.Step < v.StepMin)) v.Step = v.StepMin;\
            if ((v.Target < v.SetPoint) && (v.Step > -v.StepMax)) v.Step = -v.StepMin;\
            v.SetPoint += v.Step;\
        }

#define RAMP_INIT_MACRO(v)\
        v.Target = 0;\
        v.k = 0;\
        v.StepMax = 0;\
        v.StepMin = 0;\
        v.Step = 0;\
        v.SetPoint = 0;

#endif /* _RAMP_H_ */
