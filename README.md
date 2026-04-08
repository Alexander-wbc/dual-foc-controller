# Dual FOC Controller

Dual-channel FOC controller based on `STM32G431`, `DRV8300`, `INA240`, and `IRF7480`.

This repository contains the firmware, Windows host tool, and hardware files for the board.

## ⚡ Hardware

| Part | Device |
| --- | --- |
| MCU | `STM32G431` |
| Gate driver | `DRV8300` |
| Current sense | `INA240` |
| MOSFET | `IRF7480` |

## 🖼️ Board Evolution

The board went through three revisions. In the first photo, the middle board is the final version. The second photo shows the final assembled board.

![Board iterations](docs/images/board-iterations.jpg)
*Three board revisions. The middle one is the final version.*

![Final board](docs/images/board-final.jpg)
*Final assembled board.*

## 📁 Repository Structure

```text
dual-foc-controller/
|-- firmware/
|   `-- stm32g431_dual_foc/
|-- software/
|   `-- host_app/
|-- hardware/
|   `-- epro2/
`-- README.md
```

## ⚙️ Firmware

Firmware project for the dual FOC board.

- `Core/`: STM32CubeMX generated code
- `Drivers/`: HAL and CMSIS
- `User/`: control logic
- `MDK-ARM/`: Keil project
- `FOC_DRIVER_STM32G4.ioc`: CubeMX project file

The main custom modules are under `User/`:

- `calculation/`
- `global_control/`
- `motor_control/`
- `uart_control/`

## 🖥️ Host Application

Windows WPF host tool for serial communication, parameter tuning, and command testing.

- Solution: `software/host_app/foc_host.slnx`
- Framework: `net10.0-windows`

## 🔧 Hardware Files

Hardware design files are in `hardware/epro2/`.
