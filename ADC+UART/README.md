# ADC readings over UART

[Repository index](../README.md)

Samples AN0, combines ADRESH and ADRESL, converts the reading to decimal ASCII, and prints an ADC line with a 500 ms delay between samples.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [ADC_Uart.mcp](ADC_Uart.mcp).
- **Firmware** [ADC_Uart.c](ADC_Uart.c).
- **Editable circuit** [ADC+UART.pdsprj](ADC%2BUART.pdsprj).
- **Parts identified in the schematic** PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `TRISA0`, `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [ADC_Uart.mcp](ADC_Uart.mcp) and inspect the selected translation unit, [ADC_Uart.c](ADC_Uart.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.

## Engineering notes

- The schematic contains a machine-local model path. Rebind any missing model to its installed location in Proteus.
