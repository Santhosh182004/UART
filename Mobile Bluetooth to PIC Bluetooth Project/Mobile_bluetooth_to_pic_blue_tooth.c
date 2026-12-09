
#include <pic.h>

__CONFIG(HS & WDTDIS & PWRTEN & BOREN & LVPDIS);

#define _XTAL_FREQ 20000000UL

void ser_int(void);
void tx(unsigned char);



void main(void)
{
    unsigned char data;

    TRISC6 = 0;       // RC6/TX as output
    TRISC7 = 1;       // RC7/RX as input

    ser_int();

    while(1)
    {
        if(OERR)
        {
            CREN = 0;
            CREN = 1;
        }

        if(RCIF)
        {
            data = RCREG;   // Receive data from HC-05

            tx(data);       // Display received data in Virtual Terminal
        }
    }
}

void ser_int(void)
{
    TXSTA = 0x24;      // Async mode, BRGH=1, TX enable
    RCSTA = 0x90;      // Serial port enable, continuous receive
    SPBRG = 129;       // Approximately 9600 baud at 20 MHz
}

void tx(unsigned char data)
{
    while(!TXIF);
    TXREG = data;
    while(!TRMT);
}
