# Genera los graficos (neon) y sonidos del juego, todos propios. Uso: python3 generar.py
import math, os, random, struct, wave
from PIL import Image, ImageDraw, ImageFilter, ImageChops

AQUI = os.path.dirname(os.path.abspath(__file__))
S = 3   # se dibuja mas grande y se reduce, para bordes suaves

def neon(nombre, w, h, color, dibujo, brillo=1.0, halo=6):
    """dibujo(d, ancho_linea): pinta en blanco, en coordenadas x S, la forma de luz."""
    mascara = Image.new('L', (w * S, h * S), 0)
    dibujo(ImageDraw.Draw(mascara), 2 * S)
    mascara = mascara.resize((w, h), Image.LANCZOS)
    lejos = mascara.filter(ImageFilter.GaussianBlur(halo)).point(lambda v: min(255, int(v * 2.6 * brillo)))
    cerca = mascara.filter(ImageFilter.GaussianBlur(halo / 3)).point(lambda v: min(255, int(v * 1.8 * brillo)))
    alfa = ImageChops.lighter(ImageChops.lighter(lejos, cerca), mascara)
    centro = tuple(int(c + (255 - c) * 0.75) for c in color)
    img = Image.composite(Image.new('RGB', (w, h), centro), Image.new('RGB', (w, h), color), mascara)
    img.putalpha(alfa)
    img.save(os.path.join(AQUI, nombre))

def pts(l): return [(x * S, y * S) for x, y in l]
def linea(d, l, a): d.line(pts(l), fill=255, width=int(a), joint='curve')
def circ(d, cx, cy, r, a=None):
    caja = [(cx - r) * S, (cy - r) * S, (cx + r) * S, (cy + r) * S]
    if a: d.ellipse(caja, outline=255, width=int(a))
    else: d.ellipse(caja, fill=255)

def cuadrado(lado, m):
    def f(d, a):
        linea(d, [(m, m), (lado - m, m), (lado - m, lado - m), (m, lado - m), (m, m), (lado - m, m)], a * 1.4)
        c, r = lado / 2, (lado - 2 * m) / 6
        d.rectangle([(c - r) * S, (c - r) * S, (c + r) * S, (c + r) * S], outline=255, width=int(a))
    return f

# nave (apunta a la derecha)
neon('nave.png', 72, 72, (40, 200, 255), lambda d, a: linea(d, [(58, 36), (16, 16), (27, 36), (16, 56), (58, 36), (16, 16)], a * 1.5))
neon('bala.png', 48, 22, (255, 230, 80), lambda d, a: linea(d, [(12, 11), (36, 11)], a * 2))
neon('bala_potente.png', 56, 56, (255, 60, 220), lambda d, a: (circ(d, 28, 28, 9), circ(d, 28, 28, 14, a)), 1.3, 7)

# mira del raton
def mira(d, a):
    circ(d, 24, 24, 11, a)
    for x0, y0, x1, y1 in [(24, 6, 24, 17), (24, 31, 24, 42), (6, 24, 17, 24), (31, 24, 42, 24)]: linea(d, [(x0, y0), (x1, y1)], a)
neon('mira.png', 48, 48, (80, 255, 200), mira, 1.0, 4)

# enemigos: lado del dibujo y margen para el halo
for i, (lado, color) in enumerate([(66, (255, 40, 100)), (54, (255, 220, 30)), (112, (160, 70, 255)), (62, (255, 120, 20))]):
    neon('enemigo%d.png' % i, lado, lado, color, cuadrado(lado, 16), 1.0, 7)
    neon('golpe%d.png' % i, lado, lado, (255, 255, 255), cuadrado(lado, 16), 1.6, 8)
    neon('chispa%d.png' % i, 24, 24, color, lambda d, a: circ(d, 12, 12, 3.5), 1.4, 3)

# nucleo: verde estable, ambar inestable, rojo critico
for i, color in enumerate([(30, 255, 160), (255, 180, 20), (255, 40, 40)]):
    def nuc(d, a):
        circ(d, 100, 100, 40, a * 1.6); circ(d, 100, 100, 28, a); circ(d, 100, 100, 13)
        for k in range(6):
            g = k * math.pi / 3
            linea(d, [(100 + 40 * math.cos(g), 100 + 40 * math.sin(g)), (100 + 52 * math.cos(g), 100 + 52 * math.sin(g))], a * 1.5)
    neon('nucleo%d.png' % i, 200, 200, color, nuc, 1.0, 12)

# potenciadores: energia, triple, potente, bomba
def cruz(d, a):
    circ(d, 32, 32, 18, a); linea(d, [(32, 22), (32, 42)], a * 2.5); linea(d, [(22, 32), (42, 32)], a * 2.5)
def triple(d, a):
    circ(d, 32, 32, 18, a)
    for x, y in [(41, 32), (28, 23), (28, 41)]: circ(d, x, y, 4)
def potente(d, a):
    circ(d, 32, 32, 18, a); circ(d, 32, 32, 9)
def bomba(d, a):
    circ(d, 32, 32, 18, a); circ(d, 32, 32, 10, a); circ(d, 32, 32, 3)
for i, (f, color) in enumerate([(cruz, (50, 255, 90)), (triple, (255, 230, 40)), (potente, (255, 60, 220)), (bomba, (60, 220, 255))]):
    neon('potenciador%d.png' % i, 64, 64, color, f, 1.0, 6)

# onda del pulso electromagnetico
neon('onda.png', 512, 512, (80, 210, 255), lambda d, a: circ(d, 256, 256, 236, a * 3), 1.2, 9)

# ---- tipografia de neon propia: cada letra son trazos sobre una rejilla de 4 x 6 ----
def T(t): return [[(int(p[0]), int(p[1])) for p in trazo.split()] for trazo in t.split(',')]
LETRAS = {
 'A':'06 02 20 42 46,04 44', 'B':'00 06 36 45 44 33 03,00 30 41 42 33', 'C':'41 30 10 01 05 16 36 45', 'D':'00 06 26 44 42 20 00',
 'E':'40 00 06 46,03 33', 'F':'40 00 06,03 33', 'G':'41 30 10 01 05 16 36 45 43 23', 'H':'00 06,40 46,03 43', 'I':'10 30,20 26,16 36',
 'J':'40 45 36 16 05', 'K':'00 06,40 03 46', 'L':'00 06 46', 'M':'06 00 23 40 46', 'N':'06 00 46 40', 'O':'10 30 41 45 36 16 05 01 10',
 'P':'06 00 30 41 42 33 03', 'Q':'10 30 41 45 36 16 05 01 10,24 46', 'R':'06 00 30 41 42 33 03,23 46',
 'S':'41 30 10 01 02 13 33 44 45 36 16 05', 'T':'00 40,20 26', 'U':'00 05 16 36 45 40', 'V':'00 26 40', 'W':'00 16 23 36 40',
 'X':'00 46,40 06', 'Y':'00 23 40,23 26', 'Z':'00 40 06 46',
 '0':'10 30 41 45 36 16 05 01 10,14 32', '1':'11 20 26,16 36', '2':'01 10 30 41 42 06 46', '3':'00 40 23 33 44 45 36 16 05',
 '4':'30 04 44,30 36', '5':'40 00 03 33 44 45 36 06', '6':'30 03 05 16 36 45 44 33 03', '7':'00 40 16', 
 '8':'10 30 41 42 33 13 02 01 10,13 04 05 16 36 45 44 33', '9':'16 43 41 30 10 01 02 13 43',
 '-':'13 33', '+':'13 33,22 24', '.':'25 26', ',':'25 17', ':':'22 22,25 25', '!':'20 24,26 26', '/':'06 40',
 '(':'30 21 25 36', ')':'10 21 25 16', '<':'30 03 36', '>':'10 43 16', '_':'06 46', "'":'20 21', '?':'01 10 30 41 42 23 24,26 26',
}

def trazos(d, letra, x0, y0, u, a):
    for t in T(LETRAS[letra]):
        l = [(x0 + px * u, y0 + py * u) for px, py in t]
        if len(set(l)) == 1: circ(d, l[0][0], l[0][1], a / S * 0.75)
        else:
            linea(d, l, a)
            for px, py in l: circ(d, px, py, a / S * 0.5)

def fuente(nombre, u, color, halo, grosor):
    """rejilla de 16 x 4 celdas con los caracteres 32..95"""
    m = int(halo * 2 + 2)
    cw, ch = int(4 * u + 2 * m), int(6 * u + 2 * m)
    def f(d, a):
        for c in range(32, 96):
            if chr(c) in LETRAS:
                trazos(d, chr(c), (c - 32) % 16 * cw + m, (c - 32) // 16 * ch + m, u, a * grosor)
    neon(nombre, cw * 16, ch * 4, color, f, 0.8, halo)
    img = Image.open(os.path.join(AQUI, nombre))
    img.putalpha(img.getchannel('A').point(lambda v: 0 if v < 40 else v))   # el halo tenue separaria demasiado las letras
    img.save(os.path.join(AQUI, nombre))
    print(nombre, cw, ch)

fuente('fuente_hud.png', 2.3, (40, 200, 255), 1.6, 0.8)
fuente('fuente_media.png', 4.5, (255, 220, 40), 3.0, 1.0)
fuente('fuente_grande.png', 6.5, (255, 50, 160), 4.0, 1.3)
fuente('fuente_apagada.png', 6.5, (70, 90, 150), 2.5, 1.0)

def titulo(d, a):
    u = 32
    for i, c in enumerate('CORE'):
        trazos(d, c, 56 + i * 6 * u, 56, u, a * 4)
neon('titulo.png', 56 * 2 + 22 * 32, 56 * 2 + 6 * 32, (30, 255, 190), titulo, 1.0, 12)

# ---- sonidos ----
R = 22050
def guarda(nombre, m):
    with wave.open(os.path.join(AQUI, nombre), 'wb') as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(R)
        w.writeframes(b''.join(struct.pack('<h', int(max(-1, min(1, v)) * 32000)) for v in m))

def tono(f0, f1, dur, vol, cuadrada=False, cae=2):
    fase, out, n = 0.0, [], int(R * dur)
    for i in range(n):
        k = i / n
        fase += (f0 + (f1 - f0) * k) / R
        s = math.sin(2 * math.pi * fase)
        if cuadrada: s = 1.0 if s > 0 else -1.0
        out.append(s * vol * (1 - k) ** cae)
    return out

def ruido(dur, vol, suave):
    y, out, n = 0.0, [], int(R * dur)
    for i in range(n):
        y += (random.uniform(-1, 1) - y) * suave
        out.append(y * vol * (1 - i / n) ** 2)
    return out

def suma(a, b):
    n = max(len(a), len(b))
    return [(a[i] if i < len(a) else 0) + (b[i] if i < len(b) else 0) for i in range(n)]

random.seed(7)
guarda('disparo.wav', tono(900, 250, 0.07, 0.18, True))
# un sonido por arma: triple = tres chirridos agudos casi juntos; potente = golpe grave que cae
guarda('disparo_triple.wav', suma(suma(tono(1500, 500, 0.09, 0.11, True), [0.0] * int(R * 0.015) + tono(1900, 700, 0.08, 0.1, True)), [0.0] * int(R * 0.03) + tono(1200, 400, 0.08, 0.1, True)))
guarda('disparo_potente.wav', suma(suma(tono(320, 55, 0.22, 0.55, cae=1), tono(650, 110, 0.18, 0.14, True)), ruido(0.1, 0.5, 0.15)))
guarda('toque.wav', tono(500, 300, 0.05, 0.3))
guarda('explosion.wav', suma(ruido(0.35, 1.4, 0.25), tono(140, 40, 0.3, 0.5)))
guarda('nucleo.wav', suma(ruido(0.6, 1.8, 0.07), tono(90, 30, 0.6, 0.9)))
guarda('oleada.wav', tono(392, 392, 0.12, 0.3, True) + tono(523, 523, 0.12, 0.3, True) + tono(784, 784, 0.3, 0.3, True))
guarda('premio.wav', tono(600, 900, 0.08, 0.3, cae=1) + tono(900, 1500, 0.14, 0.3, cae=1))
guarda('pulso.wav', suma(tono(80, 1400, 0.5, 0.6, cae=1), ruido(0.5, 0.9, 0.5)))
guarda('final.wav', suma(ruido(1.8, 2.2, 0.05), tono(120, 20, 1.8, 0.9, cae=1)))
