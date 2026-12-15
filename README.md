# CARDIO-SIMULATOR
It's a low-cost educational device designed to help medical students learn and practice identifying different heart sounds using a physical simulation model.
The project aims to address two main challenges in medical education:
- Limited access to real patients for practicing cardiac auscultation.
- The high cost of commercially available medical simulators.
By combining electronics, embedded systems, and audio playback, Cardio-Simulator aims to provide a more accessible and practical learning experience.

# THE PROBLEM
-Learning cardiac auscultation is an important part of medical education. However, students may face difficulties when trying to practice identifying different heart sounds.
-Access to real patients for repeated practice is not always available, and commercially available heart sound simulators can be expensive which creates a gap between theoretical learning and practical training, especially for students who need more opportunities to listen to and recognize different heart sounds.

# THE SOLUTION
Cardio-Simulator is designed as an affordable, interactive heart sound simulator.
- It allows students to select different heart sounds through a simple interface and listen to them using a regular medical stethoscope.
- The device uses an ESP32-S3 microcontroller to control the system, an OLED display for navigation, and an audio playback module connected to an internal speaker.
- The speaker is positioned inside the physical model, allowing students to place their stethoscope on a designated listening point and hear the selected sound.
The goal is to create a reusable educational tool that makes practicing cardiac auscultation more accessible.

# HOW IT WORKS:
1- Power On: The user switches on the device.

2- Select a Heart Sound: The user navigates through the available heart sounds using the navigation button.

3- Confirm Selection: The user presses the second button to confirm their choice.

4- Listen: The user places their medical stethoscope on the designated listening point on the model and listens to the selected heart sound.

# PCB COMPONENTS:

- The Cardio-Simulator PCB includes the following electronic components:
Component: Quantity

ESP32-S3-WROOM-1: 1

TPS62162DSG Voltage Regulator: 1

DFPlayer Mini: 1

1.3-inch OLED Display Connector: 1

Push Buttons: 2

Power Switch: 1

5.1 kΩ Resistors: 2

10 kΩ Resistors: 2

1 kΩ Resistor: 1

100 nF Capacitors: 3

10 µF Capacitors: 2

22 µF Capacitor: 1

1000 µF Capacitor: 1

Polyfuse: 1

USB-C Receptacle (USB 2.0, 16-pin): 1

2.2 µH Inductor: 1

# FIRMWARE
The firmware is included as an untested design-stage prototype. It is intended to control the ESP32-S3, OLED display, two push buttons, and DFPlayer Mini after the PCB is assembled.

The current GPIO mapping follows the KiCad schematic:
- OLED SDA: GPIO 8
- OLED SCL: GPIO 9
- Navigation button: GPIO 4
- Play button: GPIO 5
- DFPlayer TX connection: GPIO 17
- DFPlayer RX connection: GPIO 18

# ENCLOSURE DESIGN

The Cardio-Simulator will use a simple cube-shaped enclosure inspired by the "magma cube" from Minecraft. The main body is planned to be approximately 150 × 150 × 150 mm, with a removable rear panel so the internal electronics can be installed and serviced easily. The front of the enclosure will include a circular recessed acoustic area with small holes, where the user's stethoscope can be placed directly over the speaker. The OLED display and two control buttons will be located on the lower front section, while a USB-C opening will be placed on the right side for power. The enclosure will be made locally from lightweight wood or strong cardboard rather than 3D printed. Its final dimensions and openings will be adjusted after measuring the physical components.

# AUDIO FILES

The CardioSimulator uses four MP3 heart-sound files with the DFPlayer Mini:

- `mp3/0001.mp3` — Normal Heart Beats
- `mp3/0002.mp3` — Aortic Stenosis
- `mp3/0003.mp3` — Atrial Fibrillation (AFib)
- `mp3/0004.mp3` — Mitral Regurgitation Murmur

The audio files are included for educational and demonstration purposes.
The DFPlayer Mini reads the files from the `mp3` folder on the microSD card. The files must keep their four-digit names:

- `0001.mp3`
- `0002.mp3`
- `0003.mp3`
- `0004.mp3`

<img width="1025" height="566" alt="Screenshot 2026-12-15 000146" src="https://github.com/user-attachments/assets/80cc8783-3563-4449-ab7f-257421406310" />
<img width="863" height="678" alt="Screenshot 2026-12-15 000224" src="https://github.com/user-attachments/assets/50a67913-adf5-453f-94c0-ff30346c6ebd" />
<img width="943" height="628" alt="Screenshot 2026-12-14 235249" src="https://github.com/user-attachments/assets/6ce0b268-1ca7-48ac-9f33-8771addf466c" />
