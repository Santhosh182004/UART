//Task 4:  UART Echo with LED Transmission Status Indicator

#include <pic.h>

#define _XTAL_FREQ 20000000

// Function declarations
void ser_int();
void tx(unsigned char);
unsigned char rx();

void main()
{
    unsigned char data;

    // UART pin configuration
    TRISC6 = 0;       // RC6/TX as output
    TRISC7 = 1;       // RC7/RX as input

    // LED configuration
    TRISB0 = 0;       // RB0 as output
    RB0 = 0;          // Initially LED OFF

    ser_int();        // Initialize UART communication

    while(1)
    {
        data = rx();  // Receive one character from PC

        tx(data);     // Transmit the same character back to PC
    }
}

// UART initialization function
void ser_int()
{
    TXSTA = 0x24;     // 0010 0100 --->(bit:4)SYNC=1 means Async mode, (bit:6)TX9=0 means 8-bit Transmission, (bit:2)BRGH=1 means High speed baud rate, (bit:5) TXEN=1 Enables Transmitter 

    RCSTA = 0x90;     // 1001 0000 --->(bit 7) SPEN = 1 means Serial port enabled, (bit4) CREN=1 means continuous reception

    SPBRG = 129;      // Approximately 9600 baud for Fosc = 20 MHz
}

// Character transmission with LED indication
void tx(unsigned char a)
{
    while(!TXIF);     // Wait until TXREG becomes empty

    RB0 = 1;          // Turn ON LED before transmission

    TXREG = a;        // Load character into TXREG

    while(!TXIF);     // Wait until TXREG transfers data to TSR

    while(!TRMT);     // Wait until TSR completes transmission

    __delay_ms(100);  // Keep LED ON for 100 ms for visibility

    RB0 = 0;          // Turn OFF LED
}

// Character reception function
unsigned char rx()
{
    while(!RCIF);     // Wait until received data is available

    return RCREG;     // Read received character
}