
# Day 2: UART Serial Communication

## What is UART?
UART stands for Universal Asynchronous Receiver/Transmitter.
It is used for serial communication between devices.

## UART Signals
- TX: Transmit data
- RX: Receive data
- GND: Common ground

## Baud Rate
Baud rate is the communication speed.
Both devices must use the same baud rate.

## Start and Stop Bits
- Start bit indicates the beginning of a frame.
- Stop bit indicates the end of a frame.

## Task 1
Printed a counter every second using millis().

## Task 2
Implemented serial commands:
- led_on
- led_off
- status

## Baud Rate Experiment
Changing the baud rate on only one side causes
unreadable or corrupted serial output.
