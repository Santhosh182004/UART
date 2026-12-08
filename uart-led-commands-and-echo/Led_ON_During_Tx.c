// Task 3: LED ON During TX

// Approach 1:
/*#include <pic.h>

#define _XTAL_FREQ 20000000

#define LED1 RB0
#define LED2 RB1

void main()
{
    unsigned char data;

   
    TRISB = 0x00;  // Setting all pins from Port B as output 
    PORTB = 0x00;  // Setting all the pins from Port B as Low Initially off state where LED1 and LED 2 connected

    TRISC6 = 0;  // RC6/TX Pin as Transmitter pin of UART Operation of pic16F877A
    TRISC7 = 1;  // RC7/RX Pin as Transmitter pin of UART Operation of pic16F877A

   
    SPBRG = 129;
    TXSTA = 0x24;// 0010 0100, Here (bit-6):TXEN=1 which enables the Transmitter, (bit-4):SYNC=0 which mades the USART to run in UART Asynchronous mode, (bit-2):BRGH=1 means High Speed mode
    RCSTA = 0x90;// 1001 0000, Here(bit-7):SPEN=1 means it enables serial port(RC6/TX,RC7/RX PINS), Here(bit-4):CREN=1 means it enables the Continous Reception mode

    while(1)
    {
        if(RCIF == 1)
        {
            data = RCREG;

           while(!TXIF);    // Wait until TXREG is ready
            TXREG = data;    // Send the received character back to PC  

            if(data == '1')
            {
                LED1 = 1;
                LED2 = 0;
            }

            else if(data == '2')
            {
                LED1 = 0;
                LED2 = 1;
            }

            else if(data == '0')
            {
                LED1 = 0;
                LED2 = 0;
            }
        }
    }
} */


// Approach 2:
// Here actually the data from PC ---> transferred to PIC then pic readed that data and again with the help of tx(data) transmitting function with received data and sends again to PC to show in virtual terminal for echoing 
#include <pic.h>

#define _XTAL_FREQ 20000000

// Macros Mapping for LED1 and LED2
#define LED1 RB0
#define LED2 RB1

void tx(unsigned char a);  // Function Declaration for Transmits One Character

void main()
{
    unsigned char data;

   
    TRISB = 0x00;  // Setting all pins from Port B as output 
    PORTB = 0x00;  // Setting all the pins from Port B as Low Initially off state where LED1 and LED 2 connected

    TRISC6 = 0;  // RC6/TX Pin as Transmitter pin of UART Operation of pic16F877A
    TRISC7 = 1;  // RC7/RX Pin as Receiver pin of UART Operation of pic16F877A

   
    SPBRG = 129;
    TXSTA = 0x24;// 0010 0100, Here (bit-5):TXEN=1 which enables the Transmitter, (bit-4):SYNC=0 which mades the USART to run in UART Asynchronous mode, (bit-2):BRGH=1 means High Speed mode
    RCSTA = 0x90;// 1001 0000, Here(bit-7):SPEN=1 means it enables serial port(RC6/TX,RC7/RX PINS), Here(bit-4):CREN=1 means it enables the Continous Reception mode

    while(1)
    {
        if(RCIF == 1)
        {
            data = RCREG;

            tx(data);   // Transmitting the Character

            if(data == '1')
            {
                LED1 = 1;
                LED2 = 0;
            }

            else if(data == '2')
            {
                LED1 = 0;
                LED2 = 1;
            }

            else if(data == '0')
            {
                LED1 = 0;
                LED2 = 0;
            }
        }
    }
}

void tx(unsigned char a)
   {
     while(!TXIF);    // Wait until TXREG is ready
     TXREG = a;    // Send the received character back to PC  
   }