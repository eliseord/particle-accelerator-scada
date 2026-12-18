# Electromagnetic Particle Accelerator with Node-RED SCADA

A small-scale **coilgun-style particle accelerator**: a steel ball is accelerated around a 3D-printed circular track by four electromagnetic coils, fired by an **Arduino Mega 2560** through IRLZ44N MOSFETs and supervised in real time from a **SCADA dashboard built with Node-RED**.

University project for *Industrial Computing and Communications* — Bachelor's Degree in Industrial Electronics Engineering, **University of Granada**.

<p align="center">
  <img src="docs/images/32-full-assembly.jpg" width="48%" alt="Complete assembly">
  <img src="docs/images/58-final-dashboard.png" width="48%" alt="SCADA dashboard">
</p>

## 🎥 Demo video

<!--
  HOW TO ADD THE VIDEO:
  1. On GitHub, open this README and click the pencil icon (Edit).
  2. Delete this whole comment block and drag your .mp4 / .mov file onto the editor
     (max 10 MB on a free account, 100 MB on a paid one).
  3. GitHub will insert a link like https://github.com/user-attachments/assets/xxxx
     on its own line: that link becomes an embedded video player. Commit the change.

  If the video is larger, upload it to YouTube and use a clickable thumbnail instead:
  [![Demo video](https://img.youtube.com/vi/VIDEO_ID/0.jpg)](https://www.youtube.com/watch?v=VIDEO_ID)
-->

*Video coming soon.*

## ⚙️ How it works

1. Each of the four coils has an **IR sensor** in front of it. When the ball is detected, the Arduino energises that coil for a **15 ms firing window** through its MOSFET, pulling the ball towards the centre of the coil.
2. The strength of each shot is set by a **level from 1 to 20**. The level chooses how many pulses the 15 ms window is chopped into: level 1 uses 500 pulses (≈33.3 kHz), which limits the coil current because of its inductance; level 20 is a single continuous pulse (maximum field and speed).
3. The operator changes the level from the **Node-RED dashboard**, which sends `NIVEL:<n>` over USB serial at 9600 baud.

## ✨ Features

- **Real-time monitoring** of the four IR sensors (one LED per stage) and the armed state.
- **Remote control** of the firing level (1–20) from a slider, plus arm/disarm and emergency-stop buttons.
- **Login screen** with two roles (admin / operator); the firing history is only visible to the admin.
- **Firing history chart** and pop-up notifications for each shot and when the maximum or minimum level is reached.

## ⚠️ Known limitations

The firmware in this repository receives the level from the SCADA and fires the coils, but it does not yet send the JSON status and firing messages that the dashboard reads, and it ignores the `ARMAR` and `EMERGENCIA` commands. With this version, the level slider works; the sensor LEDs, armed indicator, history chart and firing notifications need the firmware to report its state over serial.

## 🔧 Hardware

| Component | Role |
|---|---|
| Arduino Mega 2560 | Control logic, sensor reading, serial link to the SCADA |
| 4 × hand-wound coils (0.50 mm enamelled copper wire, 25 m and 400–500 turns each) | Electromagnetic acceleration stages |
| IRLZ44N MOSFETs | Solid-state switches for the coil current |
| Flyback diodes | Protect the MOSFETs from the coil's reverse voltage |
| 150 Ω gate resistor + 10 kΩ pull-down | Gate current limiting and protection against accidental firing |
| Digital IR sensors | Detect the ball in front of each coil |
| Bench power supply | Powers the coils |
| 3D-printed PLA ring | Track for the ball and supports for coils and sensors |

**Pinout:** MOSFET gates on pins 2, 3, 4, 5 · IR sensors on pins 23, 25, 27, 29.

<p align="center"><img src="docs/images/29-mosfet-schematic.png" width="35%" alt="Power stage schematic"></p>

## 🚀 Quick start

1. **Arduino:** open [`firmware/particle_accelerator/particle_accelerator.ino`](firmware/particle_accelerator/particle_accelerator.ino) in the Arduino IDE, select *Arduino Mega 2560* and upload it.
2. **Node-RED:** follow [`node-red/README.md`](node-red/README.md) to install Node-RED, import [`flows.json`](node-red/flows.json) and set the serial port.
3. Open the dashboard at `http://127.0.0.1:1880/ui`.

<p align="center"><img src="docs/images/57-full-flow.png" width="85%" alt="Node-RED flow"></p>

## 📄 Documentation

- **[Full report in English (web)](docs/REPORT.md)**
- [Full report in English (PDF, LaTeX)](docs/Particle_Accelerator_Report_EN.pdf) — source in [`docs/latex/main.tex`](docs/latex/main.tex)
- [Original report in Spanish (PDF)](docs/Memoria_Acelerador_Particulas_ES.pdf)
- [Presentation slides in Spanish (PDF)](docs/Presentacion_Acelerador_Particulas_ES.pdf)

## 📁 Repository structure

```
├── README.md
├── firmware/
│   └── particle_accelerator/
│       └── particle_accelerator.ino            # Arduino Mega 2560 sketch
├── node-red/
│   ├── README.md                               # Installation and import guide
│   └── flows.json                              # Node-RED SCADA flow
└── docs/
    ├── REPORT.md                               # English report (renders on GitHub)
    ├── Particle_Accelerator_Report_EN.pdf      # English report (PDF)
    ├── latex/main.tex                          # LaTeX source of the English report
    ├── Memoria_Acelerador_Particulas_ES.pdf    # Original report (Spanish)
    ├── Presentacion_Acelerador_Particulas_ES.pdf
    └── images/                                 # Photos, renders and screenshots
```

To rebuild the English PDF: `cd docs/latex && pdflatex main.tex && pdflatex main.tex`.

## 👥 Team

| Name | GitHub |
|---|---|
| Miguel Méndez Santillanda | [@username](https://github.com/username) |
| Mohamad Abou Khalil | [@username](https://github.com/username) |
| Antonio Manuel Caliz García | [@username](https://github.com/username) |
| Eliseo Rodríguez Docampo | [@username](https://github.com/username) |
| Luis Jiménez Mora | [@username](https://github.com/username) |

Supervisor: Prof. Oresti Baños Legrán.

## 🙏 Acknowledgements

- The base 3D model of the ring was downloaded from the internet and adapted for four symmetrical acceleration stages. <!-- Add the link and author of the original model here, e.g. Thingiverse / Printables URL -->
- University of Granada — *Industrial Computing and Communications* course.
