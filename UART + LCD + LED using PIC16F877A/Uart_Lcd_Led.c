//Task 6:  UART + LCD + LED in PIC16F877A

// Approach 1:
/*  PC Command-Based LED Control – PC ? PIC.
UART-Based LED Control Using PC Commands with LCD Display Using PIC16F877A
- PC sends commands (1 / 0).
- PIC receives data through UART.
- LCD displays the received command and status.
- LED turns ON/OFF based on the received command */

/*
#include <pic.h>

// Macros mapping for control pins rs, rw, en
#define rs RC0
#define rw RC1
#define en RC2

#define _XTAL_FREQ 20000000  // 20MHZ crystal frequency is the operating frequency of PIC16

// Function Declarations
void lcd_init();
void cmd(unsigned char a);
void dat(unsigned char b);
void show(unsigned char *str);
void ser_int();
void tx(unsigned char a);
unsigned char rx();
void txstr(unsigned char* s);


// LCD Initialisation function
void lcd_init()
{
    cmd(0x38);
    cmd(0x0E);
    cmd(0x01);
    cmd(0x06);
    cmd(0x0C);
    cmd(0x80);
}

// Command function(rs=0)
void cmd(unsigned char a)
{
    PORTB = a; // SEND HEX command to PORTB

    rs = 0;   // RS = 0 (Command Register Select)
    rw = 0;   // RW = 0 (Write mode)

    en = 1;    // High to low pulse triggering for lcd to read the data or catch the data
    __delay_ms(2); // 2 ms = 0.002 seconds = 2000 µs
    en = 0;    //  Here LCD  shows the readed data from en=1 to en=0
}

// Data function (rs = 1)
void dat(unsigned char b)
{
    PORTB = b;  // Send Character Data to PORTB

    rs = 1;  // RS = 1 (Data Register Select)
    rw = 0;  // RW = 0 (Write mode)

    en = 1;       // High to low pulse triggering for lcd to read the data or catch the data
    __delay_ms(2);  // 2 ms = 0.002 seconds = 2000 µs
    en = 0;      // Here LCD shows the readed data from en=1 to en=0
}

// String print function (Pointer concept)
void show(unsigned char *str)
{
    int i = 0;

    while(*str!='\0')   // loop runs untill the pointer reaches null end character '\0'
    {
        dat(*str); // Point panra characteraa send panni, pointeraa increment pannum by incremention to the next memory location
        str++;
    }
}

void ser_int()
{
     TXSTA = 0x24;
     RCSTA = 0x90;
     SPBRG = 129;
}

void tx(unsigned char a)
{
   while(!TXIF);
   TXREG = a;
}

unsigned char rx()
{
   while(!RCIF);
   return RCREG;
}

void txstr(unsigned char* s)
{
  while(*s)
  {
     tx(*s++);
  }
}


void main()
{
     unsigned char data;

    TRISB = 0x00;   // PORTB --> Output

    TRISC0 = 0;     // RC0 (RS) --> Output
    TRISC1 = 0;     // RC1 (RW) --> Output
    TRISC2 = 0;     // RC2 (EN) --> Output

    TRISC6 = 0;
    TRISC7 = 1;

    TRISD0 = 0;
    RD0 = 0;

    ser_int();

    lcd_init();   //LCD setup intialisation call

    while(1)   // Infinite loop
    {
        data = rx();   // Receive character from PC Virtual Terminal

        if(data == '1')
        {
            RD0 = 1;

            cmd(0x01);
            cmd(0x80);   // 1st line starting position ku pogum
            show((unsigned char *)"UART ON");

            cmd(0xC0);   // 2nd line starting position ku pogum
            show((unsigned char *)"Received: ");
            dat(data);

            txstr((unsigned char *)"UART Ready\r\n");
            tx(data);
        }

        else if(data == '0')
        {
            RD0 = 0;

            cmd(0x01);
            cmd(0x80);
            show((unsigned char *)"UART OFF");

            cmd(0xC0);
            show((unsigned char *)"Received: ");
            dat(data);

            txstr((unsigned char *)"UART OFF\r\n");
            tx(data);
        }

        else
        {
            cmd(0x01);
            cmd(0x80);
            show((unsigned char *)"Invalid Command");

            cmd(0xC0);
            show((unsigned char *)"Use 1 or 0");

            txstr((unsigned char *)"Invalid Command\r\n");
            tx(data);
        }
    }
} */



// Approach 2:
// UART-Based Automatic Status Transmission with LCD and LED Using PIC16F877A 
// Automatic Status Transmission – PIC ---> PC.

#include <pic.h>

// Macros mapping for control pins rs, rw, en
#define rs RC0
#define rw RC1
#define en RC2

#define _XTAL_FREQ 20000000  // 20MHZ crystal frequency is the operating frequency of PIC16

// Function Declarations
void lcd_init();
void cmd(unsigned char a);
void dat(unsigned char b);
void show(unsigned char *str);
void ser_int();
void tx(unsigned char a);
unsigned char rx();
void txstr(unsigned char* s);


// LCD Initialisation function
void lcd_init()
{
    cmd(0x38);
    cmd(0x0E);
    cmd(0x01); 
    cmd(0x06);
    cmd(0x0C);
    cmd(0x80);
}

// Command function(rs=0)
void cmd(unsigned char a)
{
    PORTB = a; // SEND HEX command to PORTB

    rs = 0;   // RS = 0 (Command Register Select)
    rw = 0;   // RW = 0 (Write mode)

    en = 1;    // High to low pulse triggering for lcd to read the data or catch the data
    __delay_ms(2); // 2 ms = 0.002 seconds = 2000 µs
    en = 0;    //  Here LCD  shows the readed data from en=1 to en=0
}

// Data function (rs = 1)
void dat(unsigned char b)
{
    PORTB = b;  // Send Character Data to PORTB

    rs = 1;  // RS = 1 (Data Register Select)
    rw = 0;  // RW = 0 (Write mode)

    en = 1;       // High to low pulse triggering for lcd to read the data or catch the data
    __delay_ms(2);  // 2 ms = 0.002 seconds = 2000 µs
    en = 0;      // Here LCD shows the readed data from en=1 to en=0
}

// String print function (Pointer concept)
void show(unsigned char *str)
{
    int i = 0;

    while(*str!='\0')   // loop runs untill the pointer reaches null end character '\0'
    {
        dat(*str); // Point panra characteraa send panni, pointeraa increment pannum by incremention to the next memory location
        str++;
    }
}

void ser_int()
{
     TXSTA = 0x24;
     RCSTA = 0x90;
     SPBRG = 129;
}

void tx(unsigned char a)
{
   while(!TXIF);
   TXREG = a;
}

unsigned char rx()
{
   while(!RCIF);
   return RCREG;
}

void txstr(unsigned char* s)
{
  while(*s)
  {
     tx(*s++);
  }
}


void main()
{
    TRISB = 0x00;   // PORTB --> Output

    TRISC0 = 0;     // RC0 (RS) --> Output
    TRISC1 = 0;     // RC1 (RW) --> Output
    TRISC2 = 0;     // RC2 (EN) --> Output

    TRISC6 = 0;
    TRISC7 = 1;

    TRISD0 = 0;
    RD0 = 0;

    ser_int();

    lcd_init();   //LCD setup intialisation call

    while(1)   // Infinite loop
    {
        RD0 = 1;

        cmd(0x01);
        cmd(0x80);
        show((unsigned char *)"UART ON, LED ON");

        txstr((unsigned char *)"UART ON\r\n");

        __delay_ms(500);

        RD0 = 0;

        cmd(0x01);
        cmd(0x80);
        show((unsigned char *)"UART OFF,LED OFF");

        txstr((unsigned char *)"UART OFF\r\n");

        __delay_ms(500);
    }
} 
























