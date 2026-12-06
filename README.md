# Automatisk vanningssystem

Én plante, én vanntank, én pumpe, sensorer, ESP32-S3 TFT og en web-/mobilapp.

```
ESP32-S3 (Zephyr)  ──MQTT──►  Mosquitto  ◄──MQTT──  Server (FastAPI + SQLite)  ◄──HTTP──  Web/mobil-app
 sensorer, pumpe, skjerm                              lagrer målinger, REST-API             web/
```

## Status (30.11.2026)

| Del | Status |
|---|---|
| Firmware (ESP32) | ✅ Bygger, er flashet og kjører på kortet |
| Skjerm | ✅ Viser målinger (liggende, 240×135) |
| Wi-Fi + MQTT | ✅ ESP32 kobler til via mobilt hotspot og sender data |
| Server + database | ✅ Kjører og lagrer målinger |
| Webapp | ✅ Viser data fra ekte ESP32 |
| Jordfuktighetssensor | ⏳ Neste steg: koble til og kalibrere |
| Vannivåsensor (SEN0715) | ⬜ Ikke koblet |
| AHT20 | ⬜ Ikke koblet (bekreft at vi har den) |
| Pumpe + TB6612FNG | ⬜ Ikke koblet |
| 3D-modeller | ⬜ Ikke startet |
| Montering og sluttest | ⬜ Ikke startet |

Hva vi har gjort steg for steg står i [docs/fremdrift.md](docs/fremdrift.md).

## Mappestruktur

```
vanningsystem/
├── firmware/                 ESP32-S3 – Zephyr RTOS + C
│   ├── CMakeLists.txt
│   ├── prj.conf              Zephyr-innstillinger (Wi-Fi, MQTT, skjerm …)
│   ├── app.overlay           Pinnekart (hvilke GPIO-er brukes til hva)
│   └── src/
│       ├── main.c            Starter modulene og kjører hovedløkken
│       ├── config/           app_config.h (alle innstillinger) + secrets.h (Wi-Fi)
│       ├── core/             Felles tilstand og hendelseskø
│       ├── sensors/          soil_sensor, water_level, aht20 (+ sensors.c som samler dem)
│       ├── actuators/        pump (TB6612FNG)
│       ├── control/          watering (auto, tidsplan, sikkerhet) og commands (fra appen)
│       ├── display/          TFT-skjermen (LVGL)
│       └── network/          wifi, mqtt_client og network-tråden
├── server/                   Python + FastAPI
│   ├── app/
│   │   ├── main.py           Starter serveren
│   │   ├── config.py         Innstillinger
│   │   ├── database.py       SQLite – målinger og vanningshistorikk
│   │   ├── mqtt_bridge.py    Tar imot data fra ESP32 og sender kommandoer
│   │   ├── routes.py         REST-API (/api/…)
│   │   └── models.py         Datamodeller for forespørsler
├── web/                      HTML, CSS, JavaScript (mobiltilpasset)
│   ├── index.html
│   ├── css/style.css
│   └── js/  api.js · chart.js · app.js
├── mosquitto/mosquitto.conf  MQTT-broker
├── cad/                      3D-modeller: vanntank, plantepotte, pumpeholder, elektronikkhus, base
└── docs/                     Fremdrift, koblingsskjema, MQTT-protokoll, utstyrsliste
```

## Kom i gang (Windows / PowerShell)

### 1. MQTT-broker (Mosquitto i Docker)

Start Docker Desktop, deretter:

```powershell
docker start mosquitto
```

(Containeren er satt opp med `listener 1883` og `allow_anonymous true`, samme som `mosquitto/mosquitto.conf`.)

### 2. Server + webapp

```powershell
cd server
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install -r requirements.txt
uvicorn app.main:app --host 0.0.0.0 --port 8000
```

Åpne <http://localhost:8000>. Fra mobilen: `http://<PC-ens-IP>:8000`, og velg «Legg til på hjemskjerm».
(Windows-brannmuren må tillate port 8000 og 1883 på privat nettverk.)

### 3. Firmware (ESP32-S3)

Bruker Zephyr-oppsettet i `D:\zephyr-esp32s3` (Zephyr v4.4.0). Fordi Zephyr ligger på D: og
prosjektet på C:, peker `D:\zephyr-esp32s3\vanningsystem` (en junction) til `firmware\`-mappen.

Første gang: kopier `firmware\src\config\secrets.example.h` til `secrets.h` og fyll inn Wi-Fi + IP til PC-en.

**Wi-Fi-krav:**
- ESP32-S3 støtter bare **2,4 GHz**. `student-FoU` sender bare på 5 GHz der vi har testet, og eduroam/uia.no krever innlogging, så ingen av dem fungerer.
- Vi bruker **mobilt hotspot** (iPhone: slå på «Maksimer kompatibilitet»).
- PC-en og ESP32-en må være på samme nett. `MQTT_BROKER_IP` = PC-ens IP på det nettet (`ipconfig`). Den endrer seg når du bytter nett.

```powershell
cd D:\zephyr-esp32s3
.venv\Scripts\Activate.ps1
west build -b adafruit_feather_esp32s3_tft/esp32s3/procpu -d build-vanning vanningsystem
west flash -d build-vanning --esp-device COM3
west espressif monitor -d build-vanning
```

Finner ikke PC-en kortet (ingen COM-port)? Sett det i nedlastingsmodus: hold **BOOT**, trykk **RESET**, slipp **BOOT**.
Etter flashing: trykk **RESET** én gang for å starte programmet.

Første gang: kalibrer jordfuktighetssensoren (se `docs/koblingsskjema.md`).

## Funksjoner

| Funksjon | Hvor |
|---|---|
| Automatisk vanning når jorden er tørr | `firmware/src/control/watering.c` |
| Manuell vanning fra mobil/web | `web/` → `/api/water` → MQTT `vanning/cmd` |
| Tidsplan (eget intervall i timer og minutter) | `watering.c` + innstillinger i appen |
| Jordfuktighet, temperatur, luftfuktighet | `firmware/src/sensors/` |
| Varsel ved lavt vannivå / planten trenger vann | ESP32-hendelser + `routes.py` + nettleservarsler |
| Målinger på ESP32-skjermen | `firmware/src/display/` |
| Lagring av målinger og historikk | `server/app/database.py` |
| Sikkerhetsstopp (lavt vann, sensorfeil, maks pumpetid) | `watering.c` |
# IKT-225-vanningssystem-prosjekt
