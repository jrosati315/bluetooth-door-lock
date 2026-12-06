# ESP32 Door Lock

I’m building a door lock I can operate with one tap on my iPhone. I want the finished assembly to fit on the door, turn the deadbolt under its own power, and tell me whether the bolt actually reached its position. I also want to be able to operate it by hand if the power goes out. That means designing the parts that move and hold the bolt, the enclosure that mounts to the door, the circuit board inside it, and the software on both ends.

The part I have working today is the phone-to-motor control. On my workbench, tapping **Lock Door** or **Unlock Door** runs the motor in the corresponding direction. An LED shows when it’s moving and which command finished. The video shows this stage of the build.

[Watch the bench demo on YouTube](https://youtu.be/iF-TB01eAYM)

## What I built first

I started with an ESP32-WROOM-32E development board, a 5 V 28BYJ-48 stepper motor, a driver board, and an RGB LED. My first firmware used Bluetooth Low Energy. I could open LightBlue on my iPhone, connect to the ESP32, and type a command to turn the shaft. Bluetooth worked, but going through those steps every time I wanted to unlock the door made me rethink the phone interface.

I kept the hardware and changed how the command reaches it. I first wrote a small Wi-Fi test that let my iPhone ask the ESP32 if it was online. Once that worked, I connected two Apple Shortcuts to the motor firmware. Each shortcut sends a request over my home Wi-Fi. The ESP32 checks a shared key and drives the motor 512 steps in the requested direction. The LED turns yellow during travel, then red after a lock movement or green after an unlock movement. A second tap on the same shortcut leaves the shaft where it is. The board remembers the last movement until it restarts.

[Current Wi-Fi firmware](firmware/WiFiLock/WiFiLock.ino) · [Wi-Fi connection test](firmware/WiFiConnectionTest/WiFiConnectionTest.ino) · [Original Bluetooth firmware](firmware/BluetoothLock/BluetoothLock.ino)

## The mechanical build

My next step is to measure how far a real deadbolt needs to turn and how much torque that takes with the door closed. The motor can spin freely on the bench today. A bolt rubbing against the strike plate gives it a different job. I want to test the motor, a mount, and a coupling with the mechanism exposed so I can see where it slips or binds. That test will help me choose the motor and decide whether I need a gear reduction. I also want force applied to the closed door to pass through the bolt, strike, and mounting hardware so the small motor gears don’t have to hold the door shut.

I plan to model the assembly in **SolidWorks** and 3D-print the first enclosure in plastic. A first print will let me check things that are easy to miss on screen, including whether the shafts line up, whether I can reach each screw, and whether there’s room to turn the lock by hand. I’m considering a backplate that carries the motor and a separate cover that opens from inside so I can reach the electronics without disturbing the alignment. A metal bracket or backplate and a plastic cover are candidates for the finished build. I’ll choose the materials and fasteners after testing how the mounts behave under load.

## A dedicated circuit board and power supply

Right now, USB powers the prototype and wires join the development board, motor driver, and LED. Eventually I want to design a **printed circuit board (PCB)** specifically for the lock. It would bring the wireless controller, motor driver, power regulation, programming connection, and inputs for position sensors onto one board. Once I know the motor’s current requirements and the space available around the mechanism, I can lay out the board and match its mounting holes and connectors to the enclosure.

I’m considering both plug-in and battery power. Before choosing, I want to measure what the electronics draw while waiting for a command and what the motor draws during a full cycle. If I use a battery, I want the phone to show the charge level and warn me while there’s still enough energy to operate the lock. I’ll also test what happens when power drops during a movement and how I can regain access if the battery runs out.

## The iPhone app and testing the finished lock

Longer term, I want to build my own iPhone app that communicates directly with the lock over Bluetooth and exposes **Lock Door** and **Unlock Door** to Shortcuts. The Wi-Fi prototype already gives me the one-tap interaction I want. The app would add a place to check bolt position and, for a battery-powered version, remaining charge.

Getting that feedback right is part of the hardware work. Today the LED changes when the firmware finishes sending steps. If the coupling slips, the phone can still receive a successful response. I plan to add position sensing and test the result over repeated cycles, with the door slightly misaligned, with a jammed bolt, and after a restart. Before I rely on it on a door, I also want to verify manual operation, measure holding strength, and protect wireless commands beyond the shared key used in the current HTTP bench test.
