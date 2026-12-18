# Particle Accelerator — Final Report

**Industrial Computing and Communications (Informática y Comunicaciones Industriales)**

Bachelor's Degree in Industrial Electronics Engineering — University of Granada

**Authors:** Miguel Méndez Santillanda, Mohamad Abou Khalil, Antonio Manuel Caliz García, Eliseo Rodríguez Docampo and Luis Jiménez Mora

> English translation of the original Spanish report ([`Memoria_Acelerador_Particulas_ES.pdf`](Memoria_Acelerador_Particulas_ES.pdf)). Where the original report differed from the final firmware and Node-RED flow included in this repository (firing-time units and some dashboard controls), this translation has been corrected to describe the final code.

## Contents

1. [Idea](#1-idea)
2. [Design and purpose of the model](#2-design-and-purpose-of-the-model)
3. [System assembly](#3-system-assembly)
4. [SCADA](#4-scada)
5. [Conclusion](#5-conclusion)

---

## 1. Idea

### General concept

The core idea of the project is the design, construction and implementation of a supervisory control and data acquisition (SCADA) system applied to a small-scale electromagnetic particle accelerator, based on the physical principle of the coilgun.

The project brings together two complementary technological areas:

- **Electromechanical hardware:** generates the acceleration of the ball by means of pulsed magnetic fields.
- **Supervision and control software:** monitors every system variable in real time, allows the operating parameters to be adjusted remotely, and displays the behaviour of the device through a professional graphical interface.

### Main objective

The central goal is to develop a working SCADA platform using **Node-RED** as the visual programming tool, communicating bidirectionally with an **Arduino Mega 2560** microcontroller.

The platform must make it possible to:

- Monitor the system state in real time (ball detection at each stage and armed state).
- Control the critical firing parameter: the firing level (1–20), which sets how the coils are pulsed.
- Display the data on a historical data chart.
- Ensure operator safety through arm/disarm mechanisms and an emergency stop.

### Physical principle

The accelerator works on the principle of electromagnetic induction. A strategically positioned coil generates a strong magnetic field when an electric current flows through it; this current is switched by a MOSFET transistor driven with pulses from the Arduino.

As the ball approaches the centre of the coil, the magnetic field exerts an attractive force that accelerates it.

The exact moment at which the coil is switched on and off is critical: if the pulse is cut off just as the ball reaches the geometric centre of the coil, the ball is launched at the highest possible speed; if the coil stays energised longer than necessary, the magnetic field acts as a brake and greatly reduces the efficiency of the system.

### Control variable: the firing level

The strength of each shot is controlled through the average current in the coil, by varying the switching frequency. Every time a sensor detects the ball, the corresponding coil is energised during a fixed **firing window of 15 ms**, and that window is divided into a number of pulses. With many short pulses, the inductance of the coil prevents the current from reaching its maximum value, which reduces the magnetic field and therefore the acceleration of the projectile. With a single pulse, the coil stays on for the whole window and the field is at its strongest.

The operator chooses a **level from 1 to 20** from the SCADA, and the Arduino converts it into the number of pulses:

| Level | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| **Pulses in 15 ms** | 500 | 450 | 400 | 350 | 300 | 250 | 200 | 150 | 100 | 75 |

| Level | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
|---|---|---|---|---|---|---|---|---|---|---|
| **Pulses in 15 ms** | 50 | 35 | 25 | 15 | 10 | 7 | 5 | 3 | 2 | 1 |

Level 1 corresponds to a switching frequency of about 33.3 kHz (slowest shot) and level 20 to a single continuous pulse, 0 Hz (fastest shot).

### Rationale and interest of the project

The project was motivated by several academic and technical reasons:

- **Technology integration:** we wanted to combine power electronics, microcontroller programming, serial communication and, above all, SCADA interface development in a single working system.
- **Practical application of theory:** the device puts into practice principles of electromagnetism, pulsed coil control, data acquisition and industrial communication — concepts we had previously covered in lectures and applied in lab sessions.
- **Scalability:** the hardware/software architecture can be adapted to larger systems, multiple acceleration stages, or different types of sensors and actuators. In our case it is simply a proof-of-concept demonstration.
- **Operational safety:** a SCADA system keeps the operator away from the danger zone while the device is running, with every parameter controlled from a remote interface.
- **Logging and analysis:** storing historical data makes it possible to study the behaviour of the system, optimise parameters and document experimental results.

### System components

The system is made up of the following functional blocks:

**Arduino Mega 2560 microcontroller** — runs the low-level control logic, reads the sensors and communicates with the SCADA over a serial protocol.

<p align="center">
  <img src="images/04-arduino-mega-wiring.jpg" width="45%" alt="Arduino Mega wired to the circuit">
  <img src="images/05-arduino-mega-board.jpg" width="45%" alt="Arduino Mega 2560 board">
</p>
<p align="center"><em>Two real images of the Arduino model used.</em></p>

**Digital infrared sensors** — detect the presence of the ball in the firing zone by means of reflected infrared light.

<p align="center"><img src="images/06-ir-sensor.jpg" width="35%" alt="Infrared sensor"></p>

**IRLZ44N MOSFET transistor** — acts as a solid-state switch to handle the high currents flowing through the coil.

<p align="center">
  <img src="images/02-mosfet-irlz44n.jpg" width="30%" alt="IRLZ44N MOSFET">
  <img src="images/03-mosfet-breadboard.jpg" width="45%" alt="MOSFET on the breadboard">
</p>

**Electromagnetic coil** — the actuator that converts electrical energy into a magnetic field to accelerate the ball. We used copper wire with a diameter of 0.50 mm.

<p align="center"><img src="images/07-copper-wire.jpg" width="35%" alt="Copper wire"></p>

The electromagnetic coils were wrapped in insulating tape for two reasons. First, the tape acts as an electrical insulation barrier that prevents short circuits between turns if the wire's enamel insulation is damaged during winding or by the vibrations produced by the firing pulses. Second, it holds the winding together and keeps it compact. The result can be seen in the image below:

<p align="center"><img src="images/08-coil-taped.jpg" width="35%" alt="Coil wrapped in insulating tape"></p>

**Power supply** — provides the current needed to run the system.

<p align="center">
  <img src="images/09-power-supply.jpg" width="40%" alt="Bench power supply">
  <img src="images/10-power-supply-photo.jpg" width="40%" alt="Power supply used in the project">
</p>

**Flyback diode** — protects the MOSFET from the reverse voltage generated by the coil when it is switched off.

<p align="center">
  <img src="images/11-flyback-diodes.jpg" width="35%" alt="Flyback diodes">
  <img src="images/12-flyback-diode-symbol.png" width="35%" alt="Flyback diode symbol">
</p>

**Resistors:**

<p align="center"><img src="images/13-resistor-150.jpg" width="35%" alt="150 Ω resistor"></p>

- **150 Ω resistor** — limits the current flowing into the MOSFET gate from the Arduino's output pin. It protects the microcontroller output, prevents current spikes and smooths the switching.

<p align="center"><img src="images/14-resistor-10k.jpg" width="35%" alt="10 kΩ resistor"></p>

- **10 kΩ resistor** — acts as a pull-down resistor. It keeps the gate tied to ground when the Arduino is not sending a signal, which prevents accidental activations, unwanted firing and electrical noise.

---

## 2. Design and purpose of the model

The model was designed and 3D-printed to integrate all the mechanical and electromagnetic elements of the small-scale particle accelerator.

<p align="center">
  <img src="images/15-model-3d-render.png" width="40%" alt="3D render of the model">
  <img src="images/16-model-printed.jpg" width="40%" alt="Printed model">
</p>

### 2.1 Outer ring

The outer circular structure forms the track along which the metal ball travels.

<p align="center"><img src="images/17-outer-ring.png" width="40%" alt="Outer ring"></p>

**Functions:** guide the projectile, keep it on a fixed path, reduce deviations and make sure the ball passes correctly through the centre of the coils. The circular geometry allows multiple acceleration stages on a closed path.

### 2.2 Outer cylindrical supports

The rings or cylinders distributed around the circumference hold the electromagnetic coils.

<p align="center">
  <img src="images/18-coil-supports-1.png" width="40%" alt="Coil supports, view 1">
  <img src="images/19-coil-supports-2.png" width="35%" alt="Coil supports, view 2">
</p>

**Function:** they fix the coils in place, keep them aligned and prevent them from moving during the electromagnetic pulses. They concentrate the magnetic field around the ball's path and guarantee a uniform distance between coil and projectile.

### 2.3 Central sensor supports

The structures on the inside of the ring were designed to hold the infrared sensors.

<p align="center">
  <img src="images/20-sensor-supports-1.png" width="35%" alt="Sensor supports, view 1">
  <img src="images/21-sensor-supports-2.png" width="35%" alt="Sensor supports, view 2">
</p>

**Functions:** detect the presence of the ball, synchronise firing and determine the position of the projectile.

The sensors ensure that the system only energises the coils when the ball is in the right position.

### 2.4 Symmetrical layout

<p align="center"><img src="images/22-symmetric-layout.png" width="35%" alt="Symmetrical layout"></p>

Coils and sensors were distributed evenly around the structure in order to balance the acceleration stages, maintain dynamic stability and make future extensions of the system easier.

### 2.5 3D-printed manufacturing

3D printing allowed us to make custom parts, reduce costs, modify the design quickly and adapt the support to the needs of the project.

The model was printed in PLA filament because of its low cost, ease of printing and good mechanical stiffness. This material provides electrical insulation and withstands the operation of the system well, since the coils work with short pulses that prevent excessive heating.

---

## 3. System assembly

### 3.1 Preparing the model

<p align="center">
  <img src="images/23-coil-prototype-1.jpg" width="45%" alt="Coil wound on a 3D-printed support">
  <img src="images/24-coil-prototype-2.jpg" width="45%" alt="Coil wound on a 3D-printed support, close-up">
</p>

First, the circular structure that would physically support the electromagnetic coils and the path of the metal ball was 3D-printed. The model was taken from the internet and adapted so that the four acceleration stages could be placed symmetrically.

<p align="center"><img src="images/25-printed-ring.jpg" width="35%" alt="Printed ring"></p>

### 3.2 Making the coils

The 0.50 mm enamelled copper wire was cut into four equal sections (25 m each) to make the electromagnetic coils.

<p align="center"><img src="images/26-copper-wire-cut.jpg" width="35%" alt="Copper wire cut into sections"></p>

Each coil was wound by hand around the supports of the model (400–500 turns per coil).

<p align="center"><img src="images/27-winding-coils.jpg" width="45%" alt="Winding the coils by hand"></p>

We tried to keep the same number of turns, a compact distribution and a uniform geometry, so that all stages of the accelerator generate similar magnetic fields.

### 3.3 Insulation and fixing

Once wound, the coils were wrapped in insulating tape / duct tape to prevent mechanical movement, improve compactness and avoid short circuits between turns. The coils were then permanently fixed to the 3D-printed structure.

<p align="center"><img src="images/28-coils-taped-on-ring.jpg" width="40%" alt="Taped coils on the ring"></p>

### 3.4 Electrical wiring

The leads of each coil were connected to the power circuit with conductor wires.

<p align="center">
  <img src="images/29-mosfet-schematic.png" width="40%" alt="Power stage schematic">
  <img src="images/30-power-circuit.jpg" width="40%" alt="Power circuit on the breadboard">
</p>

Switching was done with IRLZ44N MOSFET transistors, which control the current flowing to the coils according to the commands sent by the Arduino Mega 2560.

### 3.5 Installing the sensors

Digital infrared sensors were placed in the detection zone of the metal ball.

<p align="center"><img src="images/31-ir-sensor-mounted.jpg" width="30%" alt="Infrared sensor mounted on the ring"></p>

These sensors detect the presence of the projectile and send the corresponding signal to the Arduino to coordinate the electromagnetic firing.

### 3.6 Integrating the control system

The Arduino Mega 2560 was connected to the computer over USB serial communication.

<p align="center"><img src="images/32-full-assembly.jpg" width="60%" alt="Complete assembly"></p>

It was then integrated with Node-RED to provide supervision, data acquisition, remote control and real-time visualisation through the SCADA system.

<p align="center"><img src="images/33-dashboard-first-test.png" width="60%" alt="First dashboard test"></p>

### 3.7 Functional tests

Finally, firing tests were carried out while varying the firing level, that is, the way the coils are pulsed during each shot.

During these tests we verified correct ball detection, coil activation, communication between Arduino and Node-RED, and the response of the SCADA system.

---

## 4. SCADA

We chose **Node-RED** to build the SCADA because it is simple and modern. It is made up of many small modular programs. Node-RED acts as the link between the Arduino and the SCADA, while its **Dashboard** module provides the final interface that the SCADA operator sees and uses (similar to a window in InTouch).

### Steps followed

**1. Install Node.js.**

<p align="center"><img src="images/34-nodejs-download.png" width="60%" alt="Node.js download page"></p>

**2. Install the required packages** from the computer's terminal (cmd):

```bash
npm install -g --unsafe-perm node-red
```

This command downloads the application. The `--unsafe-perm` flag was needed to make sure the native serial-port modules compiled correctly.

```bash
npm install -g node-red-node-serialport
```

This installs the serial-port module (communication with the Arduino).

```bash
npm install -g node-red-dashboard
```

This installs the dashboard module (buttons, visual indicators). The LED indicators used in our dashboard also require the `node-red-contrib-ui-led` module.

**3. Start Node-RED** by running `node-red` in the terminal. This creates a local server on the computer through which the Arduino and Node-RED communicate.

<p align="center"><img src="images/35-node-red-terminal.png" width="60%" alt="Node-RED starting in the terminal"></p>

**4. Open the editor.** Node-RED prints a URL (by default `http://127.0.0.1:1880/`) where the information flow is shown — it is a web-based SCADA. Pasting the link into the browser opens the following:

<p align="center"><img src="images/36-node-red-editor.png" width="70%" alt="Node-RED editor"></p>

This window is the *flow*, where the SCADA is programmed; in other words, it is where everything is designed. Programming is done with blocks (called *nodes*) that are dragged in from the left-hand panel.

The nodes are grouped into several categories:

- **Input nodes:** receive data from outside.
- **Output nodes:** send data to the outside.
- **Function nodes:** process and transform messages (filter, modify, calculate, make decisions).
- **Dashboard nodes:** build the visual interface (buttons, charts, gauges, LEDs, sliders).
- **Network nodes:** allow network communication; we did not use them because the connection is over USB, not Wi-Fi.
- **Storage nodes:** read or save a log of the data.
- **Parser nodes:** convert between formats (JSON, XML, CSV, HTML, …).

**5. Build the flow.** We added serial inputs and outputs and configured them for our Arduino (9600 baud).

<p align="center"><img src="images/37-flow-serial-nodes.png" width="70%" alt="Flow with serial nodes"></p>

Next we built the dashboard. It has two tabs: a **Login** tab and the main **Acelerador_Particulas** tab, which is divided into three groups:

- `Monitor`
- `Control_Principal` (main control)
- `Estado_Sistema` (system status)

They can be edited in the *Layout* section at the top right.

<p align="center"><img src="images/38-dashboard-layout.png" width="55%" alt="Dashboard layout editor"></p>

**6. Add the nodes.** The flow has four parts.

*Data from the Arduino to the dashboard*

- **Serial In (`Entrada_Arduino`)** — receives the lines sent by the Arduino over USB serial at 9600 baud.

  <img src="images/39-node-serial-in.png" width="260" alt="Serial In node">

- **JSON filter (`function_antes`)** — only lets through lines that start with `{`, that is, JSON messages, and ignores any other text printed by the Arduino.
- **JSON parser** — converts those text messages into JavaScript objects that Node-RED can process.

  <img src="images/41-node-json.png" width="260" alt="JSON node">

- **Events/Status switch** — separates messages that report an event (such as a shot being fired) from regular status messages.

  <img src="images/42-node-switch.png" width="260" alt="Switch node">

- **Update Dashboard (function)** — takes the status data (state of the four sensors and whether the system is armed) and sends it to the corresponding LED indicators.
- **Debug** — shows the firing events in the Node-RED sidebar.

  <img src="images/44-node-debug.png" width="200" alt="Debug node">

*Commands from the dashboard to the Arduino*

- **Level slider (`Slider_Nivel`)** — selects the firing level from 1 to 20.

  <img src="images/45-node-slider-level.png" width="200" alt="Level slider node">

- **Format level (`Formatear_Tiempo`, function)** — keeps the slider value between 1 and 20 and turns it into the command `NIVEL:<level>`.

  <img src="images/46-node-format-time.png" width="260" alt="Format level node">

- **ARM/DISARM button** — sends the `ARMAR` command (safety interlock).

  <img src="images/47-node-arm-button.png" width="260" alt="Arm/disarm button node">

- **EMERGENCY STOP button** — sends the `EMERGENCIA` command.

  <img src="images/48-node-emergency.png" width="260" alt="Emergency stop node">

- **Add newline** — appends `\n` to the end of each command so the Arduino knows where the message ends.

  <img src="images/43-node-add-newline.png" width="260" alt="Add newline node">

- **Serial Out (`Arduino_Serial_Out`)** — sends the commands to the Arduino.

  <img src="images/40-node-serial-out.png" width="260" alt="Serial Out node">

*Indicators, history and notifications*

- **Sensor LEDs (S1–S4)** — one virtual LED per acceleration stage, which lights up when that stage's IR sensor detects the ball.
- **System Armed LED** — lights up red when the system is ready to fire.

  <img src="images/49-node-leds.png" width="320" alt="LED indicator nodes">

- **Chart filter (`Filtrar_Disparos_Gráfica`, function)** — passes each firing event to the history chart, only when the logged-in user is an administrator.
- **Firing History (chart)** — step line chart of the level of each shot over the last hour.

  <img src="images/50-node-chart.png" width="260" alt="Chart node">

- **Generate notifications (function)** — raises a warning when the level reaches its maximum (20), an information message when it reaches its minimum (1), and a notification for every shot with its stage and level. Flags prevent the same notification from being repeated.

  <img src="images/51-node-notifications-fn.png" width="320" alt="Generate notifications node">

- **Notifications** — shows these messages as pop-up notifications in the top right corner of the dashboard.

  <img src="images/52-node-notifications.png" width="260" alt="Notifications node">

*Access control*

- **Login** — creates the login screen shown below.

  <img src="images/53-node-login.png" width="200" alt="Login node"> <img src="images/54-login-screen.png" width="220" alt="SCADA login screen">

- **Verify login** — checks the credentials against two users with different roles: *admin* and *operario* (operator). If they are incorrect, an "incorrect credentials" error is shown and access is denied.

  <img src="images/55-node-verify-login.png" width="260" alt="Verify login node">

- **Change tab and lock** — after a successful login, switches to the main tab; for the operator role, the firing history is locked behind a "no access to history" message.

  <img src="images/56-node-tab-lock.png" width="260" alt="Change tab and lock nodes">

**7. Connect everything.** The finished flow should look like this:

<p align="center"><img src="images/57-full-flow.png" width="85%" alt="Complete Node-RED flow"></p>

**8. Final dashboard:**

<p align="center"><img src="images/58-final-dashboard.png" width="85%" alt="Final SCADA dashboard"></p>

---

## 5. Conclusion

This project allowed us to bring together, in a practical way, several fundamental concepts of electronic engineering, automation and industrial control in a single working system. By designing a small-scale electromagnetic particle accelerator, we applied our knowledge of pulsed coil control, digital sensors, data acquisition and SCADA industrial supervision.

Using an Arduino Mega 2560 together with Node-RED, we implemented a control architecture capable of supervising the system in real time, changing operating parameters remotely and displaying the complete state of the process through an industrial graphical interface. In this way, we reproduced the basic operation of a modern industrial automation environment based on communications, telemetry and remote control.

The project also helped us understand the importance of key aspects of real industrial systems, such as event synchronisation, operational safety, protection of power circuits, alarm management and the interaction between hardware and software.

Finally, this work shows how accessible, low-cost technologies can be used to develop complex industrial control systems, providing a scalable platform that can be extended with future improvements, further automation and advanced supervision applications.
