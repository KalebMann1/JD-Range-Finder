#include <msp430G2553.h>

#include "stdio.h"

#include "Junior_Design Header.h"



void main(void) {

    Init_HW();       //SET MSTR CLK, STOP WDT, INITIALIZE A TIMER, GPIO, CONFIGURE I2C, INITIALIZE ADC

    LCD_Initialize();  //LCD_Initialize();



    static unsigned int ADC_Result; // The variable returned by the ADC is defines

    static unsigned int d1;

    int d_1, d_10;



    P1OUT |= BIT0;   // Turn on the LED on Port P1.0

    P1OUT |= BIT1;   // Turn on the LED on Port P1.1



    // Store message in a character array

    char Data[] ="Junior Design "; // Message to display

    LCD_CLRscreen(); // Clear screen

    LCD_String(Data);



    char Data2[] = "                                  "; // Reserve an array of 32 characters for numbers



while(1) {

    P1OUT ^= BIT0;   // toggle P1.0 LED on and off

    Delay_Timer(DELAYT_500ms); // Delay for LED



    LCD_CLRscreen(); // Clear screen

    LCD_String(Data);

    Delay_Timer(DELAYT_100ms); // Delay for LCD message



    ADC_Result = ADC_Read();    // Go read the potentiometer

    Duty = (int)((float)ADC_Result/(float)10.23);     // go scale the duty cycle between 0 and 1023/103 = 99%



    Ultrasonic_Trigger();   // Start and trigger an ultrasonic sensor read

    Delay_Timer(DELAYT_500ms);  // need to wait at least 60 msec



    d1= Ultrasonic_Echo_Read(); // go read the ultrasonic sensor

    d_1 = (int)((float)d1*0.066929); //this line converts the 10 usec counts to inches and gives the integer part in d_1

    d_10 = (int)((float)d1*0.66929)- d_1*10; // multiplying by 0.66929 give 10 time the result, the units are the first fractional digit

                                             // subtracting 10 x the integer result (d_1) extracts out the first fractional digit

    LCD_Cursor_Postion(0x40);       // Let’s move the cursor to the second line

    LCD_Cursor_On_No_Blink();       // Set the LCD cursor to no blink



    sprintf(Data2,"%dmm %d.%din %d%%",(int)((float)d1*3.4/2.0),d_1,d_10,Duty);



    LCD_String(Data2);

    Delay_Timer(DELAYT_500ms);  // need to wait at least 60 msec



    }

}
