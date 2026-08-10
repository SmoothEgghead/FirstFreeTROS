# FreeRTOS Data Logger
## What Does It Do?
Logs data from the on-board temperature sensor every 10 seconds. On-board LED flashes when data is read and sent to terminal over UART. When data is not being read, 
board sleeps until it is time to log data again.

## Hardware
All functionality is done on an STM32 Nucleo-L476RG board. Future iterations are planned to log from a thermistor onto an SD card.

## Flash & Build
Main data logger app is meant to be ran from bootloader. Flash the bootloader and the FirstFreeRTOS project on the same chip. When the chip resets, 
the bootloader will check that the app address is valid. Once validity is confirmed, the bootloader will jump to the data logger. Holding the on-board user button
will keep the chip in the bootloader.

## Design Notes
- Data Logger is event-driven to save power by limiting the number of active clocks and timers
- Each task updates the watchdog when it runs at each data logging event (10s). Watchdog timeout occurs at around 32s, which will reset the chip if any task hangs.
- Peripherals are deactivated and reactivated by hand when STOP2 functionality is used.

## Memory Table 
```c
0x08000000  bootloader   32 KB
0x08008000  application  992 KB
```
