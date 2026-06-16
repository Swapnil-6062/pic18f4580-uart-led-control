#include <p18f4580.h>
#define led PORTBbits.RB2
#pragma config MCLRE = OFF

void delay(void);

void main(){
  int a;
  int b;

    TRISCbits.RC6 = 0;   // TX pin
    TRISCbits.RC7 = 1;   // RX pin
    TRISBbits.RB2 = 0;   // LED pin

    TXSTA = 0x24;        // TX enable
    RCSTA = 0x90;        // Serial port + RX enable
    SPBRG = 129;        // Baud rate 9600 (8 MHz)

    while(1)
    {
        if(PIR1bits.RCIF == 1)   // If a byte is received
        {
            a = RCREG;          // Read received byte

            switch(a)
            {
                case '1':        // if user sends 1
                    led = 1;     // LED ON
                    break;

                case '0':        // if user sends 0
                    led = 0;     // LED OFF
                    break;

               
            }
        }
    }
}

void delay(void)
{
    int i, j;
    for(i=0;i<300;i++){
        for(j=0;j<400;j++);
    }
}
