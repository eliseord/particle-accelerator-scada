# Node-RED SCADA

`flows.json` contains the complete Node-RED flow: serial communication with the Arduino, the dashboard, the login screen and the notifications.

## Installation

1. Install [Node.js](https://nodejs.org/) (LTS version).
2. Open a terminal **as administrator** and install Node-RED:

   ```bash
   npm install -g --unsafe-perm node-red
   ```

   The `--unsafe-perm` flag makes sure the native serial-port modules compile correctly.

3. Start Node-RED:

   ```bash
   node-red
   ```

4. Open the URL it prints (by default `http://127.0.0.1:1880/`) in your browser.
5. Install the three modules the flow uses from the menu (☰) → **Manage palette** → **Install**:
   - `node-red-dashboard`
   - `node-red-node-serialport`
   - `node-red-contrib-ui-led`

## Importing the flow

1. In the Node-RED editor, open the menu (☰, top right) → **Import**.
2. Select `flows.json` and click **Import**, then **Deploy**.
3. Open the **Arduino mega** serial-port configuration node and change the port to the one your Arduino uses. The flow is saved with `COM12` at **9600 baud**.
4. The dashboard is available at `http://127.0.0.1:1880/ui`.

## Dashboard

- **Login** screen with two roles: `admin` (full access, including the firing history chart) and `operario` (operator, history locked). The demo users are defined in the *Verificar login* function node — change them before using the flow outside a demo.
- **Level slider (1–20)** that sends `NIVEL:<n>` to the Arduino, plus **Armar/Desarmar** and **Parada de emergencia** buttons that send `ARMAR` and `EMERGENCIA`.
- **LEDs** for the four IR sensors and the armed state. They are driven by JSON status messages from the Arduino, for example:

  ```json
  {"sensores": [false, true, false, false], "armado": true, "modo": "auto", "nivel": 12}
  ```

  and firing events such as `{"evento": "disparo", "etapa": 2, "nivel": 12}`.
- **Firing history chart** (admin only) and **notifications** for each shot and when level 20 (maximum) or level 1 (minimum) is reached.
