import "mod_gfx";
import "mod_input";
import "mod_misc";

global
    int fire_buffer[6000];
    int fire_intensity;
    int fire_palette[36];
    int fire_map;
end

function int rgb565_to_argb8888(int c)
private
    int r, g, b;
begin
    r = (c >> 11) & 0x1F;
    g = (c >> 5)  & 0x3F;
    b = c & 0x1F;

    r = (r << 3) | (r >> 2);
    g = (g << 2) | (g >> 4);
    b = (b << 3) | (b >> 2);

    return rgba(r, g, b, 255);
end

function InitPalette()
private
    int i;
begin
    fire_palette[0]  = 0;
    fire_palette[1]  = 2114;
    fire_palette[2]  = 6178;
    fire_palette[3]  = 10338;
    fire_palette[4]  = 14498;
    fire_palette[5]  = 18658;
    fire_palette[6]  = 22818;
    fire_palette[7]  = 26882;
    fire_palette[8]  = 33123;
    fire_palette[9]  = 37284;
    fire_palette[10] = 41476;
    fire_palette[11] = 45573;
    fire_palette[12] = 47621;
    fire_palette[13] = 53828;
    fire_palette[14] = 53860;
    fire_palette[15] = 53860;
    fire_palette[16] = 51780;
    fire_palette[17] = 51780;
    fire_palette[18] = 51847;
    fire_palette[19] = 49831;
    fire_palette[20] = 49895;
    fire_palette[21] = 49959;
    fire_palette[22] = 50026;
    fire_palette[23] = 47978;
    fire_palette[24] = 48042;
    fire_palette[25] = 48107;
    fire_palette[26] = 46091;
    fire_palette[27] = 46091;
    fire_palette[28] = 46156;
    fire_palette[29] = 46156;
    fire_palette[30] = 46221;
    fire_palette[31] = 44173;
    fire_palette[32] = 44237;
    fire_palette[33] = 44238;
    fire_palette[34] = 50543;
    fire_palette[35] = 65535;

    i = 0;
    while (i < 36)
        fire_palette[i] = rgb565_to_argb8888(fire_palette[i]);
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

function UpdateBase()
private
    int base_x;
begin
    base_x = 0;
    while (base_x < 100)
        fire_buffer[5900 + base_x] = fire_intensity;
        base_x = base_x + 1;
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
                    fire_buffer[destination_index] = source_value - decay_value;
                else
                    fire_buffer[destination_index] = 0;
                end
            else
                decay_value = rand(0, 3);
                destination_x = fire_x - decay_value + 1;
                if (destination_x < 0)
                    destination_x = 0;
                elseif (destination_x > 99)
                    destination_x = 99;
                end
                fire_buffer[prev_row_offset + destination_x] = 0;
            end

            fire_x = fire_x + 1;
        end
        fire_y = fire_y + 1;
    end
end

function DrawFire()
private
    int draw_y;
    int draw_x;
    int row_offset;
begin
    drawing_map(0,fire_map);
    draw_y = 0;
    while (draw_y < 60)
        row_offset = draw_y * 100;
        draw_x = 0;
        while (draw_x < 100)
            draw_point(draw_x, draw_y, fire_palette[fire_buffer[row_offset + draw_x]]);
            draw_x = draw_x + 1;
        end
        draw_y = draw_y + 1;
    end
end

process Main()
begin
    set_mode(400, 240, 32);
    set_fps(0, 0);

    fire_map = map_new(100, 60);
    graph = fire_map;
    x = 200;
    y = 120;
    size = 400; // 4x -> 400x240

    InitPalette();
    InitializeFire();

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

        UpdateBase();
        UpdateFire();
        DrawFire();

        frame;

    until (key(_ESC));

    map_unload(0, fire_map);
end