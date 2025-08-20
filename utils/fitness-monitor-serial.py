#!/usr/bin/env python3

# A simple serial command interface to the Fitness Monitor.
# Establishes serial connections and provides some basic send/receive
# functionality. Can (and should) be extended with handling of
# more specific Fitness Monitor commands and responses.
#
# - Fitness Monitor commands are newline-terminated byte strings that
#   begin with the character sequence "fm!"
# - Fitness Monitor responses are newline-terminated byte strings 
#   containing JSON objects

# See https://docs.python.org/dev/library/cmd.html 

VERSION = "1.0.0"

import sys
import cmd
import serial
from serial.tools import list_ports
import time
import json


class FitnessMonitorConsole(cmd.Cmd):
    intro = "---- FitnessMonitor console ----\n    Enter '?' for help\n"
    BASE_PROMPT = 'fm'
    END_PROMPT = '> '
    BAUD = 9600
    BYTESIZE = 8
    PARITY = 'N'
    STOPBITS = serial.STOPBITS_ONE
    prompt = BASE_PROMPT + END_PROMPT
    monitor_usb = None

    # Commands --------------------------------------------

    def do_open(self, arg):
        """Open a connection to a serial port (example: 'open COM3')"""
        self.open(arg)

    def do_close(self, arg):
        """Close the currently connected serial port"""
        self.close()

    def do_connect(self, arg):
        """Attempt to find a Fitness Monitor serial port and open it"""
        # Assume that we're looking for a Tiva Launchpad and search for
        # the matching USB vendor and product ID
        launchpad = next(list_ports.grep('VID:PID=1CBE:00FD'), None)
        if launchpad:
            self.close()
            self.open(launchpad.device)
        else:
            print("*** Could not find a Fitness Monitor port")

    def do_sendstr(self, arg):
        """
        Send a raw string to a connected Fitness Monitor and 
        print the response (example: 'sendstr foo'). Sends only 
        the bytes provided as an argument, and makes no attempt to 
        interpret the response, so could be helpful for debugging. 
        """
        try:
            self.send(arg)
            time.sleep(0.05)
            print(self.receive_string())
        except ConnectionError:
            print("*** Not connected")

    def do_sendcmd(self, arg):
        """
        Send a 'fm!' command to a connected Fitness Monitor and evaluate 
        the response. The response is expected to be interpretable as
        JSON, and should contain a "status" field: '{"status": "ok"}' 
        """
        def handle_response1(response):
            print(response['status'])
            print(response)
        self.send_command(arg, handle_response1)          

    def do_get(self, arg):
        """
        Send a "get data" message to a connected Fitness Monitor 
        and print the response. The expected response is a JSON
        object with fields for the current steps, goal, and other
        Fitness Monitor state:
        '{"status": "ok", "steps": 123, "goal": 1000}'
        """
        def handle_data(data):
            if data.get('status') == "ok":
                print(f"Status: {data['status']}")
                print(f"Steps: {data['steps']}")
                print(f"Distance: {data['dist']}")
                print(f"Goal: {data['goal']}")
                print(f"Step Unit: {data['stepUnit']}")
                print(f"Distance Unit: {data['distUnit']}")
                print(f"Screen: {data['screen']}")
                print(f"Mode: {data['mode']}")
                print(f"Milliseconds Since Reset: {data['msSinceReset']}")

        self.send_command("get", handle_data)

    def do_nextscreen(self, arg):
        """Tell the device to go to the next screen"""
        self.send_command("CMD_NEXT_SCREEN", self.handle_response)

    def do_prevscreen(self, arg):
        """Tell the device to go to the previous screen"""
        self.send_command("CMD_PREV_SCREEN", self.handle_response)

    def do_changeunits(self, arg):
        """Toggle between metric/imperial units"""
        self.send_command("CMD_CHANGE_UNITS", self.handle_response)

    def do_setdebugmode(self, arg):
        """Enable or disable debug mode (example: 'setdebugmode on' or 'off')"""
        mode = arg.strip().lower()
        if mode == "on":
            self.send_command(f"CMD_SET_DEBUG_MODE!1", self.handle_response)
        elif mode == "off":
            self.send_command(f"CMD_SET_DEBUG_MODE!0", self.handle_response)
        else:
            print("*** Invalid usage, must be 'on' or 'off'")

    def do_setgoalval(self, arg):
        """Set a new step goal (example: 'setgoal_val 5000')"""
        try:
            value = int(arg.strip())
            self.send_command(f"CMD_SET_STEP_GOAL_VAL!{value}", self.handle_response)
        except ValueError:
            print("*** Invalid number, usage: setgoal_val 5000")

    def do_setgoaladc(self, arg):
        """Set a new step goal using ADC value (example: 'setgoal_adc 1023')"""
        self.send_command(f"CMD_SET_STEP_GOAL_ADC", self.handle_response)

    def do_resetcounter(self, arg):
        """Reset device state/data"""
        self.send_command("CMD_RESET_COUNTER", self.handle_response)

    def do_notifygoalcomplete(self, arg):
        """Notify user that the goal is completed"""
        self.send_command("CMD_NOTIFY_GOAL_COMPLETE", self.handle_response)

    def do_setstepcount(self, arg):
        """Directly set the step count (example: 'setstepcount 1500')"""
        try:
            value = int(arg.strip())
            self.send_command(f"CMD_SET_STEP_COUNT!{value}", self.handle_response)
        except ValueError:
            print("*** Invalid number, usage: setstepcount 1500")

    def do_incstepcount(self, arg):
        """Increment step count"""
        self.send_command("CMD_INC_STEP_COUNT", self.handle_response)

    def do_decstepcount(self, arg):
        """Decrement step count"""
        self.send_command("CMD_DEC_STEP_COUNT", self.handle_response)

    def do_demo(self, arg):
        """Run all available commands in sequence with a short delay between"""
        import time

        delay = 1  # seconds between commands

        self.do_get("")
        time.sleep(delay)

        self.do_nextscreen("")
        time.sleep(delay)

        self.do_nextscreen("")
        time.sleep(delay)

        self.do_nextscreen("")
        time.sleep(delay)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_changeunits("")
        time.sleep(delay)

        self.do_changeunits("")
        time.sleep(delay)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_changeunits("")
        time.sleep(delay)

        self.do_changeunits("")
        time.sleep(delay)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_setgoalval("5000")
        time.sleep(delay)

        self.do_setgoaladc("")
        time.sleep(delay)

        self.do_resetcounter("")
        time.sleep(delay * 3)

        self.do_notifygoalcomplete("")
        time.sleep(delay * 3)

        self.do_prevscreen("")
        time.sleep(delay)

        self.do_setstepcount("100")
        time.sleep(delay)

        self.do_incstepcount("100")
        time.sleep(delay)

        self.do_decstepcount("10")
        time.sleep(delay)

        print("Finished running all commands.")

    def do_quit(self, arg):
        """Exit the console"""
        self.close()
        return True

    # Non-command functions --------------------------------------------

    def handle_response(self, response):
        print("Status:", response['status'])
        #print(response) # Print the whole JSON

    def open(self, arg):
        """Open a serial port"""
        print(f"Opening serial port @ {arg}")
        print(f"{self.BAUD} baud, {self.BYTESIZE} bits, "
              f"{self.PARITY} parity, {self.STOPBITS} stop bits\n")
        if arg is not None:
            try:
                self.close()
                self.monitor_usb = serial.Serial(port=arg,
                                                 baudrate=self.BAUD,
                                                 bytesize=self.BYTESIZE,
                                                 parity=self.PARITY,
                                                 stopbits=self.STOPBITS)
                self.prompt = f"{self.BASE_PROMPT}@{arg}{self.END_PROMPT}"
            except serial.SerialException as exc:
                self.close()
                print(f"*** Failed to open '{arg}'")
                print(f"    serial.SerialException: {exc})")


    def send_command(self, cmd, callback=None):
        """
        Send a 'fm!' command to a connected Fitness Monitor. The parsed
        JSON response is passed to the callback function for further processing.
        """
        try:
            self.send(f"fm!{cmd}")
            time.sleep(0.05)
            response = self.receive_json()
            if callback is not None:
                callback(response)
        except KeyError as exc:
            print(f"*** Missing field: {exc}")            
        except ConnectionError:
            print("*** Not connected") 


    def send(self, message):
        """Send a newline-terminated message to a connected Fitness Monitor"""
        if self.monitor_usb:
            self.monitor_usb.write(f"{message}\n".encode())
            self.monitor_usb.flush()
        else:
            raise ConnectionError

    def receive_string(self):
        """Get a response from a connected Fitness Monitor"""
        if self.monitor_usb:
            response = self.monitor_usb.readline().strip()
            return response.decode()
        else:
            raise ConnectionError

    def receive_json(self):
        """Get and decode a JSON response from a connected Fitness Monitor"""
        try:
            string = self.receive_string()
            return json.loads(string)
        except json.decoder.JSONDecodeError as exc:
            print(f"*** Could not decode to JSON: '{string}' ({exc})")
            return {}

    def close(self):
         if self.monitor_usb:
            self.monitor_usb.flush()
            self.monitor_usb.close()
            self.monitor_usb = None
            self.prompt = self.BASE_PROMPT + self.END_PROMPT

def main():
    """Execute a minimal command interface"""
    exit_status = None
    fmc = FitnessMonitorConsole()
    try:
        fmc.cmdloop()
    except KeyboardInterrupt:
        exit_status = "Exiting on KeyboardInterrupt"
    except Exception as exc:
        exit_status = f"Exception: {repr(exc)}"
    finally:
        print("\n")
        fmc.close()
    return exit_status

if __name__ == "__main__":
    sys.exit(main())
