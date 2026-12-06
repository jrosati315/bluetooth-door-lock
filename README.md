# ESP32 Door Lock

I can tap **Lock Door** or **Unlock Door** on my iPhone and watch a stepper motor turn on my workbench. My first version used Bluetooth Low Energy and required opening LightBlue and typing a command. I kept the same ESP32, motor, and driver and added a local Wi-Fi interface so Apple Shortcuts could send each command in one tap.

## What works on the bench

The ESP32-WROOM-32E receives the request, checks a shared key, and drives a 5 V 28BYJ-48 stepper through its driver board. Each command moves the motor 512 steps at a configured 10 RPM. The RGB LED turns yellow during travel, then red after a lock command or green after an unlock command. I tuned the yellow to red 255 and green 190 so the two colors are easy to distinguish on this LED.

The Wi-Fi firmware remembers the last movement until the board restarts. Tapping **Lock Door** twice moves the motor once. After a restart the LED starts dark and the first command runs. The prototype has no position sensor, so a green LED records a completed unlock command even if the shaft slipped. The phone controls the motor on the bench today. Testing it on a physical deadbolt is the next mechanical milestone.

## Firmware

| Sketch | What I used it for |
| --- | --- |
| [WiFiLock](firmware/WiFiLock/WiFiLock.ino) | Current bench prototype with one-tap iPhone control, motor movement, and LED feedback |
| [WiFiConnectionTest](firmware/WiFiConnectionTest/WiFiConnectionTest.ino) | Isolating the phone-to-ESP32 connection with a read-only status request |
| [BluetoothLock](firmware/BluetoothLock/BluetoothLock.ino) | Original BLE prototype that accepts text commands from LightBlue |

## Next steps

I plan to measure the travel and torque a deadbolt needs, then build an exposed motor mount and coupling so I can see where the mechanism binds. That test will tell me whether the current motor is suitable. The SolidWorks enclosure will need room for manual operation, accessible fasteners, and a removable cover for servicing the electronics. The mount and lock hardware should carry the force on the door. Fit, holding force, and durability still need physical testing.

On the electronics side, I want to add bolt-position feedback and measure the current draw before choosing a battery or plug-in supply. Those results will guide the motor driver, power regulation, and layout of a dedicated PCB. A native iPhone app with Bluetooth and Shortcuts support remains a longer-term goal.

<details>
<summary>Run the Wi-Fi prototype in Arduino IDE and Apple Shortcuts</summary>

1. Open the WiFiLock sketch. Install **esp32 by Espressif Systems** in Boards Manager and **Stepper by Arduino** in Library Manager. Select **ESP32 Dev Module** and the board’s port. The Wi-Fi sketch was compiled with ESP32 board package 3.3.12.
2. Create a local file named `arduino_secrets.h` beside the sketch. Replace the three placeholders below with your 2.4 GHz network name, password, and a private random key. Git ignores this filename. The connection-test sketch needs its own copy with just the first two definitions.

   ```cpp
   #define WIFI_SSID "your-network-name"
   #define WIFI_PASSWORD "your-network-password"
   #define LOCK_KEY "replace-with-a-private-random-key"
   ```

3. Upload the sketch, open Serial Monitor at **115200**, and read the ESP32’s IP address. On the same home network, open `http://<esp-ip>/status` in Safari. The response should be `ESP32 is online`.
4. In Shortcuts, add **URL**, **Get Contents of URL**, and **Show Result**. For **Lock Door**, use `http://<esp-ip>/lock` and method **POST**. Under **Headers**, enter `X-Lock-Key` in the **Key** field and your private lock key in the **Text** field. Duplicate the shortcut for **Unlock Door** and change the path to `/unlock`.

The shared key is sent over plain HTTP. I use this version on my home network for bench testing. Using it on an entry door would require protecting commands in transit and testing manual access, power loss, and jam handling.

| Connection | Setting |
| --- | --- |
| Stepper driver inputs, in Arduino constructor order | GPIO 27, 25, 26, 33 |
| RGB LED red and green, each through a 220 Ω resistor | GPIO 18 and 19 respectively |
| RGB LED common cathode | GND |

</details>

<details>
<summary>Original Bluetooth prototype</summary>

Connect to **ESP32Lock** in LightBlue. The service UUID is `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` and the writable characteristic is `6E400002-B5A3-F393-E0A9-E50E24DCCA9E`. Write the text `123` to request an unlock movement or `000` to request a lock movement. This earlier sketch runs the motor on every recognized write and accepts commands without authentication.

</details>
