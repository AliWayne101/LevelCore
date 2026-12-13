// LevelCore Enclosure v3 for 0.96" OLED (128x64 I2C SSD1306) + Outward Male Connector
// Units: millimeters (mm)
// - Active screen window shifted by glass_dy = -1.2 mm to frame active pixels only (hides PCB/bezel)
// - M2 mounting bosses/holes aligned to 4 corner holes (23.5 mm x 24.0 mm spacing)
// - Outward-facing connector bay positioned below LCD (z = 2.4..8.6 mm) with clearance under LCD stack

$fn = 48;

// --- Wall & Enclosure Dimensions ---
wall_t        = 2.0;
floor_t       = 1.6;
lid_t         = 1.6;

inner_x       = 31.0;
inner_y       = 31.5;
cavity_h      = 16.4;

outer_x       = inner_x + 2 * wall_t;
outer_y       = inner_y + 2 * wall_t;
base_top_z    = floor_t + cavity_h;

// --- 0.96" OLED PCB & Active Glass Alignment ---
oled_cx       = outer_x / 2.0;
oled_cy       = outer_y / 2.0;
oled_pcb_w    = 27.5;
oled_pcb_h    = 28.0;
oled_pcb_t    = 1.6;

glass_dx      = 0.0;
glass_dy      = -1.2;
screen_cx     = oled_cx + glass_dx;
screen_cy     = oled_cy + glass_dy;

// Active 128x64 OLED area is ~21.74 x 10.86 mm; tight window hides PCB & glass margin
screen_win_w  = 21.8;
screen_win_h  = 11.0;

// --- M2 Screw Bosses & Through-Holes (Aligned to PCB Corners) ---
hole_dx       = (oled_pcb_w - 4.0) / 2.0;
hole_dy       = (oled_pcb_h - 4.0) / 2.0;
m2_boss_od    = 4.4;
m2_bore_d     = 2.05;
standoff_h    = 8.6;

// --- Outward Male Connector Below LCD (Clear of LCD & Flex Ribbon) ---
conn_w_y      = 12.6;
conn_h_z      = 6.2;
conn_z0       = 2.4000000000000004;

// --- Exterior Mounting Ears ---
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

            // Aligned M2 bosses supporting OLED PCB above lower connector bay
            for (sx = [-1, 1]) {
                for (sy = [-1, 1]) {
                    translate([oled_cx + sx * hole_dx, oled_cy + sy * hole_dy, floor_t])
                        cylinder(d = m2_boss_od, h = standoff_h);
                }
            }
        }

        // Main inner cavity
        translate([wall_t, wall_t, floor_t])
            cube([inner_x, inner_y, cavity_h + 0.5]);

        // Outward-facing connector cutout on +X wall below LCD
        translate([outer_x - wall_t - 0.5, oled_cy - conn_w_y / 2, conn_z0])
            cube([wall_t + 1.0, conn_w_y, conn_h_z]);

        // M2 screw pilot/clearance holes through bosses & floor
        for (sx = [-1, 1]) {
            for (sy = [-1, 1]) {
                translate([oled_cx + sx * hole_dx, oled_cy + sy * hole_dy, -0.5])
                    cylinder(d = m2_bore_d, h = floor_t + standoff_h + 1.0);
            }
        }
    }

    // Side guide rails in lower bay to keep outward male connector aligned without touching LCD
    translate([outer_x - wall_t - 6.5, oled_cy - conn_w_y / 2 - 1.2, floor_t])
        cube([6.5, 1.2, conn_z0 - floor_t + 0.4]);
    translate([outer_x - wall_t - 6.5, oled_cy + conn_w_y / 2, floor_t])
        cube([6.5, 1.2, conn_z0 - floor_t + 0.4]);
}

module enclosure_lid() {
    // Outer lid plate + inner locating lip that seats inside inner_x x inner_y
    lip_inset = 0.25;
    lip_h = 1.4;

    difference() {
        union() {
            cube([outer_x, outer_y, lid_t]);
            translate([wall_t + lip_inset, wall_t + lip_inset, -lip_h])
                cube([inner_x - 2 * lip_inset, inner_y - 2 * lip_inset, lip_h]);
        }

        // Active screen window aligned to (screen_cx, screen_cy)
        translate([screen_cx - screen_win_w / 2, screen_cy - screen_win_h / 2, -lip_h - 0.5])
            cube([screen_win_w, screen_win_h, lid_t + lip_h + 1.0]);

        // M2 screw clearance holes on lid aligned with base M2 bosses
        for (sx = [-1, 1]) {
            for (sy = [-1, 1]) {
                translate([oled_cx + sx * hole_dx, oled_cy + sy * hole_dy, -lip_h - 0.5])
                    cylinder(d = m2_bore_d + 0.3, h = lid_t + lip_h + 1.0);
            }
        }
    }

    // Light-tight gasket collar around active screen opening on underside of lid
    gasket_t = 0.9;
    gasket_h = 0.6;
    difference() {
        translate([screen_cx - screen_win_w / 2 - gasket_t, screen_cy - screen_win_h / 2 - gasket_t, -gasket_h])
            cube([screen_win_w + 2 * gasket_t, screen_win_h + 2 * gasket_t, gasket_h]);
        translate([screen_cx - screen_win_w / 2, screen_cy - screen_win_h / 2, -gasket_h - 0.2])
            cube([screen_win_w, screen_win_h, gasket_h + 0.4]);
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
