// Compact Parametric CAD for Arduino Nano v3 (23mm x 40mm) + GY-530 (VL53L0X) + Dual 4-Pin JST XH
// Original GY-530 lid sensor mounting & acrylic pocket preserved, with dual JST-XH and slotted left bosses
// Units: mm

$fn = 48;

part = "both";

wall = 2.2;
floor_t = 2.0;
lid_t = 2.0;

L_in = 53.5;
W_in = 27.6;
H_wall = 16.5;

nano_len = 40.0;
nano_wid = 23.0;
nano_x0 = wall;
nano_x1 = wall + nano_len;
nano_y0 = -nano_wid / 2;
nano_y1 =  nano_wid / 2;
standoff_h = 3.2;
nano_pcb_t = 1.6;

nano_cols = [
    [nano_x0 + 1.8, nano_y0 + 1.8],
    [nano_x0 + 1.8, nano_y1 - 1.8],
    [nano_x1 - 1.8, nano_y0 + 1.8],
    [nano_x1 - 1.8, nano_y1 - 1.8]
];

corner_bosses = [
    [wall + 2.3, -W_in/2 + 2.3],
    [wall + 2.3,  W_in/2 - 2.3],
    [wall + L_in - 2.3, -W_in/2 + 2.3],
    [wall + L_in - 2.3,  W_in/2 - 2.3]
];

jst_w   = 12.6;
jst_h   = 6.0;
jst1_z0 = floor_t + 1.0;
jst2_z0 = floor_t + 8.5;

// GY-530 (CJVL53L0XV2) original sensor mounting & acrylic pocket parameters
sens_cx = (L_in + 2*wall) / 2;
sens_cy = 0.0;
ear_dx = 10.25;

opt_len = 10.0;
opt_w   = 6.5;

sensor_standoff_h    = 3.3;
acrylic_pocket_l     = 16.2;
acrylic_pocket_w     = 13.0;
acrylic_pocket_depth = 0.8;
retainer_sq_size     = 1.3;
retainer_drop        = 0.8;

module base_enclosure() {
    difference() {
        translate([0, -W_in/2 - wall, 0])
            cube([L_in + 2*wall, W_in + 2*wall, floor_t + H_wall]);
        translate([wall, -W_in/2, floor_t])
            cube([L_in, W_in, H_wall + 1]);
        translate([-1, -5.3, floor_t + standoff_h + nano_pcb_t - 0.5])
            cube([wall + 2, 10.6, 6.2]);
        translate([wall + L_in - 1, -jst_w/2, jst1_z0])
            cube([wall + 2, jst_w, jst_h]);
        translate([wall + L_in - 1, -jst_w/2, jst2_z0])
            cube([wall + 2, jst_w, jst_h]);
    }
    for (p = nano_cols) {
        translate([p[0], p[1], floor_t])
            difference() {
                cylinder(h = standoff_h, r = 2.0);
                cylinder(h = standoff_h + 1, r = 0.75);
            }
    }
    ret_h = standoff_h + nano_pcb_t + 1.8;
    translate([nano_x0, nano_y0 - 1.8, floor_t]) cube([4.8, 1.8, ret_h]);
    translate([nano_x0, nano_y1, floor_t]) cube([4.8, 1.8, ret_h]);
    translate([nano_x1 - 4.8, nano_y0 - 1.8, floor_t]) cube([6.4, 1.8, ret_h]);
    translate([nano_x1, nano_y0, floor_t]) cube([1.6, 4.2, ret_h]);
    translate([nano_x1 - 4.8, nano_y1, floor_t]) cube([6.4, 1.8, ret_h]);
    translate([nano_x1, nano_y1 - 4.2, floor_t]) cube([1.6, 4.2, ret_h]);

    cradle_x0 = wall + L_in - 6.2;
    translate([cradle_x0, -7.8, floor_t]) cube([6.2, 15.6, jst1_z0 - floor_t]);
    translate([cradle_x0, -7.8, jst1_z0 + jst_h]) cube([6.2, 15.6, jst2_z0 - (jst1_z0 + jst_h)]);
    translate([cradle_x0, -7.8, jst1_z0]) cube([6.2, 1.5, (jst2_z0 + jst_h) - jst1_z0]);
    translate([cradle_x0,  6.3, jst1_z0]) cube([6.2, 1.5, (jst2_z0 + jst_h) - jst1_z0]);

    // Slit height = board height (nano_pcb_t = 1.6mm) + 1.0mm extra clearance above standoffs
    slit_z0 = floor_t + standoff_h;
    slit_h  = nano_pcb_t + 1.0;

    // 4 Corner lid-screw bosses: index 0 & 1 get slide-in slit + wall-tie ribs to relative box walls
    difference() {
        translate([corner_bosses[0][0], corner_bosses[0][1], floor_t])
            difference() {
                cylinder(h = H_wall, r = 2.2);
                cylinder(h = H_wall + 1, r = 1.05);
            }
        translate([corner_bosses[0][0] - 2.6, corner_bosses[0][1], slit_z0])
            cube([5.2, 3.0, slit_h]);
    }
    translate([corner_bosses[0][0] - 2.0, -W_in/2 - wall, floor_t])
        cube([4.0, wall, H_wall]);

    difference() {
        translate([corner_bosses[1][0], corner_bosses[1][1], floor_t])
            difference() {
                cylinder(h = H_wall, r = 2.2);
                cylinder(h = H_wall + 1, r = 1.05);
            }
        translate([corner_bosses[1][0] - 2.6, corner_bosses[1][1] - 3.0, slit_z0])
            cube([5.2, 3.0, slit_h]);
    }
    translate([corner_bosses[1][0] - 2.0, W_in/2, floor_t])
        cube([4.0, wall, H_wall]);

    for (i = [2, 3]) {
        translate([corner_bosses[i][0], corner_bosses[i][1], floor_t])
            difference() {
                cylinder(h = H_wall, r = 2.2);
                cylinder(h = H_wall + 1, r = 1.05);
            }
    }
}

module lid_enclosure() {
    z0 = floor_t + H_wall;
    half_l = acrylic_pocket_l / 2;
    half_w = acrylic_pocket_w / 2;
    rx_off = half_l + retainer_sq_size / 2;
    ry_off = half_w + retainer_sq_size / 2;

    difference() {
        union() {
            translate([0, -W_in/2 - wall, z0])
                cube([L_in + 2*wall, W_in + 2*wall, lid_t]);

            for (sx = [sens_cx - ear_dx, sens_cx + ear_dx]) {
                translate([sx, sens_cy, z0 - sensor_standoff_h])
                    cylinder(h = sensor_standoff_h, r = 2.0);
            }

            for (rx = [-rx_off, rx_off]) {
                for (ry = [-ry_off, ry_off]) {
                    translate([sens_cx + rx - retainer_sq_size/2,
                               sens_cy + ry - retainer_sq_size/2,
                               z0 - retainer_drop])
                        cube([retainer_sq_size, retainer_sq_size, retainer_drop]);
                }
            }

            for (p = nano_cols) {
                translate([p[0], p[1], floor_t + standoff_h + nano_pcb_t + 0.15])
                    cylinder(h = z0 - (floor_t + standoff_h + nano_pcb_t + 0.15), r = 1.9);
            }
        }

        translate([sens_cx - half_l, sens_cy - half_w, z0 - acrylic_pocket_depth])
            cube([acrylic_pocket_l, acrylic_pocket_w, acrylic_pocket_depth + 0.05]);

        hull() {
            translate([sens_cx - (opt_len - opt_w)/2, sens_cy, z0 - 3])
                cylinder(h = lid_t + 6, d = opt_w);
            translate([sens_cx + (opt_len - opt_w)/2, sens_cy, z0 - 3])
                cylinder(h = lid_t + 6, d = opt_w);
        }

        for (sx = [sens_cx - ear_dx, sens_cx + ear_dx]) {
            translate([sx, sens_cy, z0 - sensor_standoff_h - 1])
                cylinder(h = sensor_standoff_h + lid_t + 2, r = 1.15);
        }

        for (b = corner_bosses) {
            translate([b[0], b[1], z0 - 3])
                cylinder(h = lid_t + 6, r = 1.35);
        }
    }
}

if (part == "base") {
    base_enclosure();
} else if (part == "lid") {
    lid_enclosure();
} else {
    base_enclosure();
    translate([0, 36, 0]) lid_enclosure();
}
