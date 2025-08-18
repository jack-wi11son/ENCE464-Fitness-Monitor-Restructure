This guide walks you through two different aspects of the toolchain setup:

1. Setting up _Visual Studio Code_ (or an alternative) so that you have a convenient
   way to edit and manage the project source code.
2. Installing the tools needed to compile the source code, manage the build, and 
   get code onto the target hardware. The steps required for this vary depending
   on the operating system you're using.

[[_TOC_]]

# Visual Studio Code

This project is set up to work with Microsoft's _Visual Studio Code_. 
The `.vscode` repository folder includes configurations files that automatically 
install suitable extensions and set up connections to the build system when you
open the project in VS Code.

Visit https://code.visualstudio.com/download to download the latest 
version of _Visual Studio Code_.

On _Windows_ you may be able to use `winget` to update or install VS Code:

```
winget install --id Microsoft.VisualStudioCode
```

On _MacOS_ or _Linux_, you could install VS Code via your package manager, but it is
probably better to use one of the download methods listed at
https://code.visualstudio.com/download to get the most up-to-date version.

## Alternatives to VS Code

_Visual Studio Code_ is a proprietary Microsoft tool. If you'd prefer not to use
proprietary tools there are several alternatives. The most straightforward 
alternatives are:

* _VSCodium_ [https://github.com/VSCodium/vscodium](https://github.com/VSCodium/vscodium)
  - Built from the open-source codebase used in _Visual Studio Code_, but
    strips out all Microsoft proprietary extensions and telemetry. 
  - Looks and behaves almost identically to VS Code. 
  - Compatible with VS Code configuration files and extensions.

* _Theia IDE_ [https://theia-ide.org/](https://theia-ide.org/)
  - A fully open-source alternative to VS Code developed by the Eclipse
    Foundation.  
  - Compatible with VS Code configuration files and extensions.

**Important:** VSCodium and Theia do not use the Visual Studio
Marketplace to find extensions. Instead they both use the _Open VSX_
extension registry. As a result neither tool has access to the 
proprietary `ms-vscode.cpptools` extension this project is set up to use. 
The `Clangd` extension (`llvm-vs-code-extensions.vscode-clangd`)
in the Open VSX extension registry appears to be a workable alternative.
You'll need to manually install this extension. All of the other
extensions configured for this project are available in Open VSX.

You can try to use other tools, such as Emacs, if you like. But you'll
need to figure out how to configure them to work with CMake and OpenOCD.

# Windows

The instructions below walk you through installing the toolchain natively on Windows.
If you have a virtual machine application such as VirtualBox, and are comfortable 
with Linux, then you could instead create a suitable Linux virtual machine and 
use that as your development environment (see below for Linux setup).

## Build system

Install [CMake](https://cmake.org/download/). Make sure
`C:\Program Files\CMake\bin` is added to the `PATH` environment variable
(see below, the installer may do this automatically).

CMake can also be installed via winget:

```
winget install -e --id Kitware.CMake
```

To add variables to `PATH`, search for **Edit the system environment variables**
in the Start Menu, then open **Environment variables...** from the settings
window, then double-click on the `Path` variable in either the user or system
variables boxes. Then click **New** to add each path.

![Environment variables](screenshots/windows-env-vars.png)

## In-circuit debugger driver

You will need to download the [Stellaris ICDI Drivers](https://www.ti.com/tool/STELLARIS_ICDI_DRIVERS).
Carefully follow the instructions in section 3 (p. 7, "Driver Installation Using
Windows 7 or Windows 8") of the installation guide PDF linked under the
"Technical Documentation" section of that page. Make sure you manually install
the driver for *all three* interfaces listed under the "Other devices" section
of *Device Manager* as explained in the instructions.

Note that if you have installed Code Composer Studio (e.g. for ENCE361), then
the drivers may already be installed.

## Embedded and host toolchains

For the toolchain (compiler, OpenOCD), there are two options:

### Option 1: Copy toolchain from lab PCs

Using a flash drive or similar, copy the entire `C:\ence464` directory from the
lab PCs to the same location on your machine.

Add the following directories to `PATH`:

* `C:\ence464\msys64\mingw64\bin`
* `C:\ence464\msys64\usr\bin`

This is the same setup as the Windows machines in the ESL. It also includes the
necessary host programs for building host tests.

### Option 2: Install toolchain yourself

This option may be faster than transferring the toolchain directory via USB
drive if you have a fast internet connection.

Install [MSYS2](https://www.msys2.org/) to `C:\msys64`. Then open the 'MSYS2
MSYS' console from the Start Menu and run the following command in the terminal:

```
pacman -S \
   make \
   mingw-w64-x86_64-arm-none-eabi-toolchain \
   mingw-w64-x86_64-gcc \
   mingw-w64-x86_64-gdb-multiarch \
   mingw-w64-x86_64-openocd \
   mingw-w64-x86_64-ruby
```

Add the following folders to `PATH`:

* `C:\msys64\mingw64\bin`
* `C:\msys64\usr\bin`

### Checking everything works

Open a new command prompt window (`Windows+R`, type `cmd` and press `Enter`) and
run:

```
where.exe arm-none-eabi-gcc gcc gdb-multiarch make openocd ruby
```

If everything was set-up properly, the paths to each of the commands will be
listed without any error messages.

**Important:** if you already had VS Code open during installation, you must
close and re-open the app so that it detects the new `PATH` environment
variable. (The same applies for any shells/command prompts you have opened.)

# MacOS

Use [Homebrew](https://brew.sh/) to install CMake, OpenOCD, and the embedded
toolchain:

```
brew install cmake llvm openocd ruby
brew install --cask gcc-arm-embedded
```

If the second command doesn't work, you may have an older version of Homebrew -
run `brew cast install gcc-arm-embedded` instead.

If you already have Xcode installed, you can leave `llvm` out of the above
command.

# Linux

For Debian-based systems such as Ubuntu:

```
sudo apt-get update
sudo apt-get install \
   build-essential \
   cmake \
   gcc-arm-none-eabi \
   gdb-multiarch \
   libnewlib-arm-none-eabi \
   openocd \
   ruby
```

Other Linux distributions with different package managers will have
similarly-named packages.
