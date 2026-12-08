# UART echo activity indicator

[Repository index](../README.md)

Raises RB0 during transmit, waits until the shift register empties, then holds RB0 high for an additional 100 ms. The indicator pulse therefore exceeds one UART frame.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [uart_with_led.mcp](uart_with_led.mcp).
- **Firmware** [echo.c](echo.c).
- **Editable circuit** [UART Echo with LED Transmission Status Indicator.pdsprj](UART%20Echo%20with%20LED%20Transmission%20Status%20Indicator.pdsprj).
- **Parts identified in the schematic** LED-YELLOW, PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `RB0`, `TRISB0`, `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [uart_with_led.mcp](uart_with_led.mcp) and inspect the selected translation unit, [echo.c](echo.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.
