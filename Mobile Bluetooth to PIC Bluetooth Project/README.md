# Bluetooth serial echo

[Repository index](../README.md)

Polls the PIC USART, echoes received bytes, and toggles CREN to recover from receiver overrun. The phone and serial bridge supply the Bluetooth side.

## Firmware and circuit

- **Target and tools** PIC16F877A, legacy MPLAB project and HI-TECH PIC C with Proteus 8.
- **IDE project** [Mobile_bluetooth_to_pic_bluetooth.mcp](Mobile_bluetooth_to_pic_bluetooth.mcp).
- **Firmware** [Mobile_bluetooth_to_pic_blue_tooth.c](Mobile_bluetooth_to_pic_blue_tooth.c).
- **Editable circuit** [Mobile Bluetooth to PIC Bluetooth Project.pdsprj](Mobile%20Bluetooth%20to%20PIC%20Bluetooth%20Project.pdsprj).
- **Parts identified in the schematic** BLUETOOTH HC-05, PIC16F877A, VIRTUAL TERMINAL.

| Firmware signal | MCU pin or port |
| --- | --- |
| `UART transmit` | `RC6/TX` |
| `UART receive pin` | `RC7/RX` |

I/O references in the selected source include `TRISC6`, `TRISC7`.

## Reproducing the exercise

Open [Mobile_bluetooth_to_pic_bluetooth.mcp](Mobile_bluetooth_to_pic_bluetooth.mcp) and inspect the selected translation unit, [Mobile_bluetooth_to_pic_blue_tooth.c](Mobile_bluetooth_to_pic_blue_tooth.c). Build the HEX locally, open the linked Proteus circuit and select the rebuilt HEX in the MCU’s Program File field. Use 9600 baud, 8 data bits, no parity and one stop bit on the serial terminal. The behaviour described above comes from source inspection. This review did not rerun the circuit or test a physical board.

## Engineering notes

- Author-reported simulation: text entered in an Android serial terminal appeared in the Proteus Virtual Terminal through a Windows COM bridge. The uploads contain no recorded output for this task.
