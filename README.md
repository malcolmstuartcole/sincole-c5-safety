
Sincole C5 — Open-Source Active Collision Avoidance & Micro-EV Platform

Dedicated to Sir Clive Sinclair — Advancing accessible, weatherproof, and accident-free micro-mobility for everyone.
Live Open-Source Web App (Smiths Mini Speedo & AI Radar):
https://malcolmstuartcole.github.io/sincole-c5-safety/

1. Mission & Vision

In 1985, Sir Clive Sinclair envisioned a clean, affordable urban electric vehicle before battery density, brushless motors, and active sensors were ready. Sincole C5 carries that spirit forward—not for commercial profit, but as an open-source R&D safety platform designed to prevent collisions and save lives.
By demonstrating that real-time AI vision, IMU rollover sensing, and deterministic hardware fail-safes can reliably protect vulnerable road users, this project provides empirical, real-world safety evidence to:
1. Protect Existing E-Bike & Mobility Scooter Riders Today: Retrofits cleanly onto older 250W e-bikes, trikes, and mobility scooters via standard motor-controller brake cut-off / regenerative braking lines—keeping existing vehicles 100% road-legal.
2. Modernise Micro-EV Transport Legislation: Generates local black-box safety telemetry on UK roads to support updated regulations accommodating enclosed, lightweight urban micro-EVs (up to 1,000W and under 180 kg) equipped with mandatory active collision avoidance.
3. Scale to High-Risk Machinery: Adaptable to agricultural quad bikes (rollover and ditch prevention), warehouse forklifts, construction plant equipment, and marine craft.

2. Universal Plug-and-Play Compatibility

The perception system runs locally on a standard Android/iOS smartphone (index.html) connected over USB-C to an inexpensive ESP32-S3 microcontroller (sincole-reflex.ino):
• Existing E-Bikes & Trikes (250W UK EAPC Legal): Connects inline via a standard 2-pin or 3-pin Julet/Higo brake sensor Y-harness (galvanically isolated via a PC817 optocoupler). Cuts motor drive power and triggers regenerative braking automatically when an imminent hazard is detected—without altering motor wattage or legal classification.
• Mobility Scooters & Enclosed Micro-EVs: Interfaces with controller brake/throttle inhibit lines to provide progressive speed tapering around pedestrians, kerbs, and blind corners.
• Zero Proprietary Hardware Required: Uses the smartphone you already own with zero cloud servers, zero central tracking, and no remote kill-switches.

3. Three-Tier Deterministic Safety Architecture


Tier	Trigger Threshold	System Action
Zone 0: Clear
	Path clear	Normal rider control (100% allowed power cap).
Zone 1: Awareness
	TTC < 4.5s or Distance < 6.0m	Visual radar highlight & smooth acceleration ramp limiting (75% cap).
Zone 2: Speed Matching
	TTC < 2.8s or Distance < 3.5m	Audible chime & progressive power reduction / regenerative braking (35% cap).
Zone 3: Emergency Cut
	TTC < 1.2s, Distance < 1.5m, or Lateral Tilt > 22°	Immediate hardware motor cut-off & assisted braking (0% cap).

3. Three-Tier Deterministic Safety ArchitectureExport to Sheets
• 120 ms Hardware Watchdog: The smartphone streams an 8-byte binary heartbeat packet (with rolling counter and XOR checksum) at 20 Hz (50 ms). If the phone freezes, overheats, or unplugs, the ESP32-S3 triggers a safe-state motor cut-off within 120 ms.
• Manual Override Always Wins: Physical brake levers remain wired in parallel so human braking always takes priority, backed by a hold-to-override control for tight low-speed manoeuvres.

4. Repository Contents

• index.html — Complete single-file web application featuring real-time TensorFlow.js AI object detection, steering-angle corridor prediction, IMU rollover detection, local CSV black-box flight recorder, and selectable Smiths Classic Mini Speedometer / Cyber Radar skins.
• sincole-reflex.ino — Companion C++ firmware for the ESP32-S3 Reflex Guard & hardware watchdog.
• LICENSE — GNU General Public License v3.0.

5. Open-Source Licence (GNU GPLv3)

This project is free software released under the GNU General Public License v3.0 (GPLv3). Anyone is free to inspect, build, and improve this system—provided all derivative works remain permanently open and free to the public so safety technology can never be locked down or weaponised behind closed doors.