import "mod_gfx";
import "mod_input";
import "mod_misc";

global
    int fire_buffer[6000];
    int fire_pids[6000];
    int fire_intensity;
    int fire_r[36];
    int fire_g[36];
    int fire_b[36];
    int cell_graph;
end

function InitPalette()
private
    int raw565[36];
    int i, c, r, g, b;
begin
    raw565[0]  = 0;
    raw565[1]  = 2114;
    raw565[2]  = 6178;
    raw565[3]  = 10338;
    raw565[4]  = 14498;
    raw565[5]  = 18658;
    raw565[6]  = 22818;
    raw565[7]  = 26882;
    raw565[8]  = 33123;
    raw565[9]  = 37284;
    raw565[10] = 41476;
    raw565[11] = 45573;
    raw565[12] = 47621;
    raw565[13] = 53828;
    raw565[14] = 53860;
    raw565[15] = 53860;
    raw565[16] = 51780;
    raw565[17] = 51780;
    raw565[18] = 51847;
    raw565[19] = 49831;
    raw565[20] = 49895;
    raw565[21] = 49959;
    raw565[22] = 50026;
    raw565[23] = 47978;
    raw565[24] = 48042;
    raw565[25] = 48107;
    raw565[26] = 46091;
    raw565[27] = 46091;
    raw565[28] = 46156;
    raw565[29] = 46156;
    raw565[30] = 46221;
    raw565[31] = 44173;
    raw565[32] = 44237;
    raw565[33] = 44238;
    raw565[34] = 50543;
    raw565[35] = 65535;

    i = 0;
    while (i < 36)
        c = raw565[i];

        r = (c >> 11) & 0x1F;
        g = (c >> 5)  & 0x3F;
        b = c & 0x1F;

        fire_r[i] = (r << 3) | (r >> 2);
        fire_g[i] = (g << 2) | (g >> 4);
        fire_b[i] = (b << 3) | (b >> 2);

        i = i + 1;
    end
end

function InitializeFire()
private
    int i;
begin
    i = 0;
    while (i < 6000)
        fire_buffer[i] = 0;
        i = i + 1;
    end

    fire_intensity = 35;

    i = 0;
    while (i < 100)
        fire_buffer[5900 + i] = fire_intensity;
        i = i + 1;
    end
end

function UpdateFire()
private
    int fire_y;
    int fire_x;
    int row_offset;
    int prev_row_offset;
    int source_index;
    int destination_index;
    int decay_value;
    int destination_x;
    int source_value;
    int base_x;
    int pid;
begin

    fire_y = 1;
    while (fire_y < 60)
        row_offset = fire_y * 100;
        prev_row_offset = row_offset - 100;
        fire_x = 0;
        while (fire_x < 100)
            source_index = row_offset + fire_x;
            source_value = fire_buffer[source_index];

            if (source_value > 0)
                decay_value = rand(0, 3);
                destination_x = fire_x - decay_value + 1;

                if (destination_x < 0)
                    destination_x = 0;
                elseif (destination_x > 99)
                    destination_x = 99;
                end

                destination_index = prev_row_offset + destination_x;

                if (source_value > decay_value)
                    int val = source_value - decay_value;
                    fire_buffer[destination_index] = val;
                    pid = fire_pids[destination_index];
                    pid.color_r = fire_r[val];
                    pid.color_g = fire_g[val];
                    pid.color_b = fire_b[val];
                else
                    fire_buffer[destination_index] = 0;
                    pid = fire_pids[destination_index];
                    pid.color_r = 0;
                    pid.color_g = 0;
                    pid.color_b = 0;
                end
            else
                decay_value = rand(0, 3);
                destination_x = fire_x - decay_value + 1;
                if (destination_x < 0)
                    destination_x = 0;
                elseif (destination_x > 99)
                    destination_x = 99;
                end
                int idx = prev_row_offset + destination_x;
                fire_buffer[idx] = 0;
                pid = fire_pids[idx];
                pid.color_r = 0;
                pid.color_g = 0;
                pid.color_b = 0;
            end

            fire_x = fire_x + 1;
        end
        fire_y = fire_y + 1;
    end
end

process FireCell(int cell_x, int cell_y)
begin
    graph = cell_graph;
    x = cell_x;
    y = cell_y;
    signal(id, s_freeze);
    frame;
end

function SpawnFireCells()
private
    int gx, gy, idx;
begin
    gy = 0;
    while (gy < 60)
        gx = 0;
        while (gx < 100)
            idx = gy * 100 + gx;
            fire_pids[idx] = FireCell(gx * 4 + 2, gy * 4 + 2);
            gx = gx + 1;
        end
        gy = gy + 1;
    end
end

process Main()
begin
    set_mode(400, 240, 32);
    set_fps(0, 0);

    cell_graph = map_new(4, 4);
    map_clear(0, cell_graph, rgba(255, 255, 255, 255));

    InitPalette();
    InitializeFire();
    SpawnFireCells();

    write_var(0, 0, 0, 0, frame_info.fps);

    repeat
        if (key(_UP))
            fire_intensity = fire_intensity + 1;
            if (fire_intensity > 35)
                fire_intensity = 35;
            end
        end

        if (key(_DOWN))
            fire_intensity = fire_intensity - 1;
            if (fire_intensity < 0)
                fire_intensity = 0;
            end
        end

        if (key(_RIGHT))
            fire_intensity = fire_intensity + 3;
            if (fire_intensity > 35)
                fire_intensity = 35;
            end
        end

        if (key(_LEFT))
            fire_intensity = fire_intensity - 3;
            if (fire_intensity < 0)
                fire_intensity = 0;
            end
        end

        UpdateFire();

        frame;
    until (key(_ESC));

    let_me_alone();
    map_unload(0, cell_graph);
end