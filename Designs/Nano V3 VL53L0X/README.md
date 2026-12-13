# Compact Enclosure for Arduino Nano V3 (23 × 40 mm) & GY-530 (VL53L0X)

Parametric OpenSCAD (`*.scad`) and 3D-printable STL (`*.stl`) files for a compact, moisture-ready enclosure designed specifically for the **23.0 × 40.0 mm Arduino Nano V3**, a **GY-530 (CJVL53L0XV2 / VL53L0X)** Time-of-Flight sensor module with a **recessed protective acrylic window**, and a **4-pin female JST-XH** rear connector.

## 1. Included Files

* `nano_v3_23x40_vl53l0x_enclosure_v2.scad` — Parametric OpenSCAD source (`part = "both" | "base" | "lid"`)
* `nano_v3_23x40_vl53l0x_base_v2.stl` — Bottom housing with Nano V3 standoffs, corner locating pockets, USB port cutout, and JST-XH cradle
* `nano_v3_23x40_vl53l0x_lid_v2.stl` — Top lid with optical slot, recessed acrylic window pocket, four square acrylic retainer tabs, GY-530 standoffs, and four downward Nano clamping columns

## 2. Overall Box Dimensions

| Dimension | Value (mm) | Formula / Notes |
| :--- | :--- | :--- |
| **Outer Length ($X$)** | `57.9 mm` | `L_in (53.5 mm) + 2 × wall (2.2 mm)` |
| **Outer Width ($Y$)** | `32.0 mm` | `W_in (27.6 mm) + 2 × wall (2.2 mm)` |
| **Base Height ($Z_{\text{base}}$)** | `18.5 mm` | `floor_t (2.0 mm) + H_wall (16.5 mm)` |
| **Lid Plate Thickness ($Z_{\text{lid}}$)** | `2.0 mm` | Uniform top plate thickness |
| **Total Assembled Height ($Z_{\text{total}}$)** | `20.5 mm` | `Z_base (18.5 mm) + Z_lid (2.0 mm)` |
| **Inner Cavity Length ($L_{\text{in}}$)** | `53.5 mm` | `40.0 mm` Nano V3 + `13.5 mm` wiring & JST-XH bay |
| **Inner Cavity Width ($W_{\text{in}}$)** | `27.6 mm` | Symmetric around $Y = 0$ (`-13.8 mm` to `+13.8 mm`) |
| **Inner Cavity Height ($H_{\text{wall}}$)** | `16.5 mm` | Measured from floor top (`z = 2.0 mm`) to lid underside (`z = 18.5 mm`) |
| **Perimeter Wall Thickness** | `2.2 mm` | Uniform across all four outer walls |
| **Floor Thickness** | `2.0 mm` | Solid bottom plate (`z = 0.0 mm` to `2.0 mm`) |

## 3. Base Housing & Arduino Nano V3 (23 × 40 mm) Mounting

### Microcontroller Footprint & Elevation
* **Supported Board:** Arduino Nano V3 (`40.0 mm` length × `23.0 mm` width × `1.6 mm` PCB thickness).
* **Board Placement ($X, Y$):** Spans $x = 2.2\text{ mm}$ to $42.2\text{ mm}$ (`nano_x0` to `nano_x1`) and $y = -11.5\text{ mm}$ to $+11.5\text{ mm}$ (`nano_y0` to `nano_y1`).
* **Board Elevation ($Z$):** Bottom of PCB rests at `z = 5.2 mm` (`floor_t + standoff_h`); top of PCB sits at `z = 6.8 mm`.

### Standoffs, Retainers & Clamping Columns
* **Base Support Columns (`4×`):** Cylindrical posts (`r = 2.0 mm` outer, `r = 0.75 mm` pilot bore, `h = 3.2 mm`) inset `1.8 mm` from each PCB corner:
  * Front-Left: `(4.0 mm, -9.7 mm)`
  * Front-Right: `(4.0 mm, +9.7 mm)`
  * Rear-Left: `(40.4 mm, -9.7 mm)`
  * Rear-Right: `(40.4 mm, +9.7 mm)`
* **Corner Locating Pockets (`4×`):** Perimeter locating walls (`h = 6.6 mm` above floor, extending `1.8 mm` above the top of the `1.6 mm` PCB) hugging the four corners to prevent lateral movement.
* **Lid Clamping Columns (`4×`):** Four matching cylindrical columns (`r = 1.9 mm`) extending downward from the lid underside (`z = 18.5 mm`) to `z = 6.95 mm` (`0.15 mm` clearance above the Nano V3 PCB) to lock the board vertically once the lid is fastened.

### Ports, JST-XH Cradle & Corner Screw Bosses
* **USB Port Cutout (`-X` Left Wall):** `10.6 mm` wide ($Y$: `-5.3 mm` to `+5.3 mm`) × `6.2 mm` tall ($Z$: `6.3 mm` to `12.5 mm`).
* **4-Pin Female JST-XH Cutout (`+X` Right Wall):** `12.6 mm` wide ($Y$: `-6.3 mm` to `+6.3 mm`) × `6.0 mm` tall ($Z$: `3.5 mm` to `9.5 mm`).
* **Internal JST-XH Cradle:** `6.2 mm` deep × `15.6 mm` wide base pad (`h = 1.5 mm`) bounded by two `1.5 mm` thick side retention walls (`h = 7.0 mm`) for hot-glue or epoxy fixation.
* **Corner Lid Screw Bosses (`4×`):** Cylindrical bosses (`r = 2.2 mm` outer, `r = 1.05 mm` pilot hole for M2/M2.5 screws, `h = 16.5 mm`) positioned `2.3 mm` inset from the inner cavity corners (`x = 4.5 mm` and `53.4 mm`, `y = ±11.5 mm`).

## 4. Lid, Acrylic Window Pocket & GY-530 (VL53L0X) Mount

Designed for the **GY-530 (CJVL53L0XV2)** breakout module (`25.0 mm` total ear-to-ear width × `16.0 mm` body × `12.0 mm` height) with a recessed acrylic protective lens pocket on the underside of the lid.

| Lid Feature | Dimension / Coordinate | Details |
| :--- | :--- | :--- |
| **Sensor Center ($X, Y$)** | `(28.95 mm, 0.0 mm)` | Centered on the `57.9 × 32.0 mm` lid |
| **Optical Window Cutout** | `10.0 mm × 6.5 mm` | Rounded stadium slot through the `2.0 mm` lid |
| **Recessed Acrylic Pocket** | `16.2 mm × 13.0 mm × 0.8 mm` | Milled `0.8 mm` deep into lid underside; accepts a `16.0 × 12.6 × 1.5 mm` clear acrylic piece |
| **Acrylic Retainer Indents (`4×`)** | `1.3 mm × 1.3 mm × 0.8 mm` | Square corner retainer tabs outside the four corners of the acrylic pocket (`±8.75 mm` X, `±7.15 mm` Y from center) |
| **Sensor Mounting Standoffs (`2×`)** | `r = 2.0 mm`, `h = 3.3 mm` | Extends `3.3 mm` below lid underside (`1.8 mm` base clearance + `1.5 mm` acrylic allowance) |
| **Sensor Screw Pitch** | `20.5 mm` center-to-center | Located at `x = 18.70 mm` and `x = 39.20 mm` (`ear_dx = ±10.25 mm`), clear of the `16.2 mm` acrylic pocket |
| **Sensor Mounting Holes** | `r = 1.15 mm` (`Ø 2.3 mm`) | Through-holes for M2 or M2.5 mounting screws |
| **Lid Corner Screw Holes (`4×`)** | `r = 1.35 mm` (`Ø 2.7 mm`) | Clearance holes aligned with the four base corner bosses |

## 5. 3D Printing & Assembly Instructions

### Recommended Print Settings
* **Filament:** **PETG** (recommended for high-humidity / condensation resistance) or **PLA+**.
* **Layer Height:** `0.16 mm` to `0.20 mm`.
* **Wall Line Count:** `3` perimeters (`~1.2 mm` wall thickness).
* **Infill:** `20%` Gyroid or Grid.
* **Supports:** **None required** (print base floor-down; flip lid upside-down so the outer top face sits flat on the build plate).

### Assembly Sequence
1. **Secure the 4-Pin Female JST-XH Connector:** Insert the pre-wired 4-pin female JST-XH housing into the `+X` rectangular port (`12.6 × 6.0 mm`) until seated in the rear cradle, and tack it in place with hot glue or neutral-cure silicone.
2. **Seat the Arduino Nano V3:** Place the `23.0 × 40.0 mm` Nano V3 board onto the four base support columns (`z = 5.2 mm`) with the USB port facing the `-X` cutout and nestled inside the four corner locating pockets.
3. **Install the Acrylic Window & GY-530 Sensor:**
   * Drop the `16.0 × 12.6 × 1.5 mm` clear acrylic cutout into the `16.2 × 13.0 × 0.8 mm` lid underside pocket between the four square retainer tabs.
   * Align the GY-530 (VL53L0X) mounting ears with the `3.3 mm` standoffs (`20.5 mm` spacing) and fasten with two **M2** or **M2.5** screws.
4. **Wire & Close the Box:** Connect `VCC`, `GND`, `SDA`, and `SCL` between the Nano V3, GY-530 module, and JST-XH connector. Place the lid onto the base so the four downward clamping columns rest against the Nano V3 corners, and fasten with four **M2.5 × 8 mm** screws.