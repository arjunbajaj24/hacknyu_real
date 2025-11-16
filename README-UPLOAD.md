PlatformIO upload & serial monitor — quick steps

Follow these steps to install PlatformIO CLI, free a busy serial port, upload firmware and open the serial monitor.

1) Install PlatformIO CLI (macOS, zsh)

python3 -m pip install --user -U platformio
# ensure user local bin is on PATH
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
platformio --version

Alternative: use pipx

python3 -m pip install --user pipx
python3 -m pipx ensurepath
pipx install platformio
platformio --version

2) If upload fails with "port is busy" (Example error: Could not exclusively lock port /dev/cu.wchusbserial110)

A) Use the supplied helper script to list & kill processes holding the port (requires sudo):

cd <project-root>
# make script executable once
chmod +x scripts/clear_serial.sh
sudo ./scripts/clear_serial.sh /dev/cu.wchusbserial110

B) Alternatively manually inspect and kill processes:

sudo lsof -nP | grep /dev/cu.wchusbserial110
# If you see a PID, kill it
sudo kill <PID>
# if stubborn
sudo kill -9 <PID>

3) Upload firmware (explicit port shown)

cd /Users/arjunbajaj/Documents/PlatformIO/Projects/hacknyu_real
platformio run --target upload --upload-port /dev/cu.wchusbserial110 -v

4) Open serial monitor

platformio device list
platformio device monitor --baud 115200

5) Troubleshooting
- If the device is not listed in `platformio device list`, try another USB cable or USB port.
- If you use a CH340 USB-serial adapter on macOS, ensure CH340 driver is installed.
- Reboot macOS to clear stale locks if the above fails.

6) Wiring: LDR so ADC reads HIGH when bright
- Connect LDR to 3.3V
- Connect other end of LDR to ADC pin (GPIO35 used in code)
- Connect a fixed resistor (10kΩ recommended start) from ADC pin to GND

3.3V --- LDR --- ADC(GPIO35) --- 10k --- GND

This produces higher ADC values when bright and lower values when dark.

If you still get failures, copy the verbose output of the upload command here and I'll patch further.

7) If you see references to removed symbols or stale build artifacts
- Remove the `.pio` directory and rebuild locally to force a clean compile:

```bash
cd /Users/arjunbajaj/Documents/PlatformIO/Projects/hacknyu_real
rm -rf .pio
platformio run
```

This repository cannot remove `.pio` build artifacts from your machine — run the commands above locally.
