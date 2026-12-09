//Task 5: ADC+ UART (Transmitting the sensor value to the PC Virtual Terminal via UART)

#include <pic.h>

#define _XTAL_FREQ 20000000

void ser_int(void);
void tx(unsigned char a);
void txstr(const unsigned char *s);
unsigned int read_adc_an0(void);
void tx_adc_decimal(unsigned int val);

void main()
{
    unsigned int adc_val;

    TRISA0 = 1;     // RA0 / AN0 as analog input (sensor connected here)
    TRISC6 = 0;     // RC6 / TX as output
    TRISC7 = 1;     // RC7 / RX as input

    // ADC configuration (Right justified, AN0 analog, Fosc/32 clock)
    ADCON1 = 0x80;  // 1000 0000 -> ADFM=1 (right justified), AN0-AN7 analog
    ADCON0 = 0x81;  // 1000 0001 -> ADCS1:0=10 (Fosc/32 for 20 MHz), CHS=000 (AN0), ADON=1

    ser_int();      // Initialize UART at 9600 baud (20 MHz, BRGH=1)

    txstr((const unsigned char *)"ADC + UART Ready\r\n");

   while(1)
    {
        adc_val = read_adc_an0();       // Read 10-bit ADC value (0 to 1023)
        txstr((const unsigned char *)"ADC: ");
        tx_adc_decimal(adc_val);        // Send digits as ASCII characters
        txstr((const unsigned char *)"\r\n");
        __delay_ms(500);                // Small delay so terminal stays readable
   }
}

void ser_int(void)
{
    TXSTA = 0x24;   // 0010 0100 -> TXEN=1, SYNC=0 (Async), BRGH=1 (High speed)
    RCSTA = 0x90;   // 1001 0000 -> SPEN=1 (Serial port ON), CREN=1 (Continuous RX)
    SPBRG = 129;    // 9600 baud for 20 MHz with BRGH=1
}

void tx(unsigned char a)
{
    while(!TXIF);   // Wait until TXREG is empty (TXIF becomes 1)
    TXREG = a;      // Transmit character
}

// Function txstr() is a string transmission function. It transmits a string character by character using the tx() function.
void txstr(const unsigned char *s)
{
    while(*s)
    {
        tx(*s++);
    }
}

unsigned int read_adc_an0(void)
{
    ADCON0 = 0x81;      // Ensure AN0 selected and ADC ON
    __delay_us(20);     // Acquisition time for sampling capacitor
    ADGO = 1;           // Start ADC conversion
    while(ADGO);        // Wait until conversion finishes (ADGO becomes 0)
    return ((unsigned int)ADRESH << 8) | ADRESL;  // 10-bit right-justified result
}

 void tx_adc_decimal(unsigned int val)
{
    // Extracts each digit from 0..1023 and converts to ASCII using   +'0' (48) and here '0' characters ascii value is 48 
    tx((val / 1000) + '0');
    tx(((val / 100) % 10) + '0');
    tx(((val / 10) % 10) + '0');
    tx((val % 10) + '0');
}