---
version: 1
slug: "mainwindow-cpp"
primary_target: "mainwindow.cpp"
related_targets: ["canvas.cpp"]
---

# Surface: main dashboard window (MainWindow + Canvas)

Mode: Operate. Desktop Qt 6 Widgets window, default 1440x900, minimum ~1100x720.
Audience/job: students testing the robot up close on a laptop; check that data is arriving and read sensor values.
Constraint: no new features; visual style only. Behaviour of server toggle, signals and language menu stays.

## Direction contract
THESIS: The category standard on purpose: a dark telemetry dashboard at Foxglove/Grafana craft. Refuses the incumbent grey-Qt pile of LCDs and modal popups, and refuses sci-fi HUD glow.
OWN-WORLD: Cool near-black ground, slightly lifted panels with 1px borders and 8px radius, no shadows or glow. Inter for everything, tabular figures for data. One blue accent for primary action and value fills; series X blue, Y amber; green = server running, red = stopped. Muted grey-blue secondary text.
STORY: Glance at the top bar: is the server running. Glance at panels: speed, distances, pose, acceleration, robot model. Start/stop without a popup.
FIRST VIEWPORT: Top bar 56px: product name + subtitle left; status pill and primary Start/Stop button right. Below, a two-column grid with 12px gutters: left column (about 2/5) Speed gauge panel, Pose panel (X, Y, angle as three stat cells), Distance panel (top-view robot with front/left/right bars). Right column: Robot model 3D panel (larger), Acceleration chart panel.
FORM: canon (category standard), chosen by the user. seed: 1766101300729072
FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
