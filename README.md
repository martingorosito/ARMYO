# ARMYO: a 3D-printed upper-limb prosthesis controlled by the Myo armband

*Prótesis funcional de miembro superior controlada a partir del dispositivo Myo*

Final-year project (Proyecto Integrador) of the B.Sc. in Biomedical Engineering, Universidad Nacional de Córdoba
(FCEFyN), Argentina, 2017, by **Martín A. Gorosito** and **Nicolás Jara**.

ARMYO is a below-elbow prosthesis with five independently driven fingers. It is controlled by the commercial
**Myo gesture-control armband**, which reads forearm muscle activity through 8 dry EMG electrodes. No disposable
electrodes, custom signal processing or long training are needed: the user calibrates four gestures, and each one
triggers a grip.

![ARMYO system: prosthesis, Myo armband, socket and battery](images/armyo_system.jpg)

## Highlights

* **Gesture control with a commercial armband.** The Myo talks to an Arduino Nano over Bluetooth Low Energy
  (HM-10 module running the MyoBridge firmware). Four calibrated gestures and **four modes** of four grips each.
* **Five independent fingers.** Five SG90 servos pull nylon tendons over pulleys. Force-sensitive resistors (FSR)
  on the thumb, index and middle fingers stop each finger when it meets resistance.
* **Designed for one user.** The socket and forearm were modelled in SolidWorks from 3D scans of the user's arms.
  The parts were printed in PLA on a Prusa i3. The prosthesis matched the length of the user's other arm.
* **Simple interface.** An LCD shows the mode and the selected grip. Three buttons lock the hand, change mode and
  switch off the backlight. Each gesture has to be made twice to act, which avoids false triggers.
* **Low cost.** About **ARS 5,850** in materials (October 2017, Myo included). Total weight **468 g**, and battery
  life of **more than 8 hours**.

<p float="left">
  <img src="images/armyo_render.jpg" width="49%" alt="Render of the ARMYO design"/>
  <img src="images/hand_assembled.jpg" width="24%" alt="Printed hand with tendons"/>
  <img src="images/forearm_interior.jpg" width="24%" alt="Electronics inside the forearm"/>
</p>

## How it works

```mermaid
flowchart LR
    M["Myo armband<br/>8 EMG sensors + IMU"] -- "BLE: gesture events" --> B["HM-10 module<br/>(MyoBridge firmware)"]
    B -- "serial" --> A["Arduino Nano"]
    A -- "PWM" --> S["5 × SG90 servos"]
    S -- "nylon tendons + pulleys" --> H["3D-printed hand"]
    F["3 × FSR<br/>(thumb, index, middle)"] --> A
    P["Buttons: lock, mode, backlight"] --> A
    A --> L["16×2 LCD (I²C)"]
    A -- "vibration feedback" --> M
```

### Modes and gestures

The Myo recognises four gestures, calibrated to movements the user can make with the residual limb. The meaning of
each gesture depends on the active mode. The grips were chosen with the user.

| Myo gesture | Fine grip | Home | Everyday | Signs |
|:--|:--|:--|:--|:--|
| Wave out | Shoelaces | Cup / glass | Mobile phone | Rock horns |
| Wave in | Playing cards | Small bowl | Book / magazine | Middle finger |
| Fingers spread | Open hand | Open hand | Open hand | Peace sign |
| Fist | Clothes peg / hair clip | Pan / kitchen utensil | Typing position | Thumbs up |

<p float="left">
  <img src="images/palm_cad_section.jpg" width="32%" alt="Tendon paths inside the palm (CAD)"/>
  <img src="images/lcd_interface.jpg" width="32%" alt="LCD showing the mode and the selected grip"/>
  <img src="images/grip_shoelace.jpg" width="34%" alt="Fine grip test with a shoelace"/>
</p>

## Results

These come from bench tests and first fittings with the user, a person with a congenital below-elbow limb
difference. The tests were done under informed consent.

* **Gesture recognition.** With the default gestures, the Myo recognised only 2 movements on the residual limb.
  After recording four movements the user could do independently, it recognised all 4.
* **Connection.** 24 s on average from switching on to ready to use (10 measurements). The connection was stable
  once established.
* **Function.**

  | Task | Result |
  |:--|:--|
  | Phone, cup, pan, wooden spoon, magazine | ✅ lift and hold |
  | Playing cards | ✅ hold (the other hand places them) |
  | Typing position on a laptop | ✅ |
  | Shoelaces, clothes peg | ⚠️ hold, but not enough force to tie or open |
  | Bowl | ⚠️ hold, but not firmly enough to shake |

* **Battery.** Voltage stayed within 0.15 V over more than 8 hours of use.
* **First impressions.** The user could control the hand and switch functions from the first session, and putting
  it on took about 30 s. The cables were uncomfortable, and the screen was hard to read without wrist rotation.

### Limitations and future work

* The SG90 servos lack the torque for heavy objects. The FSRs stopped the motors too early to be useful.
* The Myo is slow to connect, and it became loose as the residual forearm lost muscle.
* The long-term satisfaction evaluation was not done, because the user was still training with the Myo.
* Next steps proposed in the report: process the raw 8-channel EMG instead of the built-in gestures, use stronger
  actuators, move the battery and the Myo inside the prosthesis, add vibration feedback per grip, and improve the
  thumb joint.

## Repository structure

```
├── firmware/
│   ├── ARMYO-Version_1.4/      final firmware: 4 modes, FSR grip control, lock, LCD
│   ├── ARMYO-Version_1.3/      earlier version (2 modes)
│   ├── ARMYO-Version_1.1/      first full version (2 modes)
│   └── tests/                  Myo-to-Arduino Bluetooth test, FSR + button test
├── hardware/
│   ├── stl/                    printable parts: forearm (dorsal, ventral), wrist, palm, fingers, axes, pulleys
│   └── electronics/            Proteus schematic (ArmMyo.pdsprj)
└── images/
```

## Hardware

| Component | Qty |
|:--|--:|
| Myo gesture-control armband (Thalmic Labs) | 1 |
| Arduino Nano | 1 |
| HM-10 BLE module, flashed with [MyoBridge](https://github.com/vroland/MyoBridge) | 1 |
| SG90 micro servo | 5 |
| FSR force sensor + LM358 op-amp | 3 + 2 |
| 16×2 LCD with I²C adapter | 1 |
| Push buttons | 3 |
| Power bank, 10,400 mAh (USB) | 1 |
| Nylon line, PLA (≈ 270 g) | — |

![Schematic](images/schematic.jpg)

**Pins (firmware v1.4).**
* Servos: little finger D10, ring D9, middle D6, index D5, thumb D3.
* HM-10: SoftwareSerial on D2/D4 at 115200 baud.
* Buttons: lock D8, mode D13, backlight D7.
* FSRs: A0 (thumb), A1 (index), A2 (middle).
* LCD: I²C at address 0x27.

**Firmware dependencies.** The `Servo`, `SoftwareSerial` and `Wire` libraries that ship with the Arduino IDE, plus
[MyoBridge](https://github.com/vroland/MyoBridge) and `LiquidCrystal_I2C`. The firmware comments are in Spanish.

**3D models.** The printable parts are in [`hardware/stl/`](hardware/stl/) and also on
[Thingiverse](https://www.thingiverse.com/thing:2866052). They are licensed under [CC BY-SA 4.0](hardware/LICENSE.md).

## Outputs and recognition

* Gorosito, M. A., Jara, N., Beltramone, D. A., Rivarola, M. F. & González, J. (2017). *Control de prótesis
  funcional de miembro superior mediante dispositivo Myo*. Congreso Argentino de Bioingeniería (SABI), rehabilitation
  engineering track.
* Selected for the INNOVAR 2018 national innovation catalogue (Argentina).
* Featured in local media coverage, and presented at TEDx Universidad Católica de Córdoba.

## Acknowledgements

Advisors: Mg. Ing. Diego A. Beltramone, Dr. Jorge F. González and Lic. Marcela F. Rivarola. Thanks to the
Laboratorio de Diseño Integrado Biomédico (DiBio, FCEFyN-UNC), to Javier Vicente and Miguel Pizarro for their help
with 3D modelling and scanning, and to the Hospital Misericordia Nuevo Siglo rehabilitation service.

## Disclaimer

ARMYO is a **student research prototype** developed for a university final-year project. It is **not a certified
medical device**: it has not been evaluated or approved by any regulatory body (such as ANMAT, FDA or a CE notified
body), and it was tested only on the bench and in supervised first fittings with one user. The designs and firmware
are shared for education and research and are provided **"as is", without warranty of any kind**. Anyone who
builds, modifies or uses them does so at their own risk. Do not use them as a substitute for a prosthesis prescribed
and fitted by qualified clinicians.

## License

* **Firmware** (`firmware/`): [MIT](LICENSE).
* **3D models and schematic** (`hardware/`): [CC BY-SA 4.0](hardware/LICENSE.md). You may print, modify and share
  them, including commercially, as long as you credit Martín A. Gorosito and Nicolás Jara and share your changes
  under the same license.
