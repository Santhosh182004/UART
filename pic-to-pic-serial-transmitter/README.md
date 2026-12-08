# PIC-to-PIC serial transmitter

[Repository index](../README.md)

Repeatedly sends three fixed messages. Both PIC instances reference the same transmitter HEX in the supplied circuit. A separate receive-and-forward program is needed to demonstrate the complete link.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [pic_to_pic.mcp](pic_to_pic.mcp).
- **Firmware** [pic_to_pic.c](pic_to_pic.c).
- **Editable circuit** [PIC TO PIC Using UART.pdsprj](PIC%20TO%20PIC%20Using%20UART.pdsprj).
- **Parts identified in the schematic** PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [pic_to_pic.mcp](pic_to_pic.mcp) and inspect the selected translation unit, [pic_to_pic.c](pic_to_pic.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.

## Engineering notes

- The text “Communication Successfull” is a fixed transmitter string. It is not a receiver acknowledgement.
