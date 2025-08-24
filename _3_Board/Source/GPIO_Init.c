#include "GPIO_Init.h"

void GPIO_Init(void)
{
    EALLOW;

    // PWM1A
    GpioCtrlRegs.GPAGMUX1.bit.GPIO0 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO0 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO0 = 1;

    // PWM1B
    GpioCtrlRegs.GPAGMUX1.bit.GPIO1 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;

    // PWM2A
    GpioCtrlRegs.GPAGMUX1.bit.GPIO2 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1;

    // PWM2B
    GpioCtrlRegs.GPAGMUX1.bit.GPIO3 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;

    // PWM3A
    GpioCtrlRegs.GPAGMUX1.bit.GPIO4 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO4 = 1;

    // PWM3B
    GpioCtrlRegs.GPAGMUX1.bit.GPIO5 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO5 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO5 = 1;

    // PWM4A
    GpioCtrlRegs.GPAGMUX1.bit.GPIO6 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO6 = 1;

    // PWM4B
    GpioCtrlRegs.GPAGMUX1.bit.GPIO7 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO7 = 1;

    // PWM5A
    GpioCtrlRegs.GPAGMUX1.bit.GPIO8 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO8 = 1;

    // PWM5B
    GpioCtrlRegs.GPAGMUX1.bit.GPIO9 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 1;

    // Blue LED
    GpioCtrlRegs.GPAGMUX2.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;                 // 0: Input; 1: Output
    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 0;                 // 0: Enable pull-up; 1: Disable pull-up

    // Red LED
    GpioCtrlRegs.GPBGMUX1.bit.GPIO34 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO34 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO34 = 0;

    // Fault High Side 1
    GpioCtrlRegs.GPBGMUX2.bit.GPIO61 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO61 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO61 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO61 = 0;

    // Reset Driver 1
    GpioCtrlRegs.GPDGMUX2.bit.GPIO123 = 0;
    GpioCtrlRegs.GPDMUX2.bit.GPIO123 = 0;
    GpioCtrlRegs.GPDDIR.bit.GPIO123 = 1;
    GpioCtrlRegs.GPDPUD.bit.GPIO123 = 0;

    // Fault Low Side 1
    GpioCtrlRegs.GPDGMUX2.bit.GPIO122 = 0;
    GpioCtrlRegs.GPDMUX2.bit.GPIO122 = 0;
    GpioCtrlRegs.GPDDIR.bit.GPIO122 = 0;
    GpioCtrlRegs.GPDPUD.bit.GPIO122 = 0;

    // Fault High Side 2
    GpioCtrlRegs.GPBGMUX2.bit.GPIO58 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO58 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO58 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO58 = 0;

    // Reset Driver 2
    GpioCtrlRegs.GPBGMUX2.bit.GPIO59 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO59 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO59 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO59 = 0;

    // Fault Low Side 2
    GpioCtrlRegs.GPDGMUX2.bit.GPIO124 = 0;
    GpioCtrlRegs.GPDMUX2.bit.GPIO124 = 0;
    GpioCtrlRegs.GPDDIR.bit.GPIO124 = 0;
    GpioCtrlRegs.GPDPUD.bit.GPIO124 = 0;

    // Fault High Side 3
    GpioCtrlRegs.GPDGMUX2.bit.GPIO125 = 0;
    GpioCtrlRegs.GPDMUX2.bit.GPIO125 = 0;
    GpioCtrlRegs.GPDDIR.bit.GPIO125 = 0;
    GpioCtrlRegs.GPDPUD.bit.GPIO125 = 0;

    // Reset Driver 3
    GpioCtrlRegs.GPAGMUX2.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO29 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;

    // Fault Low Side 3
    GpioCtrlRegs.GPCGMUX1.bit.GPIO66 = 0;
    GpioCtrlRegs.GPCMUX1.bit.GPIO66 = 0;
    GpioCtrlRegs.GPCDIR.bit.GPIO66 = 0;
    GpioCtrlRegs.GPCPUD.bit.GPIO66 = 0;

    // Fault High Side 4
    GpioCtrlRegs.GPEGMUX1.bit.GPIO131 = 0;
    GpioCtrlRegs.GPEMUX1.bit.GPIO131 = 0;
    GpioCtrlRegs.GPEDIR.bit.GPIO131 = 0;
    GpioCtrlRegs.GPEPUD.bit.GPIO131 = 0;

    // Reset Driver 4
    GpioCtrlRegs.GPEGMUX1.bit.GPIO130 = 0;
    GpioCtrlRegs.GPEMUX1.bit.GPIO130 = 0;
    GpioCtrlRegs.GPEDIR.bit.GPIO130 = 1;
    GpioCtrlRegs.GPEPUD.bit.GPIO130 = 0;

    // Fault Low Side 4
    GpioCtrlRegs.GPBGMUX2.bit.GPIO63 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO63 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO63 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO63 = 0;

    // Fault High Side 5
    GpioCtrlRegs.GPCGMUX1.bit.GPIO64 = 0;
    GpioCtrlRegs.GPCMUX1.bit.GPIO64 = 0;
    GpioCtrlRegs.GPCDIR.bit.GPIO64 = 0;
    GpioCtrlRegs.GPCPUD.bit.GPIO64 = 0;

    // Reset Driver 5
    GpioCtrlRegs.GPAGMUX2.bit.GPIO26 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO26 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO26 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO26 = 0;

    // Fault Low Side 5
    GpioCtrlRegs.GPAGMUX2.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO27 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO27 = 0;

    EDIS;
}
