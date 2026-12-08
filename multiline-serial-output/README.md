# Multiline serial output

[Repository index](../README.md)

Sends a multiline banner using carriage return and line feed, then switches to character echo.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [Send_multiple_lines_using_uart.mcp](Send_multiple_lines_using_uart.mcp).
- **Firmware** [send_multiple_lines_using_uart.c](send_multiple_lines_using_uart.c).
- **Editable circuit** [Send Multiple Lines Using UART.pdsprj](Send%20Multiple%20Lines%20Using%20UART.pdsprj).
- **Parts identified in the schematic** PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [Send_multiple_lines_using_uart.mcp](Send_multiple_lines_using_uart.mcp) and inspect the selected translation unit, [send_multiple_lines_using_uart.c](send_multiple_lines_using_uart.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.
