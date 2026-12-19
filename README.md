# Generic Firmware Development Environment for STM32F446REx

This repo includes the generic firmware development environment for STM32F446REx microcontroller.
without needing any IDEs or external dependencies (except Makefile). It can be also used for the
other microcontroller series with the minor modifications in the Makefile. In here, I've used
`STM32F446REx-based Nucleo` board.

Because the target processor (in here `32-bit arm`) is different from the host (`64-bit x86_64` 
in my case), the compiling/building firmwares requires the ARM cross-toolchain. You can that with:

```bash
$ sudo apt install gcc-arm-none-eabi gdb-multiarch		# don't use host's toolchain
```

Also `gdb` is highly useful for debugging the firmware programs so that I suggest to get that.

Writing programs on host machines mostly doesn't require any additional library because of the
required ones already comes pre-installed. But this is not true for the embedded programs. You
have to get the specific libraries (in here, STM32F4x package) to effectively control the 
microcontroller. Thankfully, you can get the all associated libraries with this one command:

```bash
$ git clone --recurse-submodules https://github.com/STMicroelectronics/STM32CubeF4.git
```

If you aim to create a new development environment, you shoud extract the required ones and then
place them as I did under `drivers` directory. Otherwise, I have already done it.

As an example, I've written a simple program which is under `src`. You can use this examples to
learn the general program structures or just simply build the firmware and then upload it to the
microcontroller.

To build the firmware, just run the Makefile:

```bash
$ make lib		# build the static library for just one time
$ make bin		# build the firmware program for every changes in the firmware code
```

This will create the `firmware.elf`, `firmware.bin` and `firmware.map`. The `firmware.elf` includes
the ELF metadata and debugging symbols beside the actual machine code. The `firmware.bin` is just
stripped version which contains the machine code only. Lastly, the `firmware.map` shows the address
mapping of the firmware. 

According to your situation, use one of them to flash the firmware. I generally work with `.elf`
executables. Because it has debugging symbols beside the program machine code. Suppose that you have 
ST-LINK connection. You can flash the `firmware.elf` with `openocd` like this:

```bash
$ $ openocd -f interface/stlink.cfg -f target/stm32f4x.cfg -c "program bin/firmware.elf verify reset exit"
```

In here, `-f target/stm32f4x.cfg` indicates the microcontroller series and `-f interface/stlink.cfg` 
indicates the flashing protocol which is the SWD developed by ARM in here.

You can see

Of course, make sure that you have the `openocd` tool:

```bash
$ sudo apt install openocd
```

Sometimes, you can't have the actual STM32F4x-based board. Well, can't I run the firmware? `Renode` 
comes in here. It is the embedded emulator which can run the firmware without any needing actual 
required board just like `qemu`. If you are in the same situation, firstly you have to go to the
Renode official github and download the lastest version of it. In there, there are bunch of config
files. `stm32f4.repl` file is for us! I already put it under `renode` directory. I've also written
`stm32f4.desc` file. It includes few Renode commands to run the emulator. You can it with:

```shell
$ ~/Softwares/renode/renode renode/stm32f4.desc
```

I put the downloaded and extracted Renode folder under `~/Software` directory. Set the above command
according your setting.
