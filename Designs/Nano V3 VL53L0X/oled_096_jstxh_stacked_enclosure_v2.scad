// Standalone Compact Stacked Enclosure v2 for 0.96" OLED (128x64 I2C) + 4-Pin Female JST-XH
// Units: millimeters (mm)
// - Compact footprint: 4-pin female JST-XH connector stacked directly below LCD
// - Increased height to accommodate stacked connector + LCD + +2.0 mm vertical tolerance
// - Rectangular cutout for 4-pin female JST-XH connector on +X wall
// - 4 round exterior bracket mounting holes on top-most rim of base (directly below lid)
// - Lid screen cutout aligned directly to (oled_cx, oled_cy), showing ONLY active screen area

$fn = 48;

// --- Wall & Tolerance Parameters ---
wall_t        = 2.0;
floor_t       = 1.6;
lid_t         = 1.6;
tol_z         = 2.0;       // +2.0 mm vertical tolerance above component stack

// --- Compact Footprint & Stacked Height ---
inner_x       = 31.0;
inner_y       = 31.5;
cavity_h      = 15.4;      // Increased height for stacked JST-XH connector below LCD + tolerance

outer_x       = inner_x + 2 * wall_t;
outer_y       = inner_y + 2 * wall_t;
base_top_z    = floor_t + cavity_h;

// --- 0.96" OLED Display (Top / Close to Lid) ---
oled_cx       = outer_x / 2.0;
oled_cy       = outer_y / 2.0;
oled_pcb_w    = 27.5;
oled_pcb_h    = 28.0;
oled_pcb_t    = 1.6;

// Active screen window aligned directly to LCD placement (hides PCB & bezel)
screen_win_w  = 21.9;
screen_win_h  = 11.3;

// Round LCD screw/locating holes & standoffs
lcd_hole_dx   = (oled_pcb_w - 4.0) / 2.0;
lcd_hole_dy   = (oled_pcb_h - 4.0) / 2.0;
lcd_boss_d    = 3.8;
lcd_pin_d     = 1.5;
standoff_h    = cavity_h - oled_pcb_t - 0.6; // Places LCD close to lid while clearing JST-XH below

// --- 4-Pin Female JST-XH Connector (Rectangular cutout stacked directly BELOW LCD) ---
jst_rect_w_y  = 13.0;      // Width along Y for 4-pin JST-XH (2.5mm pitch)
jst_rect_h_z  = 7.8;       // Height along Z
jst_z0        = floor_t + 0.6;

// --- 4 Exterior Bracket Holes on Top-Most Rim of Base (Directly Below Lid) ---
bracket_t     = 1.8;
ear_ext       = 6.5;
mount_hole_d  = 3.2;

// Render part: "both", "base", or "lid"
part = "both";

module top_bracket_rim() {
    bz0 = base_top_z - bracket_t;
    difference() {
        union() {
            translate([-ear_ext, 0, bz0])
                cube([ear_ext, outer_y, bracket_t]);
            translate([outer_x, 0, bz0])
                cube([ear_ext, outer_y, bracket_t]);
        }
        for (x_c = [-ear_ext / 2, outer_x + ear_ext / 2]) {
            for (y_c = [3.4, outer_y - 3.4]) {
                translate([x_c, y_c, bz0 - 0.5])
                    cylinder(d = mount_hole_d, h = bracket_t + 1.0);
            }
        }
    }
}

module enclosure_base() {
    difference() {
        union() {
            cube([outer_x, outer_y, base_top_z]);
            top_bracket_rim();
        }

        // Inner cavity
        translate([wall_t, wall_t, floor_t])
            cube([inner_x, inner_y, cavity_h + 0.5]);

        // Rectangular 4-pin female JST-XH cutout on +X wall directly below LCD
        translate([outer_x - wall_t - 0.5, oled_cy - jst_rect_w_y / 2, jst_z0])
            cube([wall_t + 1.0, jst_rect_w_y, jst_rect_h_z]);
    }

    // 4 round LCD mounting bosses + pins stacked above lower JST-XH bay
    lcd_holes = [
        [oled_cx - lcd_hole_dx, oled_cy - lcd_hole_dy],
        [oled_cx + lcd_hole_dx, oled_cy - lcd_hole_dy],
        [oled_cx - lcd_hole_dx, oled_cy + lcd_hole_dy],
        [oled_cx + lcd_hole_dx, oled_cy + lcd_hole_dy]
    ];
    for (pt = lcd_holes) {
        translate([pt[0], pt[1], floor_t])
            cylinder(d = lcd_boss_d, h = standoff_h);
        translate([pt[0], pt[1], floor_t + standoff_h])
            cylinder(d = lcd_pin_d, h = 1.4);
    }

    // Floor support rails under 4-pin JST-XH connector
    translate([outer_x - wall_t - 7.0, oled_cy - jst_rect_w_y / 2 - 1.0, floor_t])
        cube([7.0, 1.0, 2.2]);
    translate([outer_x - wall_t - 7.0, oled_cy + jst_rect_w_y / 2, floor_t])
        cube([7.0, 1.0, 2.2]);
}

module enclosure_lid() {
    difference() {
        cube([outer_x, outer_y, lid_t]);
        // Active screen cutout aligned directly to (oled_cx, oled_cy)
        translate([oled_cx - screen_win_w / 2, oled_cy - screen_win_h / 2, -0.5])
            cube([screen_win_w, screen_win_h, lid_t + 1.0]);
    }

    // Close-fit bezel gasket lip around active screen opening on underside of lid
    gasket_t = 1.0;
    gasket_h = 0.6;
    difference() {
        translate([oled_cx - screen_win_w / 2 - gasket_t, oled_cy - screen_win_h / 2 - gasket_t, lid_t])
            cube([screen_win_w + 2 * gasket_t, screen_win_h + 2 * gasket_t, gasket_h]);
        translate([oled_cx - screen_win_w / 2, oled_cy - screen_win_h / 2, lid_t - 0.1])
            cube([screen_win_w, screen_win_h, gasket_h + 0.5]);
    }
}

if (part == "base") {
    enclosure_base();
} else if (part == "lid") {
    enclosure_lid();
} else {
    enclosure_base();
    translate([0, outer_y + 10.0, 0])
        enclosure_lid();
}
