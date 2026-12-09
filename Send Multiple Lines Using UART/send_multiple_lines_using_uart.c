// Task 2: Send Multiple Lines Using UART

#include <pic.h>  

// Function declarations
void ser_int();                  // Initializes USART communication
void tx(unsigned char);          // Transmits one character
unsigned char rx();              // Receives one character
void txstr(unsigned char *);     // Transmits a complete string to show in virtual terminal

void main()
{
    TRISC6 = 0;   // Configure RC6/TX pin as output for data transmission
    TRISC7 = 1;   // Configure RC7/RX pin as input for data reception

    ser_int();    // Initialize USART settings

    // Passing the Text argument in this function calling which gets showed in virtual terminal
    txstr("Welcome to PIC16F877A UART\r\nUART Multiple Lines TX\r\nBaud Rate: 9600\r\nTransmission Completed!");   
    // Here \n --> Line Feed – moves cursor to next line
    // Here \r --> Carriage Return – moves cursor to beginning of current line


    while(1)      // Infinite loop for continuous communication
    {
        tx(rx()); // Receive one character and transmit the same character back
    }
}

// Function for Initializing USART communication
void ser_int()    
{
    TXSTA = 0x24;       // 0010 0100---> 5th bit=1(Enable transmitter),bit4=0 enables asynchronous mode usart communication, (6th bit=0) so 8-bit transmission, bit-2 = 1 so high-speed baud rate

    RCSTA = 0X90;   // 1001 0000 , Here bit7=1 ---> Enable serial port and bit4=1---> Enables continuous 8-bit reception
   // In Hexadecimal form  optional:
    // RCSTA = 1001 0000; // Enable serial port and continuous 8-bit reception


    SPBRG = 129;         // Set baud rate to 9600 for Fosc = 20 MHz, BRGH = 1(We can use asynchronous high-speed mode (BRGH=1))
  
  // optional //  SPBRG = 17;         // Set baud rate to 9600 for Fosc = 11.0592 MHz, BRGH = 0

    // Optional flag line 
    TXIF = RCIF = 0;    // Attempt to clear TX and RX interrupt flags (not required; hardware manages these flags)
}

// Function for Transmitting one character
void tx(unsigned char a)
{
    while(!TXIF);  // Wait until TXREG is ready
    TXREG = a;     // Load character for transmission
}

// Function for Receiving one character with return type function because here the the characters received in RCREG register gets showed in the virtual terminal by returning the each character from the RCREG Register
unsigned char rx()
{
    while(!RCIF);  // Wait until received data is available
    return RCREG;  // Read received character
}
 

// Function for Transmitting a complete string
void txstr(unsigned char *s)
{
    while(*s)           // Continue until the null terminator is reached
    {
        tx(*s++);       // Transmit the current character and move the pointer to the next character
    }
}
