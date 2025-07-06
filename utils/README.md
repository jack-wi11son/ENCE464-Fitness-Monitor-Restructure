# Utilities

Utilities for working with the Fitness Monitor.

## Fitness Monitor Serial interface

`fitness-monitor-serial.py` provides a simple command-line interface
for interacting with the Fitness Monitor through a USB-UART interface.

- Requires the `pyserial` library to be installed if not already available
- Run from the command line using `python3 fitness-monitor-serial.py`
  (or `python fitness-monitor-serial.py`)
- Type `?` or `help` at the prompt to get general help 

An example session:

```
python3 fitness-monitor-serial.py
---- FitnessMonitor console ----
    Enter '?' for help

fm> ?

Documented commands (type help <topic>):
========================================
close  connect  getdata  help  open  quit  sendcmd  sendstr

fm> connect
Opening serial port @ /dev/ttyACM0
9600 baud, 8 bits, N parity, 1 stop bits

fm@/dev/ttyACM0> sendstr foo
{'status': 'error'}

fm@/dev/ttyACM0> quit
```
