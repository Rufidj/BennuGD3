#!/usr/bin/env python3
"""Genera los paquetes de consola (.pkg de PS3 y .nro de Switch) de cada programa de examples/ y games/ y, si se pide, los instala.
Uso: package_consoles.py --out <carpeta nueva> [--only nombre] [--platform ps3|switch] [--install-ps3 <dev_hdd0/game>]
                         [--install-switch <carpeta de juegos>] [--backup <carpeta>]
   <out>/<plataforma>/<nombre>/   proyecto de `bgd3c -t c --project` compilado (build-ps3/ o build-switch/) y build.log
   Lo que se vaya a sobrescribir al instalar se copia antes en <backup> (por defecto <out>/anterior). No se borra nada.
Entorno: DEVKITPRO, PS3DEV; las libbgd3core son las de build/aarch64-none-elf y build/powerpc64-ps3-elf (./build.sh switch / ps3 use_sdl2)."""
import os, sys, glob, shutil, struct, subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
B = os.environ.get('BGD_BUILD') or ROOT + '/build/linux-gnu'
out = only = inst_ps3 = inst_sw = backup = None
plats = ['ps3', 'switch']
a = sys.argv[1:]
while a:
    x = a.pop(0)
    if x == '--out': out = os.path.abspath(a.pop(0))
    elif x == '--only': only = a.pop(0)
    elif x == '--platform': plats = [a.pop(0)]
    elif x == '--install-ps3': inst_ps3 = os.path.abspath(a.pop(0))
    elif x == '--install-switch': inst_sw = os.path.abspath(a.pop(0))
    elif x == '--backup': backup = os.path.abspath(a.pop(0))
    else: sys.exit(__doc__)
if not out: sys.exit(__doc__)
backup = backup or out + '/anterior'

env = dict(os.environ, LD_LIBRARY_PATH=B + '/bin')
env.setdefault('DEVKITPRO', '/opt/devkitpro')
env.setdefault('PS3DEV', '/usr/local/ps3dev')
env.setdefault('PSL1GHT', env['PS3DEV'])
env.setdefault('BGDCORE_ROOT_PS3', ROOT + '/build/powerpc64-ps3-elf')
env.setdefault('BGDCORE_ROOT_SWITCH', ROOT + '/build/aarch64-none-elf')
env.setdefault('SDL_GPU_LIBRARY_SWITCH', ROOT + '/vendor/sdl-gpu/build/aarch64-none-elf/SDL_gpu/lib/libSDL2_gpu.a')

def title_id(sfo):
    """TITLE_ID de un PARAM.SFO (cabecera, indice de claves y tabla de datos)."""
    keys, data, n = struct.unpack_from('<III', sfo, 8)
    for i in range(n):
        ko, _, size, _, do = struct.unpack_from('<HHIII', sfo, 20 + 16 * i)
        if sfo[keys + ko:sfo.index(0, keys + ko)] == b'TITLE_ID':
            return sfo[data + do:data + do + size].rstrip(b'\0').decode()
    raise RuntimeError('PARAM.SFO sin TITLE_ID')

def install_ps3(build):
    root = build + '/pkgroot'
    with open(root + '/PARAM.SFO', 'rb') as fh: tid = title_id(fh.read())
    dst = inst_ps3 + '/' + tid
    if os.path.exists(dst):
        shutil.copytree(dst, backup + '/ps3/' + tid, dirs_exist_ok=False)
    shutil.copytree(root, dst, dirs_exist_ok=True)
    return tid

def install_switch(nro):
    dst = inst_sw + '/' + os.path.basename(nro)
    if os.path.exists(dst):
        os.makedirs(backup + '/switch', exist_ok=True)
        saved = backup + '/switch/' + os.path.basename(nro)
        if os.path.exists(saved): raise RuntimeError('ya existe la copia ' + saved)
        shutil.copy2(dst, saved)
    shutil.copy2(nro, dst)

done, failed = [], []
for prg in sorted(glob.glob(ROOT + '/examples/*/*.prg') + glob.glob(ROOT + '/games/*/*.prg')):
    d, name = os.path.dirname(prg), os.path.basename(prg)[:-4]
    if only and only not in (name, os.path.basename(d)): continue
    for plat in plats:
        pj = out + '/' + plat + '/' + name
        if os.path.exists(pj):
            failed.append((plat, name, 'ya existe ' + pj)); continue
        os.makedirs(pj)
        with open(pj + '/build.log', 'w') as log:
            r = subprocess.run([B + '/bin/bgd3c', '-t', 'c', '--project', pj, '--platform', plat, '--data', d, os.path.basename(prg)],
                               cwd=d, env=env, stdout=log, stderr=log)
            log.flush()
            if not os.path.exists(pj + '/build-' + plat + '.sh') or r.returncode:
                failed.append((plat, name, 'bgd3c')); print(plat, name, 'FALLA bgd3c', flush=True); continue
            r = subprocess.run(['sh', pj + '/build-' + plat + '.sh'], env=env, stdout=log, stderr=log, stdin=subprocess.DEVNULL)
        build = pj + '/build-' + plat
        art = glob.glob(build + ('/*.pkg' if plat == 'ps3' else '/*.nro'))
        if r.returncode or not art:
            failed.append((plat, name, 'compilacion, ver ' + pj + '/build.log')); print(plat, name, 'FALLA', flush=True); continue
        extra = ''
        try:
            if plat == 'ps3' and inst_ps3: extra = 'instalado ' + install_ps3(build)
            if plat == 'switch' and inst_sw: install_switch(art[0]); extra = 'instalado'
        except Exception as e:
            failed.append((plat, name, 'instalar: %s' % e))
        done.append((plat, name)); print(plat, name, 'ok', extra, flush=True)

print('paquetes: %d  fallos: %d' % (len(done), len(failed)))
for f in failed: print('  %s %s: %s' % f)
