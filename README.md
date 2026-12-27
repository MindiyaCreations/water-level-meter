# 🌊 Novel Method to Measure Fluid Levels

> A fluid-level sensor that measures **buoyancy with a load cell** instead of touching the liquid — rugged, low-cost, and safe in corrosive, flammable or dirty environments where ultrasonic, pressure and capacitive sensors struggle. It grew into a **self-powered IoT weather + water-level station** that logged live data to the cloud. **🥉 3rd Place — Junior Inventor of the Year (IESL) 2019** and **3rd Place — Sahasak Nimavum (Sri Lanka Inventors Commission) 2019.**

![Award](https://img.shields.io/badge/🥉_3rd_Place-Junior_Inventor_of_the_Year_(IESL)_2019-CD7F32) ![Award](https://img.shields.io/badge/🥉_3rd_Place-Sahasak_Nimavum_2019-CD7F32) ![School](https://img.shields.io/badge/Royal_College-Colombo-002147)

![Load cell](https://img.shields.io/badge/Load_Cell_+_HX711_24--bit_ADC-blue) ![Buoyancy](https://img.shields.io/badge/Buoyancy_Sensing-blue) ![Arduino](https://img.shields.io/badge/Arduino-blue?logo=arduino&logoColor=white) ![GSM](https://img.shields.io/badge/GSM%2FGPRS-blue) ![ThingSpeak](https://img.shields.io/badge/ThingSpeak_IoT-blue) ![EAGLE](https://img.shields.io/badge/PCB_in_EAGLE-blue)

<p align="center">
  <img src="images/concept_diagram.png" alt="Concept: a sealed 5 kg pipe hangs from a load cell inside a larger perforated pipe; buoyancy from the fluid reduces the measured weight" width="520">
</p>

---

## The idea

Fluid levels in rivers, wells, tanks and fuel/chemical containers are usually measured with **ultrasonic, pressure, capacitive or resistive** sensors. Each struggles somewhere: ultrasonics are fooled by foam and vapour, electrical probes corrode or spark near flammable fluids, and most are unreliable on shaky surfaces or in dirty water.

The novelty here is to measure **level through buoyancy**:

- A **sealed pipe** (a ~2.5″ Ø, ~66″ S-lon pipe filled with concrete so it weighs **~5 kg**, steel rods keeping it centred) hangs from a **load cell**.
- It sits inside a **larger perforated pipe** fixed to the tank floor or riverbed, so fluid flows in freely but waves and debris are shielded.
- As the fluid rises, it pushes up on the submerged length of the sealed pipe. The **apparent weight at the load cell drops in proportion to the fluid level** — so a single weight reading gives the level.

Because only an inert sealed pipe is ever in the liquid, **all the electronics stay dry and out of contact** — the property that makes it corrosion-, hazard- and dirt-tolerant.

> **Why it matters:** the concept came from a field trip to the **Kukuleganga run-off-river hydro power station**, where engineers explained that river level must be tracked accurately and fast — both to maximise power generation and to give early warning of floods.

## Goals

Build a level sensor that is **accurate, rugged, electrically non-contact, corrosion/hazard resistant, low-cost, self-powered, and able to work even in dirty rivers**.

## From a sensor to a self-powered IoT station

To prove the method in the field it was built into a complete **environmental monitoring station** that runs unattended and reports to the cloud:

| | |
|---|---|
| ![Load-cell level sensor pipe during field testing](images/level_sensor_field.jpg) | ![Full weather station mast with anemometer, wind vane and enclosure](images/weather_station_mast.jpg) |
| *The buoyancy level-sensor pipe (with a tap for controlled fill during calibration).* | *The station: anemometer, wind vane, electronics enclosure and the level pipe at the base.* |

**What it senses**

- **Water level** — load cell read through an **HX711 24-bit ADC**.
- **Wind speed** — reed-switch anemometer (2.4 km/h per pulse), with gust tracking.
- **Wind direction** — 16-point analog wind vane.
- **Rainfall** — tipping-bucket rain gauge (0.2794 mm per tip).
- **Backup & housekeeping** — ultrasonic level backup (NewPing), battery voltage and ambient light (LDR) monitoring, since the station is **self-powered**.

**How it reports**

- An **Arduino** aggregates one-minute averages, then a **GSM/GPRS modem** (AT-command driven) uploads them over cellular — no Wi-Fi needed in the field — to the **ThingSpeak** IoT cloud.
- A small **PHP endpoint** ([`server/upload.php`](server/upload.php)) shows an alternate path that pushes device status to a Firebase realtime database.

<p align="center">
  <img src="images/deployed_at_water_body.png" alt="Station deployed over a reservoir, reading live data on a phone" width="320">
</p>

## Calibration & results

Load-cell reading was calibrated against known fluid levels. The relationship is **almost perfectly linear**:

<p align="center">
  <img src="images/calibration.png" alt="Fluid level vs load-cell reading — linear fit, R-squared 0.9995" width="560">
</p>

> **R² = 0.9995** across the full range — a clean straight-line fit, so level can be recovered from the weight reading with a simple linear calibration.

The station then ran in the field and logged real readings to ThingSpeak; a sample export of **~686 time-stamped records** (wind, direction, level, rainfall, battery) is in [`data/thingspeak_log_2019.csv`](data/thingspeak_log_2019.csv).

## Electronics

- Sensor front-end built around the **HX711** load-cell amplifier/ADC, plus conditioning for the anemometer, vane, rain gauge and battery/LDR inputs.
- Custom **PCB designed in EAGLE**, taken through **two revisions** (`Final` → `FinalV2`) — source in [`hardware/eagle/`](hardware/eagle), with a schematic print in [`hardware/schematic_print.pdf`](hardware/schematic_print.pdf).

## 🏆 Recognition

- 🥉 **3rd Place — Junior Inventor of the Year 2019**, organized by the **Institution of Engineers, Sri Lanka (IESL)**.
- 🥉 **3rd Place — Sahasak Nimavum 2019**, organized by the **Sri Lanka Inventors Commission**.
- Developed at **Royal College, Colombo**.

## What I learned

- **A different physical principle can beat a better sensor.** Measuring weight instead of the surface sidesteps the exact conditions (foam, vapour, corrosion, dirt) that defeat conventional level sensors.
- **Calibrate, then trust the data.** An R² of 0.9995 meant the rest of the system could lean on a simple linear model.
- **"Self-powered + cellular" is what makes a field instrument real.** Battery/solar budgeting and GSM upload turned a bench demo into something that survives unattended by a river.

## 📂 Repository contents

- [`firmware/weather_station/`](firmware/weather_station) — the full station firmware: sensor sampling, one-minute averaging, and GSM/GPRS upload to ThingSpeak
- [`firmware/HX711_basic_example/`](firmware/HX711_basic_example) — minimal load-cell read, the sensing core of the method
- [`server/upload.php`](server/upload.php) — PHP endpoint for the Firebase upload path
- [`hardware/`](hardware) — EAGLE PCB source (two revisions) and a schematic print
- [`data/`](data) — a sample of the real ThingSpeak log
- [`images/`](images) — concept diagram, calibration plot and field photos

> **Note:** API keys and database secrets have been replaced with placeholders (`[THINGSPEAK_WRITE_API_KEY]`, `[FIREBASE_DB_SECRET]`) in the published code.
