# 🔥 FireBot
### Real-Time Firefighting Robot

![STM32F407](https://img.shields.io/badge/STM32F407-17499D) ![FreeRTOS](https://img.shields.io/badge/FreeRTOS-438516) ![Embedded C](https://img.shields.io/badge/Embedded_C-6346AF) ![C Sharp](https://img.shields.io/badge/C%23-68217A) ![Bluetooth](https://img.shields.io/badge/Bluetooth-0066CC)

FireBot is a remote-controlled robot prototype. Three flame sensors help the robot aim a servo toward the strongest signal. A Windows application controls movement and the water pump over Bluetooth. It displays movement confirmations, pump status and flame alerts.

## Desktop controller

The four direction buttons steer the robot. The red **Pompe** button toggles the pump. This screenshot shows the Windows Forms application running under Mono without an HC-05 connection, with the log cleared.

![FireBot controller with four direction buttons and a red Pompe button](docs/images/control-interface.png)

## How it works

```mermaid
flowchart TD
    PC["C# Windows Forms"] <-->|Bluetooth Classic| BT["HC-05"]
    BT <-->|USART2| MCU["STM32F407 · FreeRTOS"]
    MCU -->|TIM3 and TIM4| H["L298N motor driver"]
    MCU -->|PB7| Relay["Active-low relay"]
    Relay --> Pump["Water pump"]
    H --> Wheels["Four DC motors"]
    Sensors["Three flame sensors"] -->|ADC1| MCU
    MCU -->|TIM2| Servo["SG90 servo"]
```

The [firmware](firmware/Main.c) runs four FreeRTOS tasks. The USART2 interrupt handler forwards each command to both `uartQueue` and `pompeQueue`. The sensor task uses a separate queue so the servo can respond independently of driving commands.

| Task | Input | Action |
| --- | --- | --- |
| tache1 | uartQueue | Drives the motors and returns movement confirmations |
| tache2 | flameQueue | Selects a servo position for the reported direction |
| tache3 | ADC1 | Compares the three readings and reports the strongest signal at or above 3000 ADC counts |
| tache4 | pompeQueue | Toggles PB7 on a P command and reports the relay output state |

The sensor labels are D4 for right, D3 for center and D5 for left. The servo aims automatically. The operator controls the pump independently.

## Bluetooth commands

The [controller](desktop-controller/Form1.cs) connects to a device named HC-05 using the Bluetooth Serial Port Profile. USART2 runs at 9600 baud. Each command ends with a carriage return.

| Forward | Reverse | Left | Right |
| --- | --- | --- | --- |
| `A\r` | `R\r` | `G\r` | `D\r` |

**Pump command** — Each `P\r` toggles the relay. The firmware initializes PB7 high (off) and treats a low output as on. The status message reflects the GPIO output, not measured water flow. The pump task waits 1000 ticks after each message, so a burst of driving commands can delay or drop a pump command.

## Build

1. **Firmware** — Open [Robot.uvprojx](firmware/Robot.uvprojx) in Keil µVision with the STM32F4xx device pack (project version 2.11.0). Select the STM32F407VETx target and build. The project includes FreeRTOS 7.4.2, CMSIS and the STM32 standard peripheral drivers.
2. **Desktop** — Open [Commande_Robot.sln](desktop-controller/Commande_Robot.sln) in Visual Studio with .NET Framework 4.7.2 targeting support. Restore NuGet packages (InTheHand.Net.Bluetooth 4.1.44) and build the solution.
3. **Hardware** — Check the pin assignments in [config.c](firmware/config.c) and [usart2.c](firmware/usart2.c) against your board. Pair the HC-05 with Windows before launching the application.

## Prototype status

Academic team project, 2024–2025. This source snapshot has not been validated for emergency use. The original sensor task sends a three-byte buffer to a queue configured for 50-byte items. Resolve this size mismatch and verify the firmware on a bench before hardware use.
