# stm32f4_threadx

This is a ThreadX RTOS base for STM32F4 microcontrollers.

## Directory Layout

    stm32f4_bootloader
    ├── Core
    |   ├── Src                          # Main source files
    │   └── Inc                          # Main header files
    ├── AZURE_RTOS                       # ThreadX user application files
    ├── Drivers
    │   ├── CMSIS                        # CMSIS drivers
    │   └── STM32F4xx_HAL_DRIVER         # STM32F4 HAL drivers
    ├── Middlewares                      # ThreadX library
    └── Devices                          # Target MCU linker, startup, and Make files

---

## Required Tools

For Windows users, MSYS2 is required: https://www.msys2.org

Once MSYS2 is installed, install the follwoing packages in command prompt:

1. GCC Arm Compiler: pacman -S mingw-w64-x86_64-arm-none-eabi-gcc
2. OpenOCD: pacman -S mingw-w64-x86_64-openocd
3. GNU Debugger(GDB): pacman -S mingw-w64-x86_64-gdb-multiarch

Once the packages above are installed, add this to your System PATH: C:\msys64\mingw64\bin

#### Note:

The example project in this repository was developed solely using OpenOCD, but it can be migrated to any IDE, such as Keil MDK or STM32CubeIDE, if necessary. It was also tested using an STM32F411E-DISCO discovery kit (https://www.st.com/en/evaluation-tools/32f411ediscovery.html) but can be ported to other STM32F4 development boards. ST-LINK was used as the programmer and debugger so it's necessary to install its USB driver (STSW-LINK009): https://www.st.com/en/development-tools/stsw-link009.html.

### Building and Debugging

To build and program the code into your target:

1. Navigate into the stm32f4_threadx/Devices/stm32f411xx folder in command prompt and type "make" to build the code. An Executable and Linkable Format file (.elf) file will be generated inside a folder named "build".
2. Type "make program" to program your target.

For debugging:

1. Type "make debug".
2. Open a new command prompt and navigate it into the stm32f4_threadx/Devices/stm32f411xx folder and type "make start_debug".
3. Once the GNU Debugger is invoked, type this to connect it to the OpenOCD: target extended-remote:3333

For more information on OpenOCD and GDB, please refer to: https://openocd.org/pages/documentation.html and https://www.sourceware.org/gdb/.

To clean up all the generated files during compilation, type "make clean".
