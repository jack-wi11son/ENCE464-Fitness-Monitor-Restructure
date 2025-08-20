# Utilities

Utilities for working with the **Fitness Monitor**.

## Fitness Monitor Serial Interface

`fitness-monitor-serial.py` provides an interactive **command-line interface** for connecting to and controlling the Fitness Monitor via a USB-UART serial connection.

It uses the built-in [`cmd`](https://docs.python.org/3/library/cmd.html) module to provide a shell-like environment with dedicated commands for each device function.

---

### Requirements
- Python 3.x
- `pyserial` library (`pip install pyserial`)

---

### Running the Console

From a terminal:
```bash
python3 fitness-monitor-serial.py
```

---

### Connecting to the Device

You can either manually open a port:
```
fm> open COM3
```
(or `/dev/ttyACM0` on Linux/Mac)

Or let the console search automatically:
```
fm> connect
```
The script will scan for a Tiva Launchpad with vendor/product ID `VID:PID=1CBE:00FD` and open the connection.

---

### Available Commands

#### Connection & Debugging
| Command             | Description |
|---------------------|-------------|
| `open <port>`       | Open a specific serial port (e.g., `open COM3`) |
| `close`             | Close the serial port |
| `connect`           | Auto-detect and open the Fitness Monitor serial port |
| `sendstr <data>`    | Send raw data to the device without interpretation |
| `sendcmd <cmd>`     | Send an `fm!` command and print JSON status |
| `quit`              | Exit the console |

---

#### Data & Display
| Command          | Description |
|------------------|-------------|
| `get`            | Request device state (steps, distance, units, etc.) |
| `nextscreen`     | Cycle to the next display screen |
| `prevscreen`     | Cycle to the previous display screen |
| `changeunits`    | Toggle between metric and imperial units |

---

#### Device Settings
| Command             | Description |
|---------------------|-------------|
| `setdebugmode on/off` | Enable or disable debug mode |
| `setgoalval <steps>`  | Set a new step goal (integer value) |
| `setgoaladc`          | Set a step goal using the ADC value |
| `resetcounter`        | Reset device counters and statistics |
| `notifygoalcomplete`  | Send a "goal complete" notification |

---

#### Step Count Control
| Command             | Description |
|---------------------|-------------|
| `setstepcount <n>`  | Set the step count directly |
| `incstepcount <n>`  | Increment step count by n |
| `decstepcount <n>`  | Decrement step count by n |

---

### Example Session

```
$ python3 fitness-monitor-serial.py
---- FitnessMonitor console ----
    Enter '?' for help

fm> connect
Opening serial port @ /dev/ttyACM0
9600 baud, 8 bits, N parity, 1 stop bits

fm@/dev/ttyACM0> get
Status: ok
Steps: 123
Distance: 456
Goal: 1000
Step Unit: steps
Distance Unit: m
Screen: main
Mode: running
Milliseconds Since Reset: 7890

fm@/dev/ttyACM0> changeunits
ok
{'status': 'ok'}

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


