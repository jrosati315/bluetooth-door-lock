# ESP32 Door Lock Prototype

I built a bench prototype that lets me tap **Lock Door** or **Unlock Door** on my iPhone and turn a stepper motor over my home Wi-Fi.

[Watch the bench demo on YouTube](https://youtu.be/iF-TB01eAYM)

## From Bluetooth to one-tap control

My first version used Bluetooth Low Energy. I could turn the motor from my phone, but each movement meant opening LightBlue and typing a command. I wanted to see how much I could improve that interaction with the hardware I already had. I kept the ESP32, motor, and driver, wrote a small Wi-Fi test to check that my phone could reach the board, then connected two Apple Shortcuts to the motor controls.

Each shortcut sends a request to the ESP32, which checks a shared key and drives a 5 V 28BYJ-48 stepper 512 steps in the requested direction. The LED turns yellow during motion, then red after a lock command or green after an unlock command. The firmware remembers the last command until restart, so tapping **Lock Door** twice only moves the shaft once.

[Wi-Fi motor firmware](firmware/WiFiLock/WiFiLock.ino) · [Connection test](firmware/WiFiConnectionTest/WiFiConnectionTest.ino) · [Original Bluetooth firmware](firmware/BluetoothLock/BluetoothLock.ino)

## Taking the motor from the bench to the door

The next question is whether this motor can turn a deadbolt reliably. I plan to measure the torque and travel the bolt needs, then test a mount and coupling with the mechanism exposed so I can see where it binds. Those measurements will guide the SolidWorks enclosure, including how to keep the lock operable by hand and carry loads through the mounting hardware.

Today the LED shows which command finished. A bolt-position sensor would let the controller detect a jam even if the motor completed its steps. Once I know the motor and sensor requirements and have measured current draw, I can design the dedicated PCB and choose a power supply. A native iPhone app with Bluetooth and Shortcuts support is a longer-term goal.
