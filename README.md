# Al-Ankabut V2.0 — Legged Fire-Fighting Robot (KRPAI Berkaki 2018)

Source code, mechanical designs, and development notes of **Al-Ankabut V2.0**, the hexapod fire-fighting robot of Universitas Negeri Padang (UKRO KM UNP) for the **Kontes Robot Pemadam Api Indonesia (KRPAI) – Legged Division**, Kontes Robot Indonesia (KRI) 2018.

> **Result:** 1st place, KRPAI Berkaki, KRI Regional I 2018 (Universitas Riau, 26–28 April 2018).
> Source: [robotikindonesia.com – KRI Regional 1 2018](https://www.robotikindonesia.com/2019/03/melihat-kri-regional-1-2018-di.html)

The files are published **as they were written during the competition** (2018). Code was not modified, refactored, or cleaned up; comments and identifiers are partly in Minangkabau/Indonesian.

## Robot overview

| Item | Description |
|---|---|
| Mechanism | Hexapod, 6 legs × 3 DOF = 18 servos |
| Actuators | Dynamixel AX-18A smart servos (11 V) |
| Controllers | Arduino Mega 2560 (sensing, navigation, decision) + OpenCM (Dynamixel / leg control) |
| Fire detection | **TPA81 8-pixel thermal array sensor**, UVTron, flame sensor array |
| Navigation | SRF05 ultrasonic ×6, Sharp IR distance sensors, CMPS03 compass, line sensors |
| Locomotion | Inverse kinematics per leg (`IK(...)`), gait primitives: stand, forward, backward, turn, rotate CW/CCW, side-step |
| Mission | Navigate a maze-like arena, detect and extinguish a candle flame, return home |

## Repository structure

```
PROGRAM/
  Al-Ankabut V1.0/        earlier version: main sketch, Dynamixel serial libraries, IK header, sensor test
  Al-Ankabut V2.0/
    Program_KRPAI_2018__Part_1_*   leg control on OpenCM (gait + inverse kinematics)
    Program_KRPAI_2018__Part_2_*   sensing and navigation logic (wall following, room detection, compass)
    Program_KRPAI_2018__Part_3_*   additional module
    BASITUNGKIN PROJECT/           parallel development branch of the program
    tpa81_2/, Baco_Flame/, Kompas CMPS03/, SharpIR/, ping_parallax/, read_data/
                                   individual sensor test sketches
REVISIONS/                 later revisions of the OpenCM leg-control program
  Program_KRPAI_2018__Part_1_OpenCM/            (contains Revisi_IK inside)
  Program_KRPAI_2018__Part_1_OpenCM_Revisi_IK/  inverse-kinematics revision
  Program_KRPAI_2018__Part_1_OpenCM_Revisi_IK__es_/  further IK revision
DESIGN/                    AutoCAD drawings (body, waist frame for CNC, wings, sensor mount, compass, laser-cut parts)
NOTE/                      development notes: problems to solve, movement tuning, room-detection logic
```

Several folders contain near-duplicate versions of the same sketch. They are kept on purpose to show how the program evolved.

## Not included

- Team photos and competition proposals (personal data of team members)
- Third-party reference papers
- CAD backup, lock, and temporary files

## Team

Developed by the UKRO KM UNP KRPAI team, 2018.

- _Team members and roles: to be added_
- **My role:** _to be added_

Third-party libraries included in the folders (e.g. `DynamixelSerial`, `TPA81`) belong to their original authors.

## Relation to my current interests

The TPA81 thermal array used here for flame localisation was my first contact with **thermal sensing on a mobile robot**. My current research interest extends this to thermal–RGB camera fusion for victim detection in search-and-rescue robots (see [checkboard-calibration](https://github.com/jannaput/checkboard-calibration)).
