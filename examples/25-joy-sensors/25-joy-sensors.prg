// Guided test of the gamepad sensors: watch the movement, copy it and press the requested button.
import "mod_gfx";
import "mod_input";
import "mod_misc";

#define STEPS 9
#define ACCEL 0
#define GYRO  1

global
    int sx, sy;                     // result of projecting
    int view_x;                     // horizontal center of the gamepad drawing
    double rot_y, rot_x, rot_z;        // posture being drawn, in thousandths of a degree
    // step type, drawn axis (0=x 1=y 2=z), direction, button
    int kind[8]   = 0, 0, 0, 0, 0, 0, 1, 1, 1;
    int axis[8]   = 0, 2, 2, 0, 0, 0, 1, 0, 2;
    int sense[8]  = 0, -1, 1, -1, 1, 0, 1, 1, 1;
    int btn[8];
    string bname[8] = "X", "CIRCLE", "SQUARE", "TRIANGLE", "X", "", "CIRCLE", "SQUARE", "TRIANGLE";
    string text1[8] =
        "Gamepad flat on the table, buttons up.",
        "Lower the RIGHT side (raise the left one).",
        "Lower the LEFT side (raise the right one).",
        "Raise the side NEAR you (the one by your hands).",
        "Raise the side with the LIGHT (the far one).",
        "",
        "Turn it on the table to the LEFT.",
        "Raise the side with the LIGHT.",
        "Lower the LEFT side, like a steering wheel.";
    string result[8];
end

// 3D point (x right, y up, z towards you): rotated (roll z, pitch x, yaw y) and seen from above and behind
function proj3(double px, double py, double pz)
private
    double qx, qy, qz, t, depth, f;
begin
    qx = px * cos(rot_z) - py * sin(rot_z);   qy = px * sin(rot_z) + py * cos(rot_z);    qz = pz;
    t  = qy * cos(rot_x) - qz * sin(rot_x); qz = qy * sin(rot_x) + qz * cos(rot_x);  qy = t;
    t  = qx * cos(rot_y) + qz * sin(rot_y);     qz = qz * cos(rot_y) - qx * sin(rot_y);      qx = t;
    depth = qy * 0.707 + qz * 0.707;        // camera raised 45 degrees
    f = 0.9 * 600.0 / (600.0 - depth);
    sx = view_x + qx * f;
    sy = 210.0 - (qy * 0.707 - qz * 0.707) * f;
end

function line3(double x1, double y1, double z1, double x2, double y2, double z2)
private
    int ox, oy;
begin
    proj3(x1, y1, z1);
    ox = sx; oy = sy;
    proj3(x2, y2, z2);
    draw_line(ox, oy, sx, sy);
end

// horizontal rectangle at a given height
function box3(double cx, double cz, double w, double d, double h)
begin
    line3(cx - w, h, cz - d, cx + w, h, cz - d);
    line3(cx + w, h, cz - d, cx + w, h, cz + d);
    line3(cx + w, h, cz + d, cx - w, h, cz + d);
    line3(cx - w, h, cz + d, cx - w, h, cz - d);
end

// gamepad outline: (x, z) seen from above; the light is at negative z (far side)
function pad3(int dim)
private
    int i, j;
    double ox[11] = -90.0, 90.0, 125.0, 140.0, 118.0, 90.0, 55.0, -55.0, -90.0, -118.0, -140.0, -125.0;
    double oz[11] = -55.0, -55.0, -35.0, 70.0, 82.0, 72.0, 25.0,  25.0,  72.0,   82.0,   70.0,  -35.0;
begin
    for (i = 0; i < 12; i++)
        j = (i + 1) % 12;
        if (dim) drawing_color(rgb(60, 60, 60)); else drawing_color(rgb(220, 220, 220)); end
        line3(ox[i], 14.0, oz[i], ox[j], 14.0, oz[j]);
        if (!dim)
            drawing_color(rgb(120, 120, 120));
            line3(ox[i], -14.0, oz[i], ox[j], -14.0, oz[j]);
            line3(ox[i], 14.0, oz[i], ox[i], -14.0, oz[i]);
        end
    end
    if (dim) return; end
    drawing_color(rgb(0, 200, 255));
    box3(0.0, -55.0, 30.0, 2.0, 14.0);         // light
    box3(0.0, -55.0, 30.0, 2.0, 8.0);
    drawing_color(rgb(180, 180, 180));
    box3(0.0, -28.0, 34.0, 20.0, 15.0);        // touchpad
    box3(-42.0, 8.0, 12.0, 12.0, 20.0);        // sticks
    box3(42.0, 8.0, 12.0, 12.0, 20.0);
    box3(-90.0, -22.0, 20.0, 5.0, 15.0);       // d-pad
    box3(-90.0, -22.0, 5.0, 20.0, 15.0);
    drawing_color(rgb(255, 255, 0));
    box3(90.0, -40.0, 6.0, 6.0, 16.0);         // buttons
    box3(90.0, -4.0, 6.0, 6.0, 16.0);
    box3(72.0, -22.0, 6.0, 6.0, 16.0);
    box3(108.0, -22.0, 6.0, 6.0, 16.0);
end

process main()
private
    int pad, paso, i, t, started, press, was_pressed, was_reset, ok, total;
    int has_accel = 1, has_gyro = 1, tried;      // sensors the gamepad has and steps evaluated
    string missing;
    float a[2];
    float g[2];
    double turn[2];
    double ang, my_yaw, my_pitch, my_roll;
    float sm[2];
begin
    set_mode(640, 360);
    set_fps(60, 0);
    btn[0] = JOY_BUTTON_A; btn[1] = JOY_BUTTON_B; btn[2] = JOY_BUTTON_X; btn[3] = JOY_BUTTON_Y;
    btn[4] = JOY_BUTTON_A; btn[6] = JOY_BUTTON_B; btn[7] = JOY_BUTTON_X; btn[8] = JOY_BUTTON_Y;
    paso = 0;

    while (!key(_ESC))
        pad = joy_query(JOY_QUERY_FIRST_ATTACHED);
        // they return -1 if the gamepad does not have that sensor
        i = joy_getaccel(pad, &a[0], &a[1], &a[2]);
        if (pad >= 0) has_accel = (i != -1); end
        i = joy_getgyro(pad, &g[0], &g[1], &g[2]);
        if (pad >= 0) has_gyro = (i != -1); end

        // skips the unused slot (5) and the steps of a sensor this gamepad does not have
        while (paso < STEPS && (paso == 5 || (pad >= 0 && ((kind[paso] == GYRO && !has_gyro) || (kind[paso] == ACCEL && !has_accel)))))
            if (paso != 5)
                result[paso] = "SKIPPED";
                say("GUIDE step " + paso + " skipped: sensor missing");
            end
            started = 0;
            was_pressed = 1;
            paso++;
        end

        press = 0;
        if (pad >= 0 && paso < STEPS) press = joy_query(pad, btn[paso]); end

        if (paso < STEPS)
            if (kind[paso] == GYRO && started)
                for (i = 0; i < 3; i++) turn[i] = turn[i] + g[i] / 60.0; end
            end
            if (press && !was_pressed)
                if (kind[paso] == GYRO && !started)
                    started = 1;
                    for (i = 0; i < 3; i++) turn[i] = 0; end
                else
                    ok = 0;
                    if (kind[paso] == ACCEL)
                        switch (paso)
                            case 0: ok = a[1] > 8.5 && abs(a[0]) < 2.5 && abs(a[2]) < 2.5; end
                            case 1: ok = a[0] < -3.0; end
                            case 2: ok = a[0] > 3.0; end
                            case 3: ok = a[2] > 3.0; end
                            case 4: ok = a[2] < -3.0; end
                        end
                        say("GUIDE step " + paso + " ok=" + ok + " accel " + a[0] + " " + a[1] + " " + a[2]);
                    else
                        // net turn on the drawn axis, at least 20 degrees and in the requested direction
                        ok = turn[axis[paso]] * sense[paso] > 0.35;
                        say("GUIDE step " + paso + " ok=" + ok + " gyro " + turn[0] + " " + turn[1] + " " + turn[2]);
                    end
                    if (ok) result[paso] = "OK"; total++; else result[paso] = "CHECK"; end
                    tried++;
                    started = 0;
                    paso++;
                end
            end
        end
        was_pressed = press;

        draw_delete(0);
        write_delete(0);

        if (paso == 5) paso = 6; was_pressed = 1; end     // unused slot

        missing = "";
        if (pad >= 0 && !has_gyro) missing = "This gamepad has no gyroscope"; end
        if (pad >= 0 && !has_accel) missing = "This gamepad has no accelerometer"; end
        if (pad >= 0 && !has_accel && !has_gyro) missing = "This gamepad has no sensors"; end
        if (missing != "") write(0, 320, 310, ALIGN_CENTER, missing + ": those steps are skipped"); end

        // real posture: roll and pitch come from gravity; yaw, from accumulating the gyroscope
        for (i = 0; i < 3; i++) sm[i] = sm[i] * 0.8 + a[i] * 0.2; end
        if (abs(sm[0]) + abs(sm[1]) + abs(sm[2]) > 1.0)
            my_roll = atan2(sm[0], sm[1]);
            my_pitch = atan2(-sm[2], sqrt(sm[0] * sm[0] + sm[1] * sm[1]));
        end
        if (abs(g[1]) > 0.03) my_yaw = my_yaw + g[1] * 954.93; end     // rad/s -> thousandths of a degree per frame
        if (press && !was_reset) my_yaw = 0.0; end                     // on press, the drawing faces forward again
        was_reset = press;

        if (paso < STEPS)
            t = (t + 1) % 150;
            // the guide goes from flat to the requested posture, waits and starts over
            ang = sense[paso] * 40000.0 * clamp(t / 75.0, 0.0, 1.0);
            view_x = 165;
            rot_y = 0.0; rot_x = 0.0; rot_z = 0.0;
            pad3(1);
            if (axis[paso] == 0) rot_x = ang; end
            if (axis[paso] == 1) rot_y = ang; end
            if (axis[paso] == 2) rot_z = ang; end
            pad3(0);
            view_x = 475;
            rot_y = 0.0; rot_x = 0.0; rot_z = 0.0;
            pad3(1);
            rot_y = my_yaw; rot_x = my_pitch; rot_z = my_roll;
            pad3(0);
            drawing_color(rgb(90, 90, 90));
            draw_line(320, 80, 320, 320);
            write(0, 165, 80, ALIGN_CENTER, "DO THIS");
            write(0, 475, 80, ALIGN_CENTER, "YOUR GAMEPAD (from its sensors)");

            write(0, 320, 16, ALIGN_CENTER, "STEP " + ((paso < 5) * (paso + 1) + (paso > 5) * paso) + " of 8");
            write(0, 320, 34, ALIGN_CENTER, text1[paso]);
            if (kind[paso] == ACCEL)
                write(0, 320, 52, ALIGN_CENTER, "Hold it like that and press " + bname[paso]);
            else
                if (!started)
                    write(0, 320, 52, ALIGN_CENTER, "First lay it flat and press " + bname[paso]);
                else
                    write(0, 320, 52, ALIGN_CENTER, "Now turn it like the drawing, WITHOUT going back, and press " + bname[paso]);
                end
            end
        else
            write(0, 320, 40, ALIGN_CENTER, "END: " + total + " of " + tried + " ok");
            for (i = 0; i < STEPS; i++)
                if (i != 5)
                    write(0, 120, 80 + i * 22, 0, text1[i] + "  " + result[i]);
                end
            end
            write(0, 320, 330, ALIGN_CENTER, "Press OPTIONS or the touchpad to quit");
        end

        if (paso > 0 && paso < STEPS)
            i = paso - 1;
            if (i == 5) i = 4; end
            write(0, 320, 340, ALIGN_CENTER, "Previous step: " + result[i]);
        end

        if (pad >= 0 && paso >= STEPS && (joy_query(pad, JOY_BUTTON_START) || joy_query(pad, JOY_BUTTON_BACK)))
            break;
        end
        frame;
    end
end
