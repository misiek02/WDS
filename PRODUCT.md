# Product

<!-- impeccable:product-schema 1 -->

## Platform

desktop (Qt 6 Widgets, C++; built on Linux and Windows). Not web, iOS or Android.

## Users
Students who built the mobile robot ("KOTY") and test it. Typical scene: a laptop on a desk or on the lab floor next to the robot, read up close while the robot drives, mostly to check sensor values and whether data is arriving.

## Product Purpose
Ground-station dashboard for one mobile robot. The app opens a TCP server (port 8080) in the local network; the robot connects over Wi-Fi and streams a line of 9 numbers: acceleration X/Y, Sharp front distance, ToF left/right distances, position X/Y, angle, speed. Success: at a glance you can tell whether the robot is connected and what it is sensing.

## Operating Context
Used during hands-on testing sessions, alongside the robot itself. Values are read up close on a laptop screen, often while attention is split with the physical robot.

## Capabilities and Constraints
- Panels: speedometer (mm/s, 0–100), distance sensors (front 4–30 cm, left/right 2–200 cm), position X/Y [m] and angle [rad], 3D model of the robot (Qt3D, model file `assets/robot.obj`), acceleration chart (X/Y over the last 10 s, ±1 G view).
- Server start/stop toggle with a status indicator.
- UI languages: English, Polish, Japanese (menu with flag icons).
- Mars rover simulator page (2026-12-01): the simulator from ../Rover (`rover_sim`) connects to the same port and streams JSON-lines telemetry (protocol in Rover's README). The page shows a world map (pose, trail, A* route, lidar scan, mapped obstacles, recognised samples, other rovers), speed in m/s, lidar + 6 ToF sensors, detections (obstacles, samples), acceleration, the rover log, and a command line (autopilot, stop, pick up, any console command). The top bar switches between "Robot" and "Mars rover"; the page opens by itself when a simulator connects. The KOTY 9-number protocol still works.

## Brand Commitments
Project name in docs: "KOTY — program do sterowania robotem kotem" (repo name WDS). Authors: Michał Suski, Szymon Wesołowski.

## Evidence on Hand
- Robot 3D model: `assets/robot.obj` (exported from Autodesk).
- Language flag icons in `languages/`.
- No real telemetry recordings in the repo.

## Product Principles
1. Connection state first: whether data is flowing must be unmistakable.
2. Numbers read up close and fast; units always visible.
3. Restraint over spectacle: no sci-fi HUD costume, but not default grey Qt either.

## Design Commitment (2026-12-01)
The user chose the category standard on purpose: a dark telemetry dashboard (top bar, grid of panels, one blue accent), executed at the craft level of Foxglove Studio and Grafana. No neon/sci-fi HUD styling.
