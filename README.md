# Smart Home Monitor (ATmega32)

A home monitoring system in C for the ATmega32 microcontroller. It reads five sensors, shows them on an LCD, and controls a fan, a motor and an alarm. It was my final project in the NTI embedded systems training (September 2025), and it runs as a simulation in Proteus.

![Circuit in Proteus](circuit/circuit.png)

*This picture is from my first version. The program here fixes the `?` in the temperature and the shifted lines on the LCD.*

## What it does

| Sensor | Pin | Action |
|---|---|---|
| LM35 temperature | PA0 | Fan on above 30 C |
| MQ-2 gas | PA1 | Buzzer and red LED on |
| Flame | PA2 | Buzzer and red LED on |
| Light (LDR) | PA3 | Motor turns one way by day, the other way at night |
| Rain | PA4 | Shown on the LCD |

The green LED is on when there is no gas and no fire.

What the 16x4 LCD shows during a fire:

```
Temp:  24.9 C
Gas: Normal FIRE
Light: Day
Rain: No
```

| Output | Pin |
|---|---|
| Fan | PB0 |
| Motor | PB1, PB2 |
| Buzzer | PB3 |
| Red LED, green LED | PB4, PB5 |
| LCD (4-bit mode) | PD2 to PD7 |

## Code

The code is in `SmartHomeMonitor/`. Each driver has its own files and works directly with the ATmega32 registers.

- `main.c`: reads the sensors and decides what to turn on
- `ADC`, `LCD`, `DIO`: the drivers this project uses
- `UART`, `EXTI`, `LED`, `SWITCH`: drivers from earlier training exercises

## How to run it

1. Open `SmartHomeMonitor.atsln` in Atmel Studio 7 (or Microchip Studio) and build it.
2. Open `circuit/SmartHomeMonitor.DSN` in Proteus.
3. Double-click the ATmega32, choose `SmartHomeMonitor/Debug/SmartHomeMonitor.hex` as the program file, and set the clock to 1 MHz.
4. Run the simulation.

## Credits

- The LCD driver is based on one by Rizk that we used in the training.
- The gas, flame and rain sensor models are from [The Engineering Projects](https://www.theengineeringprojects.com).
