# ENCE464 FreeRTOS demos

Small FreeRTOS demo programs to run on the
[Texas Instruments TM4C123G LaunchPad Evaluation Kit](https://www.ti.com/tool/EK-TM4C123GXL).
Several of the demo programs are adapted from
[Harry Mander's FreeRTOS Tiva Demo](https://eng-git.canterbury.ac.nz/hma199/tivaware-freertos),
which in turn built on previous work by [Ben Mitchell](https://eng-git.canterbury.ac.nz/bmi32/464_freertos_makefile).

For tips on debugging and fixing common issues, including some common FreeRTOS
errors, see the [FAQ](docs/faq.md).

## Demo apps

* `blinky-no-rtos`: basic bare-metal blinking LED for the LaunchPad
* `blinky`: the classic blinking LED implemented using FreeRTOS features
* `messaging`: using queues, message-buffers, OLED, and USB serial-receive with FreeRTOS
* `pulse-timer`: measures the time of a high pulse on PC4 (a FreeRTOS task) and prints to the UART (a separate FreeRTOS task)
* `pwm-oled`: shows use of buttons, OLED display, and PWM outputs with FreeRTOS
* `synchronized-adt`: creating an Abstract Data Type with built-in synchronization for concurrency control
* `timer-interrupts`: using timer interrupts with FreeRTOS
* `usb-serial`: using the USB serial output with FreeRTOS

## 🌐 Additional resources

* FreeRTOS
  * [FreeRTOS Book: Mastering the FreeRTOS Real Time Kernel - A Hands On Tutorial Guide](https://www.freertos.org/Documentation/RTOS_book.html)
  * [FreeRTOS Frequently Asked Questions](https://www.freertos.org/Why-FreeRTOS/FAQs)
  * [FreeRTOS API Reference](https://www.freertos.org/Documentation/02-Kernel/04-API-references/01-Task-creation/00-TaskHandle)
* Tiva LaunchPad
  * [Tiva TM4C123GH6PM datasheet (PDF)](https://www.ti.com/lit/ds/symlink/tm4c123gh6pm.pdf)
  * [Tiva LaunchPad manual (PDF)](https://www.ti.com/lit/ug/spmu296/spmu296.pdf)
  * [Orbit BoosterPack manual (PDF)](https://digilent.com/reference/_media/orbit_boosterpack/orbit_boosterpack_rm.pdf)
  * [TivaWare API documentation (PDF)](https://www.ti.com/lit/ug/spmu298e/spmu298e.pdf)

