# Virtual Terminal greeting and echo

[Repository index](../README.md)

Sends a greeting once after reset, then receives and echoes each terminal character.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [pic_to_pc_using_virtual_terminal.mcp](pic_to_pc_using_virtual_terminal.mcp).
- **Firmware** [Pic_to_PC.c](Pic_to_PC.c).
- **Editable circuit** [PIC to PC using virtual terminal.pdsprj](PIC%20to%20PC%20using%20virtual%20terminal.pdsprj).
- **Parts identified in the schematic** VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [pic_to_pc_using_virtual_terminal.mcp](pic_to_pc_using_virtual_terminal.mcp) and inspect the selected translation unit, [Pic_to_PC.c](Pic_to_PC.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.
