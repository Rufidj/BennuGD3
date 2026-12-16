# Probes

Small programs that exercise one feature each. They are run by hand; most print `OK` / `FALLA`.

| File | What it checks |
|---|---|
| `bgdc_huecos.prg` | variables without initial value start at zero, also next to alignment gaps |
| `box_radio.prg` | radius returned by `BOX_GET_REAL_VERTEX` |
| `draw_blend_objeto.prg` | custom blend mode on drawing objects |
| `draw_coords.prg` | `DRAW_COORDS` returns the real position |
| `draw_multiples.prg` | multiple primitives (needs `ENABLE_MULTIDRAW`) |
| `get_dist.prg` | `GET_DIST` with decimals, negative coordinates and resolution |
| `glyph_atlas.prg`, `glyph_fnt.prg` | `GLYPH_GET` / `GLYPH_SET` on atlas and `.fnt` fonts |
| `linea_extremo.prg` | pixels covered by a line, on a map and as an object |
| `mapas_ram_gpu.prg` | RAM / texture coherence of a map |
| `media_no_admitido.prg` | `MEDIA_LOAD` of a file with a timeout |
| `onexit_con_frame.prg`, `onexit_signal.prg` | `frame` inside `ONEXIT`, and `s_kill` while in `ONEXIT` |
| `put_pixel_alpha.prg` | `MAP_PUT_PIXEL` writes the colour as is, `DRAW_POINT` blends |
| `rangechk_sobrecargas.prg` | `RANGECHK` with mixed `int` / `double` |
| `video_brillo.prg`, `video_en_pantalla.prg`, `video_get_pixel.prg` | video as a graphic (the last two need `clip420.ogv`) |
