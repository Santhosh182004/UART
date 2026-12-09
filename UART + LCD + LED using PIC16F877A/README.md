# Automatic UART LCD and LED status

[Repository index](../README.md)

Drives RD0 high and low, writes the matching state to the LCD and transmits an ON or OFF line. The loop runs without terminal input.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [Uart_Lcd_Led.mcp](Uart_Lcd_Led.mcp).
- **Firmware** [Uart_Lcd_Led.c](Uart_Lcd_Led.c).
- **Editable circuit** [UART + LCD + LED using PIC16F877A.pdsprj](UART%20%2B%20LCD%20%2B%20LED%20using%20PIC16F877A.pdsprj).
- **Parts identified in the schematic** LED-GREEN, LM016L, PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `rs` | `RC0` |
| `rw` | `RC1` |
| `en` | `RC2` |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `PORTB`, `RC0`, `RC1`, `RC2`, `RD0`, `TRISB`, `TRISC0`, `TRISC1`, `TRISC2`, `TRISC6`, `TRISC7`, `TRISD0`.

## Reproducing the exercise

Open [Uart_Lcd_Led.mcp](Uart_Lcd_Led.mcp) and inspect the selected translation unit, [Uart_Lcd_Led.c](Uart_Lcd_Led.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.
