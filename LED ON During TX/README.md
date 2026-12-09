# UART LED commands and echo

[Repository index](../README.md)

Echoes incoming bytes. ASCII 1 selects RB0, 2 selects RB1, and 0 clears both outputs. Other bytes leave the outputs unchanged.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [Led_On_During_Tx.mcp](Led_On_During_Tx.mcp).
- **Firmware** [Led_ON_During_Tx.c](Led_ON_During_Tx.c).
- **Editable circuit** [LED ON During TX.pdsprj](LED%20ON%20During%20TX.pdsprj).
- **Parts identified in the schematic** LED-BLUE, LED-GREEN(, PIC16F877Ap, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `LED1` | `RB0` |
| `LED2` | `RB1` |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `PORTB`, `RB0`, `RB1`, `TRISB`, `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [Led_On_During_Tx.mcp](Led_On_During_Tx.mcp) and inspect the selected translation unit, [Led_ON_During_Tx.c](Led_ON_During_Tx.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.
