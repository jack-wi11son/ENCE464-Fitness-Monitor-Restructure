# Utilities

Utilities for working with the Fitness Monitor.

## Fitness Monitor Serial interface

`fitness-monitor-serial.py` provides a simple command-line interface
for interacting with the Fitness Monitor through a USB-UART interface.

- Requires the `pyserial` library to be installed if not already available (see
  below).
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

### Installing dependencies

There are a few options for installing the `pyserial` dependency:

#### Method 1: using a virtualenv

##### VS Code

1. Install the Python VS Code extension.
2. From the command palette, run `Python: Create Environment...` to create a
   virtualenv (`Venv` option).
3. Open a terminal in VS Code; the virtualenv will be automatically activated.
4. Run the following command to install `pyserial`:
   ```bash
   py -m pip install pyserial
   ```
5. Run the serial monitor script:
   ```bash
   py fitness-monitor-serial.py
   ```

> [!tip] Linux and macOS users
> Replace `py` with `python3`.

##### Command line

On Linux and macOS, to create the virtualenv:

```bash
python3 -m venv .venv
.venv/bin/python3 -m pip install pyserial
```

Then to run the script:

```bash
.venv/bin/python3 fitness-monitor-serial.py
```

On Windows, to create the virtualenv:

```cmd
py -m venv .venv
.venv\Scripts\python.exe -m pip install pyserial
```

Then to run the script:

```cmd
.venv\Scripts\python.exe fitness-monitor-serial.py
```

#### Method 2: using a package manager

If you install the [uv](https://docs.astral.sh/uv/) Python package manager,
you can run the script directly without having to manually create a virtualenv:

```bash
uv run --with pyserial fitness-monitor-serial.py
```

#### Method 3: installing globally

On Debian (and derived distros like Ubuntu), `pyserial` can be installed via
the package manager:

```bash
sudo apt-get install python3-serial
```

Alternatively, you can install the package into the user site-packages directory
using `pip`.

```bash
pip install --user pyserial
```

> [!Warning]
> This risks breaking your Python installation. However, since `pyserial`
> doesn't have any dependencies, it should be okay.

On Linux and macOS, you may get an error message `This environment is externally
managed`. You can try re-running the above command with the
`--break-system-packages` flag, or, to be completely safe, use one of the other
methods.
