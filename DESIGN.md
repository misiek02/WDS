---
name: KOTY
description: Dark telemetry dashboard for one mobile robot, native Qt 6 Widgets.
colors:
  ground: "#101216"
  bar: "#15171c"
  panel: "#191c22"
  panel-raised: "#21252c"
  raised-hover: "#2a2f38"
  border: "#2a2f37"
  track: "#2c313a"
  grid: "#24282f"
  text: "#e3e6ec"
  text-muted: "#8d96a5"
  text-faint: "#5d6572"
  accent: "#4c8dff"
  accent-hover: "#669eff"
  series-x: "#4c8dff"
  series-y: "#f0a43c"
  ok: "#3cb786"
  stopped: "#e55356"
typography:
  readout:
    fontFamily: "Inter"
    fontSize: "22px"
    fontWeight: 600
    fontFeature: "tnum"
  app-name:
    fontFamily: "Inter"
    fontSize: "16px"
    fontWeight: 600
  title:
    fontFamily: "Inter"
    fontSize: "13px"
    fontWeight: 600
  body:
    fontFamily: "Inter"
    fontSize: "13px"
    fontWeight: 400
  status:
    fontFamily: "Inter"
    fontSize: "13px"
    fontWeight: 500
  meta:
    fontFamily: "Inter"
    fontSize: "12px"
    fontWeight: 400
  axis:
    fontFamily: "Inter"
    fontSize: "11px"
    fontWeight: 400
    fontFeature: "tnum"
rounded:
  sm: "4px"
  md: "6px"
  lg: "8px"
  full: "9999px"
spacing:
  xs: "4px"
  sm: "8px"
  md: "12px"
  lg: "16px"
  xl: "20px"
  xxl: "24px"
components:
  button-primary:
    backgroundColor: "{colors.accent}"
    textColor: "#ffffff"
    rounded: "{rounded.md}"
    padding: "7px 16px"
  button-primary-hover:
    backgroundColor: "{colors.accent-hover}"
  button-secondary:
    backgroundColor: "{colors.panel-raised}"
    textColor: "{colors.text}"
    rounded: "{rounded.md}"
    padding: "7px 16px"
  button-secondary-hover:
    backgroundColor: "{colors.raised-hover}"
  button-secondary-pressed:
    backgroundColor: "{colors.border}"
  button-danger:
    backgroundColor: "transparent"
    textColor: "{colors.text}"
    rounded: "{rounded.md}"
    padding: "7px 16px"
  button-danger-hover:
    textColor: "{colors.stopped}"
  topbar-menu:
    backgroundColor: "transparent"
    textColor: "{colors.text-muted}"
    rounded: "{rounded.md}"
    padding: "6px 24px 6px 10px"
  topbar-menu-hover:
    backgroundColor: "{colors.panel-raised}"
    textColor: "{colors.text}"
  panel:
    backgroundColor: "{colors.panel}"
    rounded: "{rounded.lg}"
    padding: "12px 16px 16px 16px"
  top-bar:
    backgroundColor: "{colors.bar}"
    height: "56px"
    padding: "0 16px 0 20px"
  status-pill:
    textColor: "{colors.text}"
    typography: "{typography.status}"
    rounded: "{rounded.full}"
    height: "30px"
  menu:
    backgroundColor: "{colors.panel-raised}"
    textColor: "{colors.text}"
    rounded: "{rounded.md}"
    padding: "4px"
---

# Design System: KOTY

## Overview

**Creative North Star: "The Bench Instrument"**

KOTY is the category standard, on purpose: a dark telemetry dashboard at the craft level of Foxglove Studio or Grafana, read up close on a laptop next to a driving robot. A cool near-black ground carries a top bar and a grid of slightly lifted panels; inside them, live numbers in tabular Inter and a few painted instruments (arc gauge, top-view distance bars, a two-series chart, a lit 3D model). One blue accent marks the primary action and every value fill. Everything else is grey-blue.

The system refuses two things it replaced or could have become: the grey stock-Qt pile of LCD widgets and modal popups, and the sci-fi HUD costume of neon, glow and scanlines. Depth comes from three close tonal steps and 1px borders, never shadows. State is told by colour (green running, red stopped), by text in the status pill, and by which button carries the accent; nothing interrupts the user with a dialog.

Density is moderate: 12px gutters, 16px panel padding, 13px body. The numbers are the largest type on screen; titles are small and quiet so the readings lead.

**Key Characteristics:**
- Cool near-black ground with tonal panel lift and 1px borders; flat, no shadow or glow.
- One blue accent for primary action and value fills; amber only as the second chart series.
- Inter everywhere; tabular figures for every live number and axis label.
- Units always visible beside or under the value, in muted text.
- Status by colour plus words in a pill; notices are transient, never modal.

## Colors

A cool, low-chroma grey-blue neutral ladder with one saturated blue and two status colours.

### Primary
- **Telemetry Blue** (accent): primary button fill, gauge value arc, distance bar fills, X series, focus border, selection highlight. Hover lifts to **Telemetry Blue Light** (accent-hover). Series X is the same value by design.

### Secondary
- **Signal Amber** (series-y): the Y acceleration series only. It is a data-series colour, not a second accent; never on controls.

### Tertiary
- **Running Green** (ok): status pill dot, tint and edge when the server is running or a robot is connected.
- **Stop Red** (stopped): status pill when the server is stopped, the port is unavailable, or a transient notice is showing; hover colour of the Stop (danger) button.

### Neutral
- **Ground Black** (ground): window background behind the grid.
- **Bar Black** (bar): top bar, one step above ground.
- **Panel Slate** (panel): panel surfaces, chart and 3D clear colour, gauge hub fill.
- **Raised Slate** (panel-raised): secondary buttons, menus, tooltips, hovered top-bar menu, robot body in the distance view.
- **Raised Hover** (raised-hover): secondary button hover.
- **Hairline** (border): all 1px borders, top bar bottom rule, chart axis lines, pressed secondary button.
- **Track Slate** (track): unfilled gauge arc and distance bar tracks.
- **Grid Slate** (grid): chart grid lines.
- **Ice Text** (text): titles, values, needle.
- **Muted Grey-Blue** (text-muted): meta text, captions, units, major ticks, axis labels, legend, chevron.
- **Faint Grey-Blue** (text-faint): minor ticks, disabled text, placeholders.

### Named Rules
**The One Blue Rule.** Blue means "act here" or "this is the value". It fills the primary button, gauge arc and bars, and nothing decorative.

**The Two-State Rule.** Status is binary: green for running/connected, red for stopped/unavailable/notice. There is no grey "idle" state; a stopped server is a fact worth seeing.

**The Accent Steps Aside Rule.** When a robot is connected and the server is not active, the server toggle drops to the secondary style, so the accent never pulls attention away from live data. While the server is active the toggle uses the danger style (transparent, red on hover); otherwise it is primary blue.

## Typography

**Display Font:** Inter (bundled Regular 400, Medium 500, SemiBold 600; falls back to the platform UI font)
**Body Font:** Inter
**Label/Mono Font:** Inter with tabular figures (`tnum`) for numbers

**Character:** One neutral grotesque throughout; hierarchy comes from size and weight, and steady columns of digits come from tabular figures rather than a monospace face. Hinting is off for even rendering.

### Hierarchy
- **Readout** (600, 22px, tnum): pose stat values. Distance readings use 600 at 20px; the gauge readout scales with the dial (600, at least 22px, about 0.4 of the radius).
- **App name** (600, 16px): "KOTY" in the top bar.
- **Title** (600, 13px): panel titles.
- **Status** (500, 13px): status pill text.
- **Body** (400, 13px): application default, top bar subtitle, buttons (primary and danger at 600).
- **Meta** (400, 12px): panel header meta, stat captions, units, legend.
- **Axis** (400, 11px, tnum): chart axis labels and range hints; gauge tick labels use tnum at least 11px.

### Named Rules
**The Tabular Numbers Rule.** Every number that changes live, and every scale label, uses tabular figures so digits do not jitter.

**The Unit Beside Value Rule.** A value never stands alone: units sit in muted meta text under or next to it ("mm/s", "Front · cm", "[m]", "last 10 s · G").

## Layout

A fixed 56px top bar (20px left, 16px right inset, 12px spacing): product name and muted subtitle on the left; on the right, the language menu, status pill and server toggle. A 1px border separates it from the grid.

Below, a two-column grid with 12px outer margin and 12px gutters, split 2:3. Left column: Speed (stretch 5), Position (natural height), Distance sensors (stretch 5). Right column: Robot model (stretch 3), Acceleration (stretch 2). Window default 1440x900, minimum 1100x720; panels stretch rather than reflow.

Spacing steps are 4, 8, 12, 16, 20, 24px. Panel padding is 12px top and 16px on the other sides; panel header to body and body items are 12px apart. Stat cells sit in a three-column grid with 24px column gap and 2px between caption and value.

## Elevation & Depth

Flat. No shadows, no glow. Depth is three close tonal steps (ground, bar/panel, raised) plus 1px Hairline borders. The only translucency is the status pill: its colour at 12% alpha as fill and 35% as edge. The 3D model is lit by a white key light (0.6) and a soft grey fill (0.22) from the opposite side, on a Panel Slate clear colour so it sits inside the panel.

### Named Rules
**The Hairline Not Shadow Rule.** A surface separates from what is behind it by one tonal step and a 1px border. Never add a drop shadow or outer glow.

## Shapes

Gently rounded: 8px on panels, 6px on buttons, menus and the top-bar menu, 4px on menu items. Fully round ends on the status pill, gauge arc caps, distance bars and chart line caps. The robot body in the distance view is a rounded rectangle with a solid heading triangle. The only icon is a 10px chevron SVG stroked in Muted Grey-Blue.

## Components

### Buttons
Quiet and clear; only one button on screen carries the accent.
- **Shape:** gently rounded (6px), 1px border, 7px x 16px padding, minimum 18px content height.
- **Primary:** Telemetry Blue fill and border, white SemiBold text; hover lighter blue; focus border white.
- **Secondary:** Raised Slate fill, Hairline border, Ice text; hover Raised Hover; pressed Hairline; focus border blue; disabled text Faint.
- **Danger (Stop server):** transparent with Hairline border, Ice SemiBold text; on hover border and text turn Stop Red.
- **Server toggle:** minimum width 124px; style switches by state per The Accent Steps Aside Rule.

### Status Pill (signature)
Fully rounded, 30px tall, width = text + 40px. Status colour at 12% fill and 35% edge, an 8px solid dot at 15px from the left, Medium 13px text in Ice. States: Robot connected, Server running (green); Server stopped, Port 8080 unavailable (red). Transient notices, such as a failed language load, replace the text in red for 5 seconds, then the pill returns to the live state.

### Cards / Containers (Panel)
- **Corner Style:** 8px.
- **Background:** Panel Slate.
- **Shadow Strategy:** none; see Elevation & Depth.
- **Border:** 1px Hairline.
- **Internal Padding:** 12px top, 16px sides and bottom; header row has a SemiBold 13px title left and optional 12px muted meta right (range, units, interaction hint).

### Navigation (Top bar and language menu)
Top bar is Bar Black with a bottom Hairline. The language menu is a tool button in the top bar (the stock menu bar is hidden): transparent, Muted text, chevron at right; hover or open gives Raised Slate fill, Hairline border and Ice text. Its popup menu is Raised Slate with a Hairline border, 6px radius, 4px padding; items 4px radius, selected item Telemetry Blue with white text.

### Arc Gauge (signature)
270-degree arc from lower left, round-capped stroke (at least 6px, 9% of the radius): Track Slate track, Telemetry Blue value. Ticks every 5 (major every 10 in Muted, minor in Faint), labels every 20 outside the arc. Slim Ice needle with a hollow hub. Large tabular readout with "mm/s" under it. Needle eases toward the value (20% per 16ms frame).

### Distance Top View (signature)
Robot body seen from above at the centre; front bar above, left and right bars beside it, each a round-capped Track Slate track filled with Telemetry Blue from the robot outward (longer = farther). Each reading is a 20px SemiBold number with "Name · cm" under it; range maxima in 11px tabular Muted at the far ends.

### Stat Cells
Three equal columns: 12px muted caption with unit in brackets, 22px SemiBold tabular value with two decimals.

### Chart
Transparent background over Panel Slate, no animation. X series Telemetry Blue, Y series Signal Amber, 2px round-capped lines. Grid Slate grid, Hairline axis lines, 11px tabular Muted labels. Time axis is relative, -10 s to 0 s; Y view is -1.0 to 1.0 G. Legend at the bottom in 12px Muted.

## Do's and Don'ts

### Do:
- **Do** put every new view inside a Panel: 8px radius, 1px Hairline, Panel Slate, title left and units or hint as meta right.
- **Do** use Telemetry Blue for value fills and the single primary action; use Signal Amber only as a second data series.
- **Do** set every live number in tabular Inter and show its unit in muted 12px text.
- **Do** report state and failures through the status pill (green or red, plus words); clear transient notices after 5 seconds.
- **Do** keep 12px gutters and the 4/8/12/16/20/24px spacing steps.
- **Do** drop the server toggle to the secondary style while a robot is connected and the server is not active.

### Don't:
- **Don't** add drop shadows, outer glows, neon or scanline effects; separation is tonal step plus 1px border.
- **Don't** use grey as a status colour; status is green or red only.
- **Don't** open modal dialogs for notices or errors that the status pill can carry.
- **Don't** introduce a second accent colour on controls, or put amber on anything but a data series.
- **Don't** bring back the stock menu bar or LCD number widgets.
