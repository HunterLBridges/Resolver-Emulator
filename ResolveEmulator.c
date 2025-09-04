
//
// Included Files
//
#include "board.h"
#include "math.h"
#define T 0.000005f
#define TWOPI 6.2831853f
#define DACOFFSET 2047.5f
#define EXCIT_AMPL 1241.0f


static float theta1 = 0.0f;
static float theta2 = 0.0f;
static float theta3 = 0.0f;
//uint16_t T = 0.000002;
//uint16_t omega1 = (2 * 3.1415926 * 100000);
//uint16_t omega2 = (2 * 3.1415926 * 10000);
//uint16_t omega3 = (2 * 3.1415926 * 10);
const float theta1_step = TWOPI * 10000.0f * T;
const float theta2_step = TWOPI * 1000.0f * T;
const float theta3_step = TWOPI * 10.0f * T;
float count = 0;

volatile uint16_t dacouta;
volatile uint16_t dacoutb;
volatile uint16_t dacoutc;

volatile float res_sin;
volatile float res_cos;

volatile float sintheta;
volatile float costheta;

volatile float excittheta;
volatile float excite;

//
// Function Declarations
//
__interrupt void INT_myADCA_1_ISR(void);

//
// Main
//
void main(void)
{
    //
    // Initialize device clock and peripherals
    //      
    Device_init();
    
    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();
    
    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();
    
    //
    // Initialize all of the required peripherals using SysConfig
    //
    Board_init();

    // Enable global interrupts and real-time debug
    //
    EINT;
    ERTM;

    //
    // Main Loop
    //
    while(1){}

}

__interrupt void INT_myADCA_1_ISR(void)
{   
    GPIO_togglePin(myGPIO0);
    count++;
    // step incrementor for each cycle
    theta1 += theta1_step;
    theta2 += theta2_step; 
    theta3 += theta3_step;

    // resets theta if greater than 2 pi
    if(theta1 >= TWOPI) theta1 -= TWOPI;
    if(theta2 >= TWOPI) theta2 -= TWOPI;
    if(theta3 >= TWOPI) theta3 -= TWOPI;

    // calculating the excitation
    excittheta = sinf(theta1);
    excite = EXCIT_AMPL * excittheta;

    //calculating resolver signals
    sintheta = sinf(theta2);
    costheta = cosf(theta3);

    res_sin = excite * sintheta;
    res_cos = excite * costheta;

    // dacouta = (DACOFFSET + excite);
    dacouta = (DACOFFSET + excite);
    dacoutb = (DACOFFSET + res_sin);
    dacoutc = (DACOFFSET + res_cos);
    // dacouta = 0;
    // dacoutb = 0;
    // dacoutc = 0;


    // putting resolve values in DAC with a 1.65V offset

    DAC_setShadowValue(DACA_BASE, dacouta);
    DAC_setShadowValue(DACB_BASE, dacoutb);
    DAC_setShadowValue(DACC_BASE, dacoutc);


    Interrupt_clearACKGroup(INT_myADCA_1_INTERRUPT_ACK_GROUP);
    ADC_clearInterruptStatus(myADCA_BASE, ADC_INT_NUMBER1);
    GPIO_togglePin(myGPIO0);
} // End of ADC ISR

//
// End of File
//
