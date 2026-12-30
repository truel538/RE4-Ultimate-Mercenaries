# -*- coding: utf-8 -*-
"""Creador de personajes de RE4 Mercenario. Abre una pagina local en el navegador; no usa internet ni instala nada.
Lo abre el launcher, con el Python que va en la carpeta python. Solo usa lo que trae Python."""
import os, re, sys, json, time, shutil, struct, threading, subprocess, tempfile, unicodedata, webbrowser, zipfile
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import quote, unquote, urlparse, parse_qs

AQUI = os.path.dirname(os.path.abspath(__file__)); RAIZ = os.path.dirname(AQUI)
PJ = os.path.join(RAIZ, 'personajes'); GUARDADOS = os.path.join(RAIZ, 'guardados'); WEB = os.path.join(AQUI, 'web')
MODELOS = os.path.join(AQUI, '_modelos'); AUDIOS = os.path.join(AQUI, '_audios'); ORIGINALES = os.path.join(AQUI, '_originales'); GUIAS = os.path.join(AQUI, 'guias'); PUERTO = int(os.environ.get('CREADOR_PUERTO', 8643))
WIN = os.name == 'nt'; ultimo = [time.time()]; candado = threading.RLock()

# archivo de modelo del juego -> base, traje, como se llama
PL = {'00': ('leon', 0, 'Leon con chaqueta'), '08': ('leon', 1, 'Leon sin chaqueta'), '09': ('leon', 2, 'Leon sin chaqueta (2)'), '10': ('leon', 3, 'Leon policía (Especial 1)'),
      '19': ('leon', 4, 'Leon mafioso (Especial 2)'), '0b': ('ada', 0, 'Ada de Mercenarios'), '0c': ('ada', 1, 'Ada con vestido'), '16': ('ada', 3, 'Ada de Separate Ways'),
      '06': ('hunk', 0, 'HUNK'), '0a': ('krauser', 0, 'Krauser'), '0d': ('wesker', 0, 'Wesker')}
ASHLEY = {'01', '05', '17'}
DEFECTO = {'leon': 1, 'ada': 0, 'hunk': 0, 'krauser': 0, 'wesker': 0}
SONIDOS = ('golpe', 'muerte', 'headshot', 'rompecuello', 'granada', 'agarre', 'patada', 'suplex', 'rodillazo', 'palma', 'patada2', 'inicio', 'curarse', 'jefe', 'reloj', 'poco_tiempo', 'se_acabo', 'racha', 'poca_vida', 'respiracion', 'esfuerzo')
IMAGENES = ('icono.png', 'retrato.png', 'nombre.png', 'nombre_menu.png', 'maletin.png', 'resultado.png')
MUSICA = ('musica.mp3', 'musica.wav', 'musica.wma')
PERMITIDOS = set(IMAGENES) | set(MUSICA) | {'sonidos/%s.wav' % s for s in SONIDOS}

import mapas as MAPAS
import idioma as ID
import exportar as EXP
Aviso = MAPAS.Mal

# ---------- voces que ya trae el modelo ----------
BANCO = {'leon': 'pl00', 'ada': 'pl0b', 'hunk': 'pl06', 'krauser': 'pl0a', 'wesker': 'pl0d'}
# numero de grabacion de cada accion dentro del banco (sale de cruzar los pedidos del juego con los .xsb). Tirar granadas y los headshots no tienen voz
VOCES = {'leon': {'golpe': (39, 38, 37, 35), 'agarre': (32,), 'muerte': (33, 34), 'patada': (29,), 'respiracion': (68, 67, 66), 'esfuerzo': (26,)}, 'ada': {'golpe': (50, 51, 52, 54), 'agarre': (57,), 'muerte': (56, 55), 'patada': (59,), 'respiracion': (47, 48, 49), 'esfuerzo': (60,)},
         'hunk': {'golpe': (52, 53, 54, 56), 'agarre': (59,), 'muerte': (58, 57), 'patada': (62,), 'respiracion': (50, 51), 'esfuerzo': (63,)}, 'krauser': {'golpe': (54, 55, 56, 58), 'agarre': (61,), 'muerte': (60, 59), 'patada': (64,), 'respiracion': (52, 53), 'esfuerzo': (65,)},
         'wesker': {'golpe': (50, 51, 52, 54), 'agarre': (57,), 'muerte': (56, 55), 'patada': (59,), 'respiracion': (47, 48, 49), 'esfuerzo': (60,)}}
_bancos = {}

DEL_JUEGO = {'pl08.udas.lfs': 'Em', 'pl0b.udas.lfs': 'Em', 'wep02.udas.lfs': 'Em', '01000008.pack.yz2.lfs': 'ImagePackHD', **{'wep%02d.udas.lfs' % n: 'Em' for n in (*range(22), 24, 25, 30, 31, 32, 33, 34, 38, 39, 40, 46, 48, 49, 51, 52, 55)}}
# las armas con los movimientos de Ada: se arman con los archivos del juego de cada uno y las comparten todos los que se mueven como ella
ARMAS_ADA = ['wep%02d' % n for n in (*range(22), 24, 25, 31, 32, 33, 46, 51, 52, 55)]
def carpeta_ada(): return os.path.join(PJ, '_comun', 'ada', 'Em')
def archivo_ada(n): return os.path.join(carpeta_ada(), '..', 'patada.fcv') if n == 'patada' else os.path.join(carpeta_ada(), n + '.udas')

# las fotos de los objetos y del maletin salen del juego de cada uno: la pagina las hace la primera vez y quedan en _piezas
PIEZAS = os.path.join(AQUI, '_piezas')
MALETIN_V = 4                                                # si cambia como se limpia el maletin vacio o se agrega un objeto, se vuelven a hacer
def pieza(n): return re.fullmatch(r'\d{1,3}\.png|maletin_vacio\.png', n) is not None
def faltan_piezas(): return not (os.path.isfile(os.path.join(PIEZAS, 'maletin_vacio.png')) and os.path.isfile(os.path.join(PIEZAS, 'version_%d' % MALETIN_V))) and not os.path.isfile(os.path.join(WEB, 'img', 'maletin_vacio.png'))
def de_piezas(que, n=''):
    if que == 'objetos': l = ['SS/%s/ss_pzzl.dat' % x for x in ('eng', 'esp', 'fra', 'ger', 'ita', 'jpn', 'chs', 'cht')]
    elif que == 'maletin': l = ['ImagePackHD/3300000%s.pack' % x for x in '05123469']
    elif que == 'texturas' and re.fullmatch(r'[0-9a-f]{8}', n): l = [c + '/' + n + x for c in ('ImagePackHD', 'ImagePack') for x in ('.pack', '.pack.yz2')]
    elif que in ('modelo', 'piel') and re.fullmatch(r'0[0-9a-f]{2}', n): l = ['SS/item/idm%s.%s' % (n, 'bin' if que == 'modelo' else 'tpl')]
    else: raise Aviso('Archivo no válido.')
    for x in l:
        p = MAPAS.ruta_juego(juego(), x)[0] if juego() else None
        if p:
            with open(p, 'rb') as f: return f.read()
    raise Aviso('Ultimate Mercenaries no encuentra el juego instalado.')

def juego():
    if os.environ.get('RE4_JUEGO'): return os.environ['RE4_JUEGO']   # lo pasa el launcher
    try:                                                              # la que tiene guardada
        with open(os.path.join(RAIZ, 'launcher.ini'), encoding='utf-8') as f: m = re.search(r'(?m)^juego *= *(.+?) *$', f.read())
        return m.group(1) if m else ''
    except (OSError, UnicodeError): return ''

def leer_banco(p):
    """XWB de XACT 3: devuelve (datos, [(formato, canales, hz, alineacion, bits, inicio, largo)])"""
    try: k = (p, os.path.getmtime(p))
    except OSError: return None
    if k not in _bancos:
        r = None
        with open(p, 'rb') as f: d = f.read()
        try:
            if d[:4] == b'WBND':
                s = [struct.unpack_from('<II', d, 12 + 8 * i) for i in range(5)]; fl, n = struct.unpack_from('<II', d, s[0][0]); t = struct.unpack_from('<I', d, s[0][0] + 72)[0]
                if not fl & 0x20000 and t >= 16:
                    r = (d, [(x & 3, (x >> 2) & 7, (x >> 5) & 0x3FFFF, (x >> 23) & 255, 16 if x >> 31 else 8, s[4][0] + a, b) for x, a, b in (struct.unpack_from('<4xIII', d, s[1][0] + i * t) for i in range(n))])
        except struct.error: r = None
        if len(_bancos) > 6: _bancos.clear()
        _bancos[k] = r
    return _bancos[k]

def adpcm(b, ch, al):
    """MS-ADPCM a PCM de 16 bits"""
    A = (230, 230, 230, 230, 307, 409, 512, 614, 768, 614, 512, 409, 307, 230, 230, 230); C1 = (256, 512, 0, 192, 240, 460, 392); C2 = (0, -256, 0, 64, 0, -208, -232); bl = (al + 22) * ch; o = []
    for p in range(0, len(b) - 7 * ch + 1, bl):
        q = b[p:p + bl]
        if len(q) < 7 * ch: break
        pr = [min(6, q[c]) for c in range(ch)]; de = [struct.unpack_from('<h', q, ch + 2 * c)[0] for c in range(ch)]; s1 = [struct.unpack_from('<h', q, 3 * ch + 2 * c)[0] for c in range(ch)]; s2 = [struct.unpack_from('<h', q, 5 * ch + 2 * c)[0] for c in range(ch)]
        o += s2; o += s1; c = 0
        for x in q[7 * ch:]:
            for n in (x >> 4, x & 15):
                v = max(-32768, min(32767, ((s1[c] * C1[pr[c]] + s2[c] * C2[pr[c]]) >> 8) + (n - 16 if n > 7 else n) * de[c])); s2[c] = s1[c]; s1[c] = v; o.append(v); de[c] = max(16, A[n] * de[c] >> 8); c = (c + 1) % ch
    return struct.pack('<%dh' % len(o), *o)

def grabacion(banco, i):
    if not banco or i >= len(banco[1]): return None
    f, ch, hz, al, bits, a, n = banco[1][i]; b = banco[0][a:a + n]
    if f == 2: b = adpcm(b, ch, al); bits = 16
    elif f != 0: return None
    if not ch or not b: return None
    return b'RIFF' + struct.pack('<I', 36 + len(b)) + b'WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, ch, hz, hz * ch * bits // 8, ch * bits // 8, bits) + b'data' + struct.pack('<I', len(b)) + b

def bancos(p, base):
    n = BANCO.get(base, 'pl00') + '.xwb'; j = juego(); return leer_banco(os.path.join(p, 'snd', n)), leer_banco(os.path.join(j, 'BIO4', 'snd', n)) if j else None

def estilo_de(r): return r.get('movimientos') if r.get('movimientos') in VOCES else r['base']

def voz_de(p, r):                                           # habla con la voz del estilo que eligio, salvo que el modelo traiga la suya
    e = estilo_de(r); return e if e != r['base'] and not os.path.isfile(os.path.join(p, 'snd', BANCO.get(r['base'], 'pl00') + '.xwb')) else r['base']

def voces(p, base):
    mio, orig = bancos(p, base); r = {}
    for ev, l in VOCES.get(base, {}).items():
        b = mio or orig
        if not b: continue
        l = [i for i in l if i < len(b[1]) and b[1][i][0] in (0, 2)]
        if not l: continue
        dato = lambda q, i: q[0][q[1][i][5]:q[1][i][5] + q[1][i][6]] if i < len(q[1]) else b''
        r[ev] = {'n': len(l), 'modelo': bool(mio and (not orig or any(dato(mio, i) != dato(orig, i) for i in l)))}
    return r

# ---------- personajes ----------
def carpeta(d, crear=False):
    if not d or d.startswith(('_', '.')) or re.search(r'[\\/:*?"<>|]', d) or '..' in d: raise Aviso('Personaje no válido.')
    for base in (PJ, GUARDADOS):
        p = os.path.join(base, d)
        if os.path.isfile(os.path.join(p, 'personaje.ini')): return p
    raise Aviso('Ese personaje ya no está.')

def simple(s):
    s = unicodedata.normalize('NFKD', s).encode('ascii', 'ignore').decode(); return re.sub(r'\s+', ' ', re.sub(r'[^A-Za-z0-9 _-]', '', s)).strip(' .')

def leer_ini(p):
    r = {'nombre': '', 'base': 'leon', 'traje': None, 'objetos': [], 'sonoridad_musica': 0, 'tamano': 100, 'vida': 100, 'movimientos': '', 'extra': [], 'notas': []}
    with open(os.path.join(p, 'personaje.ini'), encoding='utf-8-sig', errors='replace') as f: lineas = f.read().splitlines()
    for l in lineas:
        t = l.strip()
        if t.startswith('#'):
            if not r['nombre'] and t != '# Personaje de Mercenarios': r['notas'].append(t)
            continue
        if '=' not in t: continue
        k, v = [x.strip() for x in t.split('=', 1)]
        if k == 'objeto':
            q = [x.strip() for x in v.split(',')]
            try:
                o = {'id': int(q[0]), 'n': int(q[1]) if len(q) > 1 else 1, 'nivel': q[2] if len(q) > 2 else '0000'}
                if len(q) >= 5: o['x'], o['y'], o['g'] = int(q[3]), int(q[4]), int(q[5]) if len(q) > 5 else 0
                r['objetos'].append(o)
            except ValueError: pass
        elif k in ('volumen', 'volumen_musica'): pass            # de antes: ahora el volumen se ajusta solo
        elif k in ('sonoridad_musica', 'traje', 'tamano', 'vida'):
            try: r[k] = int(v)
            except ValueError: pass
        elif k in ('nombre', 'base', 'movimientos'): r[k] = v
        else: r['extra'].append('%s = %s' % (k, v))
    return r

def escribir_ini(p, r):
    L = ['# Personaje de Mercenarios'] + r.get('notas', []) + ['nombre = ' + r['nombre'], '# base: leon, ada, krauser, hunk o wesker (movimientos, golpes y voz)', 'base = ' + r['base']]
    if r.get('traje') is not None: L.append('traje = %d' % r['traje'])
    e = estilo_de(r); antes = ((meta(p).get('modelo') or {}).get('mov')) or 'leon'      # el cuerpo de uno viejo puede tener puestos los de Ada
    if e != r['base'] or (r['base'] == 'leon' and antes != 'leon' and os.path.isfile(os.path.join(p, 'Em', 'pl08.udas'))): L += ['# de quien son los ataques, los movimientos y la voz: leon, ada, krauser, hunk o wesker', 'movimientos = ' + e]
    if r.get('vida', 100) != 100: L += ['# vida maxima, de 25 a 300 (100 es la normal)', 'vida = %d' % r['vida']]
    if r.get('tamano', 100) != 100: L += ['# tamano en el juego, de 50 a 150 (100 es el normal)', 'tamano = %d' % r['tamano']]
    L += ['# objeto = id, cantidad, nivel, columna, fila, giro (el nivel solo va en las armas; la primera es la que lleva en la mano)', '# nivel: capacidad, recarga, velocidad y potencia, cada una contando desde 0']
    for o in r['objetos']:
        l = 'objeto = %d,%d,%s' % (o['id'], o['n'], o.get('nivel') or '0000')
        if o.get('x') is not None: l += ',%d,%d,%d' % (o['x'], o['y'], o.get('g', 0))
        L.append(l)
    L += r.get('extra', [])
    if r.get('sonoridad_musica'): L += ['# que tan fuerte es el archivo de musica (lo mide el creador): con eso el mod la deja al volumen de las del juego', 'sonoridad_musica = %d' % r['sonoridad_musica']]
    L.append('')
    tmp = os.path.join(p, 'personaje.ini.tmp')
    with open(tmp, 'w', encoding='utf-8', newline='\r\n') as f: f.write('\n'.join(L))
    os.replace(tmp, os.path.join(p, 'personaje.ini'))

def meta(p, nuevo=None):
    a = os.path.join(p, 'creador.json'); m = {}
    if os.path.isfile(a):
        try:
            with open(a, encoding='utf-8') as f: m = json.load(f)
        except ValueError: pass
    if nuevo is not None:
        m.update(nuevo)
        with open(a, 'w', encoding='utf-8') as f: json.dump(m, f, ensure_ascii=False, indent=1)
    return m

def archivos(p):
    r = {}
    for n in PERMITIDOS:
        a = os.path.join(p, *n.split('/'))
        if os.path.isfile(a): r[n] = int(os.path.getmtime(a))
    return r

def convertido(d, mo):                                       # hecho aca con el conversor (los mods bajados no se tocan)
    ops = (mo or {}).get('opciones') or []
    return len(ops) == 1 and (ops[0].get('em') or '').endswith('/Em/pl08.udas') and (ops[0].get('pack') or '').endswith('/ImagePackHD/01000008.pack') and not ops[0].get('voz') and not ops[0].get('extra')

def original(d, mo):                                         # el archivo 3D tal como se subio y los ajustes con los que se convirtio, para poder modificarlo
    b = os.path.join(ORIGINALES, d)
    try:
        with open(os.path.join(b, 'ajustes.json'), encoding='utf-8') as h: r = json.load(h)
        return r if r.get('titulo') == (mo or {}).get('titulo') and os.path.isfile(os.path.join(b, 'modelo.glb')) else None
    except (OSError, ValueError, AttributeError): return None

def ficha(d):
    p = carpeta(d); r = leer_ini(p); r['movimientos'] = estilo_de(r); m = meta(p); e = os.path.join(p, 'Em')
    r.update(dir=d, activo=os.path.dirname(p) == PJ, archivos=archivos(p), balance=m.get('balance', {}), mano=m.get('mano'), maletin_v=m.get('maletin_v'),
             modelo=dict(m['modelo'], avisos=avisos(m['modelo'])) if m.get('modelo') else None, recortes=m.get('recortes', {}), voces=voces(p, voz_de(p, r)), vozDe=voz_de(p, r), fuentes=[s for s in SONIDOS if os.path.isfile(os.path.join(AUDIOS, d, s + '.wav'))], tieneModelo=os.path.isdir(e) and bool(os.listdir(e)), convertido=convertido(d, m.get('modelo')) and os.path.isfile(os.path.join(e, 'pl08.udas')))
    r['original'] = original(d, m.get('modelo')) if r['convertido'] else None; del r['extra'], r['notas']; return r

def lista():
    r = []
    for base, act in ((PJ, True), (GUARDADOS, False)):
        if not os.path.isdir(base): continue
        for d in sorted(os.listdir(base), key=str.lower):
            if d.startswith(('_', '.')) or not os.path.isfile(os.path.join(base, d, 'personaje.ini')): continue
            try: f = ficha(d)
            except (OSError, Aviso): continue
            r.append({k: f[k] for k in ('dir', 'nombre', 'base', 'movimientos', 'activo', 'archivos', 'tieneModelo')} | {'armas': len(f['objetos'])})
    return r

def numero():
    n = 0
    for base in (PJ, GUARDADOS):
        if os.path.isdir(base):
            for d in os.listdir(base):
                m = re.match(r'(\d+)', d)
                if m: n = max(n, int(m.group(1)))
    return n + 1

def nombre_ok(n, menos=None):
    n = re.sub(r'\s+', ' ', re.sub(r'[\x00-\x1f=#]', '', n or '')).strip()[:24]
    if not simple(n): raise Aviso('Pon un nombre con letras o números.')
    for x in lista():
        if x['dir'] != menos and x['nombre'].lower() == n.lower(): raise Aviso('Ya hay un personaje que se llama %s. Usan el nombre para guardar los récords, así que tiene que ser distinto.' % n)
    return n

def nuevo(j):
    n = nombre_ok(j.get('nombre')); base = 'leon'                # hasta que se elija un modelo; despues lo decide el modelo
    d = '%02d %s' % (numero(), simple(n)); p = os.path.join(PJ, d); os.makedirs(os.path.join(p, 'sonidos'))
    escribir_ini(p, {'nombre': n, 'base': base, 'traje': DEFECTO[base], 'objetos': []}); return ficha(d)

def importar(ruta):                                          # un personaje exportado, de aca o de otra persona
    o = EXP.trae_personaje(ruta, PERMITIDOS); r = leer_ini(o)
    if r['base'] not in VOCES: raise Aviso('A ese personaje le falta su ficha (personaje.ini).')
    if r['movimientos'] not in VOCES: r['movimientos'] = ''
    r['objetos'] = [x for x in r['objetos'][:64] if re.fullmatch(r'\d{4}', x['nivel'])]; r['notas'] = r['notas'][:20]; r['extra'] = [x for x in r['extra'] if re.fullmatch(r'[a-z_]{1,24} = [\w ,.#-]{0,80}', x)][:20]
    for k, a, b, v in (('sonoridad_musica', 0, 600, 0), ('tamano', 50, 150, 100), ('vida', 25, 300, 100)): r[k] = min(b, max(a, r[k]))
    b = re.sub(r'\s+', ' ', re.sub(r'[\x00-\x1f=#]', '', r['nombre'])).strip()[:24]; b = b if simple(b) else 'Personaje'; ya = {x['nombre'].lower() for x in lista()}; n = b; k = 2
    while n.lower() in ya: n = '%s %d' % (b[:21].strip(), k); k += 1
    r['nombre'] = n; escribir_ini(o, r); d = '%02d %s' % (numero(), simple(n)); os.makedirs(PJ, exist_ok=True)
    if n != b:                                                # los carteles dicen el otro nombre: la pagina los hace de nuevo
        for x in ('nombre.png', 'nombre_menu.png'):
            if os.path.isfile(os.path.join(o, x)): os.remove(os.path.join(o, x))
    shutil.move(o, os.path.join(PJ, d)); return ficha(d)

def guardar(d, j):
    p = carpeta(d); r = leer_ini(p); m = {}
    if 'nombre' in j: r['nombre'] = nombre_ok(j['nombre'], d)
    if 'sonoridad_musica' in j: r['sonoridad_musica'] = max(0, min(600, int(j['sonoridad_musica'])))
    if 'tamano' in j: r['tamano'] = max(50, min(150, int(j['tamano'])))
    if 'vida' in j: r['vida'] = max(25, min(300, int(j['vida'])))
    if 'objetos' in j:
        r['objetos'] = [{'id': int(o['id']), 'n': max(1, min(999, int(o['n']))), 'nivel': o['nivel'] if re.fullmatch(r'[0-6]{4}', str(o.get('nivel'))) else '0000',
                         'x': int(o['x']), 'y': int(o['y']), 'g': int(o['g']) & 3} for o in j['objetos'][:60]]
        r['notas'] = [x for x in r['notas']]
    for k in ('balance', 'mano', 'recortes', 'maletin_v'):
        if k in j: m[k] = j[k]
    escribir_ini(p, r); meta(p, m); return ficha(d)

def mover(src, dst):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst): raise Aviso('Ya existe una carpeta con ese nombre.')
    shutil.move(src, dst)

def eliminar(d, p):
    """Borra el personaje y todo lo que el creador guardo de el. Primero lo aparta entero: si algun archivo esta abierto, no borra nada"""
    b = os.path.join(AQUI, '_borrar'); shutil.rmtree(b, ignore_errors=True); os.makedirs(b, exist_ok=True); t = tempfile.mkdtemp(dir=b)
    try: os.rename(p, os.path.join(t, 'personaje'))
    except OSError: raise Aviso('No se pudo eliminar porque alguno de sus archivos está abierto. Cierra el juego y prueba de nuevo.')
    for x in (os.path.join(MODELOS, d), os.path.join(MODELOS, '_3d ' + d), os.path.join(MODELOS, '_' + d), os.path.join(AUDIOS, d), os.path.join(ORIGINALES, d), b): shutil.rmtree(x, ignore_errors=True)

# ---------- modelos ----------
PATRON = re.compile(r'(?:^|/)(pl[0-9a-f]{2}\.(?:udas|das)(?:\.lfs)?|wep[0-9a-f]{2}\.(?:udas|das)(?:\.lfs)?|ss_wep[0-9]{2}\.dat(?:\.lfs)?|[0-9a-f]{8}\.pack(?:\.yz2)?(?:\.lfs)?|pl[0-9a-f]{2}\.xwb)$', re.I)

def programas():
    r = [os.path.join(os.environ.get(v, ''), '7-Zip', '7z.exe') for v in ('ProgramFiles', 'ProgramFiles(x86)')]
    return [x for x in r if os.path.isfile(x)], [x for v in ('ProgramFiles', 'ProgramFiles(x86)') for x in [os.path.join(os.environ.get(v, ''), 'WinRAR', 'UnRAR.exe')] if os.path.isfile(x)]

def correr(c):
    return subprocess.run(c, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=0x08000000 if WIN else 0)

def extraer(arch, dest):
    if zipfile.is_zipfile(arch):
        with zipfile.ZipFile(arch) as z:
            for i in z.infolist():
                n = i.filename.replace('\\', '/')
                if i.is_dir() or '..' in n.split('/') or not (PATRON.search(n) or re.search(r'(xfile|\.pak$|natives|\.zip$|\.7z$|\.rar$|game\.exe|\.(?:glb|fbx|tga|png|jpe?g|bmp)$)', n, re.I)): continue
                if i.flag_bits & 1: raise Aviso('El archivo tiene contraseña. Descomprímelo y suelta la carpeta.')
                o = os.path.join(dest, *[re.sub(r'[:*?"<>|]', '_', x) for x in n.split('/') if x]); os.makedirs(os.path.dirname(o), exist_ok=True)
                with z.open(i) as a, open(o, 'wb') as b: shutil.copyfileobj(a, b, 1 << 20)
        return
    siete, rar = programas(); intentos = [[x, 'x', '-y', '-p-', '-o' + dest, arch] for x in siete] + [[x, 'x', '-y', '-p-', arch, dest + os.sep] for x in rar if arch.lower().endswith('.rar')]
    tar = os.path.join(os.environ.get('SystemRoot', r'C:\Windows'), 'System32', 'tar.exe') if WIN else shutil.which('bsdtar')
    if tar and os.path.isfile(tar): intentos.append([tar, '-xf', arch, '-C', dest])
    for c in intentos:
        try:
            if correr(c).returncode == 0 and any(f for _, _, f in os.walk(dest)): return
        except OSError: pass
        shutil.rmtree(dest, ignore_errors=True); os.makedirs(dest)
    raise Aviso('No se pudo abrir ese archivo con lo que hay en esta PC. Descomprímelo (clic derecho, Extraer) y suelta aquí la carpeta, o instala 7-Zip, que es gratis.')

def analizar(raiz):
    """Busca modelos de jugador. Devuelve opciones: cada una es un modelo (plXX) dentro de una carpeta del mod."""
    todo = []
    for b, _, fs in os.walk(raiz):
        for f in fs: todo.append(os.path.relpath(os.path.join(b, f), raiz).replace('\\', '/'))
    baj = [x.lower() for x in todo]; g = {}; voces = []
    for x in todo:
        m = PATRON.search(x)
        if not m: continue
        f = m.group(1).lower(); q = x.split('/'); pad = q[-2].lower() if len(q) > 1 else ''; r = q[:-2] if pad in ('em', 'imagepack', 'imagepackhd', 'snd') else q[:-3] if pad == 'cmn' else q[:-1]
        if r and r[-1].lower() == 'bio4': r = r[:-1]
        r = '/'.join(r); v = g.setdefault(r, {'em': {}, 'hd': {}, 'sd': {}, 'arma': [], 'tex': []})
        if f.startswith('pl') and f.endswith('.xwb'): voces.append((r, f[2:4], x))
        elif f.startswith('pl'): v['em'][f[2:4]] = x
        elif 'wep' in f: v['arma'].append(x)                   # armas con las manos de ese personaje
        elif f[:2] in ('02', '20') and pad != 'imagepack': v['tex'].append(x)
        elif f.startswith('01000'): v['sd' if pad == 'imagepack' else 'hd'][f[6:8]] = x
    ops = []
    for r, v in g.items():
        for pl in sorted(set(v['em']) | set(v['hd']) | set(v['sd'])):
            em = v['em'].get(pl); pk = v['hd'].get(pl) or v['sd'].get(pl)
            if em and not pk:                                  # hay mods que separan modelo y texturas en carpetas hermanas
                cand = [w['hd'].get(pl) or w['sd'].get(pl) for k, w in g.items() if k != r and (w['hd'].get(pl) or w['sd'].get(pl)) and not w['em'].get(pl)]
                pk = cand[0] if cand else None
            if not em and any(w['em'].get(pl) for w in g.values()): continue
            if pl in PL: ops.append({'raiz': r, 'pl': pl, 'em': em, 'pack': pk, 'sd': bool(pk and pk in v['sd'].values()), 'base': PL[pl][0], 'traje': PL[pl][1], 'reemplaza': PL[pl][2]})
            elif pl in ASHLEY: ops.append({'raiz': r, 'pl': pl, 'ashley': True})
    ash = [o for o in ops if o.get('ashley')]; ops = [o for o in ops if not o.get('ashley')]
    for o in ops:
        v = g[o['raiz']]; o['extra'] = v['arma'] + v['tex'] if v['arma'] else []
        w = [x for x in voces if x[1] in (o['pl'], {'leon': '00', 'ada': '0b', 'hunk': '06', 'krauser': '0a', 'wesker': '0d'}[o['base']])]
        o['voz'] = w[0][2] if w else None; o['nombre'] = (o['raiz'].split('/')[-1] or 'Modelo') + ' · reemplaza a ' + o['reemplaza']
    if ops: return ops
    if any(x.endswith(('.zip', '.7z', '.rar')) for x in baj): raise Aviso('Dentro de ese archivo hay otro comprimido. Descomprímelo y elige el de dentro.')
    if any('xfile' in x or x.endswith('game.exe') or x.endswith('.xscr') for x in baj): raise Aviso('Ese mod es para la versión vieja de 2007 (Ubisoft). Busca uno que diga UHD o 2014.')
    if any(x.endswith('.pak') or 'natives' in x.split('/') for x in baj): raise Aviso('Ese mod es para el Resident Evil 4 Remake. Busca uno de Resident Evil 4 (2005), Ultimate HD Edition.')
    if ash: raise Aviso('Ese modelo reemplaza a Ashley, y Ashley no tiene los movimientos para Mercenarios. Busca uno que reemplace a Leon, Ada, HUNK, Krauser o Wesker.')
    raise Aviso('No se encontró ningún modelo de jugador ahí dentro. Tiene que traer un archivo que se llame algo como Em\\pl00.udas.')

def puntaje(o):
    t = o['raiz'].lower(); s = 0
    s += 40 if o['em'] else 0; s += 30 if o['pack'] else 0;
    s += 5 if 'merc' in t else 0; s -= 3 if o['sd'] else 0; s -= 6 if 'hd project' in t or 'hdproject' in t else 0; return s

def aplicar(d, i):
    p = carpeta(d); m = meta(p); mo = m.get('modelo') or {}; ops = mo.get('opciones') or []
    if not 0 <= i < len(ops): raise Aviso('Esa versión ya no está. Vuelve a elegir el archivo.')
    o = ops[i]; src = os.path.join(MODELOS, d)
    for x in ('em', 'pack'):
        if o[x] and not os.path.isfile(os.path.join(src, *o[x].split('/'))): raise Aviso('Los archivos de ese modelo ya no están. Vuelve a elegir el archivo.')
    sacar_modelo(p)
    def cp(rel, sub, nombre=None):
        os.makedirs(os.path.join(p, sub), exist_ok=True); shutil.copyfile(os.path.join(src, *rel.split('/')), os.path.join(p, sub, nombre or rel.split('/')[-1]))
    if o['em']: cp(o['em'], 'Em')
    if o['pack']: cp(o['pack'], 'ImagePackHD')
    for x in o.get('extra', []):
        if os.path.isfile(os.path.join(src, *x.split('/'))): cp(x, 'cmn' if 'ss_wep' in x.lower() else 'Em' if 'wep' in x.lower().split('/')[-1] else 'ImagePackHD')
    if o['voz']: cp(o['voz'], 'snd', {'leon': 'pl00', 'ada': 'pl0b', 'hunk': 'pl06', 'krauser': 'pl0a', 'wesker': 'pl0d'}[o['base']] + '.xwb')
    r = leer_ini(p); r['base'], r['traje'] = o['base'], o['traje']; escribir_ini(p, r); mo['elegida'] = i
    meta(p, {'modelo': mo}); return ficha(d)

def avisos(mo):
    ops = (mo or {}).get('opciones') or []; i = (mo or {}).get('elegida', 0)
    if not 0 <= i < len(ops): return []
    o = ops[i]; av = []
    if not o['em']: av.append('Solo trae texturas: usa el cuerpo de %s con otra ropa.' % o['reemplaza'])
    elif not o['pack']: av.append('No trae las texturas. En el juego se puede ver con los colores cambiados; comprueba si en la página hay otra descarga.')
    return av

def sacar_modelo(p):
    for s in ('Em', 'ImagePackHD', 'snd', 'ImagePack', 'cmn'): shutil.rmtree(os.path.join(p, s), ignore_errors=True)

def modelo_nuevo(d, titulo, raiz):
    """raiz: carpeta temporal con lo extraido. Se queda solo con lo que sirve."""
    p = carpeta(d); ops = analizar(raiz); orden = sorted(ops, key=lambda o: -puntaje(o)); dst = os.path.join(MODELOS, d)
    shutil.rmtree(dst, ignore_errors=True)
    for o in orden:
        for x in [o['em'], o['pack'], o['voz']] + o['extra']:
            if x:
                a = os.path.join(dst, *x.split('/'))
                if not os.path.exists(a): os.makedirs(os.path.dirname(a), exist_ok=True); shutil.move(os.path.join(raiz, *x.split('/')), a)
    meta(p, {'modelo': {'titulo': titulo, 'opciones': orden, 'elegida': 0, 'avisos': []}}); return aplicar(d, 0)

def tres_d(d, raiz):
    """Un modelo 3D suelto (FBX o GLB con sus texturas) adentro de un comprimido: la pagina lo convierte"""
    l = [os.path.relpath(os.path.join(b, f), raiz).replace('\\', '/') for b, _, fs in os.walk(raiz) for f in fs]
    if any(PATRON.search(x) for x in l) or not any(x.lower().endswith(('.fbx', '.glb')) for x in l): return None
    dst = os.path.join(MODELOS, '_3d ' + d); shutil.rmtree(dst, ignore_errors=True); r = []
    for x in l:
        if re.search(r'\.(glb|fbx|tga|png|jpe?g|bmp)$', x, re.I):
            a = os.path.join(dst, *x.split('/')); os.makedirs(os.path.dirname(a), exist_ok=True); shutil.move(os.path.join(raiz, *x.split('/')), a); r.append([x, os.path.getsize(a)])
    return {'tresd': r}

# ---------- compilar ----------
def revisar():
    mal = []; av = []
    for x in lista():
        if not x['activo']: continue
        f = ficha(x['dir']); a = f['archivos']
        if not f['objetos']: mal.append('%s no tiene nada en el maletín.' % f['nombre'])
        falta = [t for k, t in (('retrato.png', 'el retrato'), ('icono.png', 'el icono')) if k not in a]
        if falta: av.append('A %s le falta %s: se ve la foto del personaje original.' % (f['nombre'], ' y '.join(falta)))
    return mal, av

def compilar(abrir):
    mal, av = revisar()
    if mal: raise Aviso(' '.join(mal))
    if not WIN: return {'ok': True, 'texto': 'prueba', 'avisos': av}
    b = os.path.join(juego(), 'Bin32'); me = os.path.join(b, 'mercenario'); dll = os.path.join(b, 'X3DAudio1_7.dll'); mia = os.path.join(RAIZ, 'instalar', 'X3DAudio1_7.dll')
    if not juego() or not os.path.isfile(os.path.join(b, 'bio4.exe')): raise Aviso('Ultimate Mercenaries no encuentra el juego instalado. Revisa la pestaña Juego del launcher.')
    if MAPAS.abierto(): raise Aviso('El juego está abierto. Ciérralo y vuelve a compilar.')
    if not os.path.isfile(mia): raise Aviso('Falta el archivo del mod (X3DAudio1_7.dll). Tiene que estar en la carpeta instalar.')
    try:
        if os.path.isfile(dll):
            with open(dll, 'rb') as f: suyo = f.read()
            if b'mercenario.log' not in suyo: raise Aviso('Ya hay otro mod con el archivo X3DAudio1_7.dll. Se deja como está.')
        MAPAS.igualar(PJ, os.path.join(me, 'personajes'))
        if os.path.isfile(dll): os.chmod(dll, 0o666)
        shutil.copyfile(mia, dll)
    except OSError: raise Aviso('Windows no dejó copiar los archivos al juego. Cierra el launcher y ábrelo como administrador.')
    if abrir: MAPAS.dar_pase(me); os.startfile('steam://rungameid/254700')
    return {'ok': True, 'avisos': av}

# ---------- servidor ----------
TIPOS = {'.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.png': 'image/png', '.wav': 'audio/wav', '.mp3': 'audio/mpeg', '.wma': 'audio/x-ms-wma', '.ttf': 'font/ttf', '.otf': 'font/otf', '.svg': 'image/svg+xml'}

class H(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'
    def log_message(self, *a): pass
    def mandar(self, b, tipo='application/json; charset=utf-8', cod=200):
        if not isinstance(b, bytes): b = json.dumps(ID.respuesta(b), ensure_ascii=False).encode('utf-8')
        self.send_response(cod); self.send_header('Content-Type', tipo); self.send_header('Content-Length', str(len(b))); self.send_header('Cache-Control', 'no-store'); self.end_headers()
        if self.command != 'HEAD': self.wfile.write(b)
    def permitido(self):                                     # que ninguna otra pagina del navegador pueda tocar tus archivos
        h = self.headers.get('Host', ''); o = self.headers.get('Origin'); ok = ('localhost:%d' % PUERTO, '127.0.0.1:%d' % PUERTO)
        if h not in ok: return False
        return self.command == 'GET' or (o in tuple('http://' + x for x in ok) and self.headers.get('X-Creador') == '1')
    def cuerpo_a(self, ruta):
        n = int(self.headers.get('Content-Length') or 0); os.makedirs(os.path.dirname(ruta), exist_ok=True); tmp = ruta + '.tmp'
        with open(tmp, 'wb') as f:
            while n > 0:
                b = self.rfile.read(min(n, 1 << 20))
                if not b: raise Aviso('Se cortó la copia. Prueba de nuevo.')
                f.write(b); n -= len(b)
        os.replace(tmp, ruta)
    def archivo(self, raiz, rel):
        p = os.path.normpath(os.path.join(raiz, rel))
        if not p.startswith(os.path.normpath(raiz) + os.sep) or not os.path.isfile(p): return self.mandar({'error': 'no está'}, cod=404)
        with open(p, 'rb') as f: self.mandar(f.read(), TIPOS.get(os.path.splitext(p)[1].lower(), 'application/octet-stream'))
    def hacer(self):
        ultimo[0] = time.time(); u = urlparse(self.path); r = [unquote(x) for x in u.path.split('/') if x]; q = parse_qs(u.query); m = self.command
        if not self.permitido(): self.close_connection = True; return self.mandar({'error': 'no permitido'}, cod=403)
        try:
            if m == 'GET' and (not r or r[0] != 'api'):
                if r and r[0] == 'pj':
                    n = '/'.join(r[2:]); p = carpeta(r[1])
                    return self.archivo(p, n) if n in PERMITIDOS else self.mandar({'error': 'no está'}, cod=404)
                if r and r[0] == 'voz' and len(r) == 4:       # /voz/personaje/accion/cual
                    p = carpeta(r[1]); base = voz_de(p, leer_ini(p)); l = VOCES.get(base, {}).get(r[2], ()); b = bancos(p, base); i = int(r[3]) if r[3].isdigit() else 99; w = grabacion(b[0] or b[1], l[i]) if i < len(l) else None
                    return self.mandar(w, 'audio/wav') if w else self.mandar({'error': 'no está'}, cod=404)
                if r and r[0] == 'fuente' and len(r) == 3 and r[2] in SONIDOS: carpeta(r[1]); return self.archivo(AUDIOS, r[1] + '/' + r[2] + '.wav')
                if r and r[0] == 'mapa' and len(r) == 3 and r[2] in MAPAS.FOTOS: return self.archivo(MAPAS.carpeta(r[1]), r[2])
                if r and r[0] == 'guias': return self.archivo(GUIAS, '/'.join(r[1:]))
                if len(r) == 2 and r[0] in ('items', 'img') and pieza(r[1]) and os.path.isfile(os.path.join(PIEZAS, r[1])): return self.archivo(PIEZAS, r[1])
                n = '/'.join(r) or 'index.html'; return self.archivo(os.path.join(WEB, 'en') if ID.en() and os.path.isfile(os.path.join(WEB, 'en', os.path.basename(n))) and len(r) < 2 else WEB, n)
            n = int(self.headers.get('Content-Length') or 0); self.pedido = {}
            if m != 'PUT' and n:                               # se lee siempre: si queda algo sin leer, arruina el pedido siguiente
                if n > 1 << 20: raise Aviso('Pedido no válido.')
                self.pedido = json.loads(self.rfile.read(n) or b'{}')
            with candado: return self.mandar(self.api(m, r[1:], q))
        except Aviso as e: self.descartar(); self.mandar({'error': str(e)}, cod=400)
        except (ConnectionError, BrokenPipeError): pass
        except PermissionError: self.descartar(); self.mandar({'error': 'Windows no permitió escribir ese archivo. Comprueba que no esté abierto en otro programa.'}, cod=500)
        except Exception as e:
            import traceback; traceback.print_exc(); self.descartar(); self.mandar({'error': 'Algo falló: %s' % e}, cod=500)
    def descartar(self): self.close_connection = True
    def json(self):
        return self.pedido
    def api(self, m, r, q):
        if r == ['estado']: return {'app': 'creador', 'personajes': lista(), 'guias': os.path.isfile(os.path.join(GUIAS, 'retrato.png'))}
        if r == ['vivo']: return {}
        if m == 'GET' and r == ['piezas']: return {'faltan': faltan_piezas()}
        if m == 'GET' and len(r) in (3, 4) and r[:2] == ['piezas', 'juego']: return de_piezas(*r[2:])
        if m == 'PUT' and len(r) == 2 and r[0] == 'piezas' and pieza(r[1]):
                self.cuerpo_a(os.path.join(PIEZAS, r[1]))
                if r[1] == 'maletin_vacio.png': open(os.path.join(PIEZAS, 'version_%d' % MALETIN_V), 'w').close()      # es la ultima
                return {}
        if len(r) == 2 and r[0] == 'idioma': ID.poner(r[1]); return {}
        if r == ['version']: return {'version': VERSION}
        if r == ['chau']:                                      # se cierra la ventana: si no es que cambio de pagina, vuelve el launcher
            if LANZADOR[0]: threading.Timer(.6, al_frente, (ultimo[0],)).start()
            return {}
        if r and r[0] == 'mapas': return MAPAS.api(self, m, r[1:], q, juego())
        if m == 'GET' and len(r) == 2 and r[0] == 'juego' and r[1] in DEL_JUEGO:   # el cuerpo de Leon del juego instalado, para armar encima
            if not juego(): raise Aviso('Ultimate Mercenaries no encuentra el juego instalado. Es necesario para convertir el modelo.')
            n = r[1].split('.')[0]; c = DEL_JUEGO[r[1]]             # el HD Project guarda el paquete como .pack.lfs y el original como .pack.yz2.lfs
            for x in ([c + '/' + n + '.udas'] if c == 'Em' else [k + '/' + n + z for k in ('ImagePackHD', 'ImagePack') for z in ('.pack', '.pack.yz2')]):
                f = MAPAS.ruta_juego(juego(), x)[0]
                if f:
                    with open(f, 'rb') as h: return h.read()
            raise Aviso('A la carpeta del juego le falta el archivo %s, que es necesario para convertir el modelo. Comprueba que la instalación esté completa.' % r[1])
        if m == 'GET' and r == ['ada']: return {'usa': ['wep30', 'wep34', 'wep38', 'wep39', 'wep40', 'wep48', 'wep49'], 'faltan': [n for n in ARMAS_ADA + ['patada'] if not os.path.isfile(archivo_ada(n))]}
        if m == 'PUT' and len(r) == 2 and r[0] == 'ada' and (r[1] in ARMAS_ADA or r[1] == 'patada'):
            os.makedirs(carpeta_ada(), exist_ok=True); f = archivo_ada(r[1]); self.cuerpo_a(f + '.tmp'); os.replace(f + '.tmp', f); return {}
        if m == 'POST' and r == ['nuevo']: return nuevo(self.json())
        if m == 'GET' and r == ['exportado']:
            if not os.path.isfile(EXP.listo.get('ruta', '')): raise Aviso('Ese archivo ya no está. Vuelve a exportarlo.')
            with open(EXP.listo['ruta'], 'rb') as h: return h.read()
        if m == 'PUT' and len(r) == 2 and r[0] == 'importar' and r[1] in ('personaje', 'mapa'):
            if int(self.headers.get('Content-Length') or 0) > EXP.TOPE: raise Aviso('Ese archivo es demasiado grande.')
            EXP.limpia(); f = os.path.join(EXP.TMP, 'entra.zip'); self.cuerpo_a(f)
            try: return EXP.trae_mapa(f) if r[1] == 'mapa' else importar(f)
            finally: os.remove(f)
        if m == 'GET' and r == ['importado']:
            with open(os.path.join(EXP.TMP, 'foto.png'), 'rb') as h: return h.read()
        if m == 'POST' and r == ['compilar']: return compilar(self.json().get('abrir'))
        if m == 'GET' and r == ['revisar']: a, b = revisar(); return {'mal': a, 'avisos': b}
        if len(r) >= 2 and r[0] == 'pj':
            d = r[1]; p = carpeta(d); a = r[2:]
            if m == 'GET' and not a: return ficha(d)
            if m == 'POST' and a == ['guardar']: return guardar(d, self.json())
            if m == 'DELETE' and not a: eliminar(d, p); return {}
            if m == 'POST' and a == ['poner']: mover(p, os.path.join(PJ, d)); return {}
            if m == 'POST' and a == ['exportar']: x = leer_ini(p); return EXP.personaje(p, x['nombre'], PERMITIDOS, meta(p), 'character' if ID.en() else 'personaje')
            if m == 'POST' and a == ['duplicar']:
                n = nombre_ok(leer_ini(p)['nombre'][:17] + ID.T(' copia')); dd = '%02d %s' % (numero(), simple(n)); dst = os.path.join(PJ, dd); shutil.copytree(p, dst)
                if os.path.isdir(os.path.join(MODELOS, d)): shutil.copytree(os.path.join(MODELOS, d), os.path.join(MODELOS, dd), dirs_exist_ok=True)
                if os.path.isdir(os.path.join(AUDIOS, d)): shutil.copytree(os.path.join(AUDIOS, d), os.path.join(AUDIOS, dd), dirs_exist_ok=True)
                if os.path.isdir(os.path.join(ORIGINALES, d)): shutil.copytree(os.path.join(ORIGINALES, d), os.path.join(ORIGINALES, dd), dirs_exist_ok=True)
                x = leer_ini(dst); x['nombre'] = n; escribir_ini(dst, x); return ficha(dd)
            if len(a) >= 2 and a[0] == 'archivo':
                n = '/'.join(a[1:])
                if n not in PERMITIDOS: raise Aviso('Archivo no válido.')
                f = os.path.join(p, *n.split('/'))
                if m == 'PUT':
                    self.cuerpo_a(f)
                    if n in MUSICA:
                        for x in MUSICA:
                            if x != n and os.path.isfile(os.path.join(p, x)): os.remove(os.path.join(p, x))
                    return ficha(d)
                if m == 'DELETE':
                    if os.path.isfile(f): os.remove(f)
                    if a[1] == 'sonidos':
                        e = a[2][:-4]; g = os.path.join(AUDIOS, d, e + '.wav'); x = meta(p).get('recortes', {}); x.pop(e, None); meta(p, {'recortes': x})
                        if os.path.isfile(g): os.remove(g)
                    return ficha(d)
            if m == 'PUT' and len(a) == 2 and a[0] == 'fuente' and a[1] in SONIDOS: self.cuerpo_a(os.path.join(AUDIOS, d, a[1] + '.wav')); return {}
            if m == 'PUT' and a == ['modelo']:                 # un comprimido entero
                n = os.path.basename((q.get('nombre') or ['modelo.zip'])[0]); t = tempfile.mkdtemp(prefix='re4_')
                try:
                    z = os.path.join(t, 'a' + os.path.splitext(n)[1].lower()); self.cuerpo_a(z); o = os.path.join(t, 'x'); os.makedirs(o); extraer(z, o); return tres_d(d, o) or modelo_nuevo(d, os.path.splitext(n)[0], o)
                finally: shutil.rmtree(t, ignore_errors=True)
            if a == ['cuerpo'] and m in ('GET', 'PUT'):           # el cuerpo convertido, para cambiarle los movimientos
                mo = meta(p).get('modelo') or {}; f = os.path.join(p, 'Em', 'pl08.udas'); mov = (q.get('mov') or [''])[0]
                if not convertido(d, mo) or not os.path.isfile(f): raise Aviso('Solo se puede con los modelos convertidos aquí.')
                if m == 'GET':
                    with open(f, 'rb') as h: return h.read()
                if mov not in ('leon', 'ada'): raise Aviso('Pedido no válido.')
                t = os.path.join(p, 'cuerpo.tmp'); self.cuerpo_a(t)
                if os.path.getsize(t) < 500000: os.remove(t); raise Aviso('No se pudo guardar. Prueba de nuevo.')
                o = os.path.join(MODELOS, d, *mo['opciones'][0]['em'].split('/'))
                if os.path.isfile(o): shutil.copyfile(t, o)
                os.replace(t, f); mo['mov'] = mov; meta(p, {'modelo': mo}); return ficha(d)
            if m == 'POST' and a == ['movimientos']:
                mov = self.json().get('mov'); x = leer_ini(p)
                if mov not in VOCES: raise Aviso('Pedido no válido.')
                x['movimientos'] = mov; escribir_ini(p, x); return ficha(d)
            if a == ['original']:
                f = os.path.join(ORIGINALES, d, 'modelo.glb')
                if m == 'PUT': self.cuerpo_a(f); return {}
                if m == 'GET':
                    if not os.path.isfile(f): raise Aviso('No se encuentra el archivo original de este modelo.')
                    with open(f, 'rb') as h: return h.read()
                if m == 'POST':
                    x = self.json(); t = os.path.join(ORIGINALES, d, 'ajustes.json')
                    if not os.path.isfile(f): raise Aviso('No se encuentra el archivo original de este modelo.')
                    with open(t + '.tmp', 'w', encoding='utf-8') as h: json.dump({k: x.get(k) for k in ('nombre', 'titulo', 'est', 'pts', 'op')}, h, ensure_ascii=False)
                    os.replace(t + '.tmp', t); return ficha(d)
            if m == 'GET' and a == ['tresd']:
                b = os.path.normpath(os.path.join(MODELOS, '_3d ' + d)); f = os.path.normpath(os.path.join(b, (q.get('ruta') or [''])[0]))
                if not f.startswith(b + os.sep) or not os.path.isfile(f): raise Aviso('Ese archivo ya no está. Vuelve a soltar el modelo.')
                with open(f, 'rb') as h: return h.read()
            if m == 'PUT' and a == ['suelto']:                 # archivo de una carpeta arrastrada
                rel = (q.get('ruta') or [''])[0].replace('\\', '/'); x = [re.sub(r'[:*?"<>|]', '_', y) for y in rel.split('/') if y not in ('', '.', '..')]
                if not x: raise Aviso('Archivo no válido.')
                t = os.path.join(MODELOS, '_' + d)
                if q.get('primero'): shutil.rmtree(t, ignore_errors=True)
                self.cuerpo_a(os.path.join(t, *x)); return {}
            if m == 'POST' and a == ['carpeta']:
                t = os.path.join(MODELOS, '_' + d)
                try: return modelo_nuevo(d, self.json().get('titulo') or 'Carpeta', t)
                finally: shutil.rmtree(t, ignore_errors=True)
            if m == 'POST' and a == ['version']: return aplicar(d, int(self.json().get('i', 0)))
            if m == 'DELETE' and a == ['modelo']:
                sacar_modelo(p); shutil.rmtree(os.path.join(MODELOS, d), ignore_errors=True); shutil.rmtree(os.path.join(ORIGINALES, d), ignore_errors=True); meta(p, {'modelo': None}); x = leer_ini(p); x['base'] = 'leon'; x['traje'] = DEFECTO[x['base']]; escribir_ini(p, x); return ficha(d)
        raise Aviso('Pedido no válido.')
    do_GET = do_POST = do_PUT = do_DELETE = hacer

def guias():                                                 # las fotos de Jill como ejemplo de tamaño para Photopea
    if os.path.isfile(os.path.join(GUIAS, 'retrato.png')): return
    os.makedirs(GUIAS, exist_ok=True); ds = sorted([d for d in os.listdir(PJ)], key=lambda d: 'jill' not in d.lower()) if os.path.isdir(PJ) else []
    for d in ds:
        a = [os.path.join(PJ, d, x) for x in ('retrato.png', 'icono.png')]
        if all(os.path.isfile(x) for x in a):
            for x in a: shutil.copyfile(x, os.path.join(GUIAS, os.path.basename(x)))
            return

class Servidor(ThreadingHTTPServer):
    daemon_threads = True; allow_reuse_address = not WIN

def ventana(url):                                            # una ventana sola, sin pestañas ni barra de direcciones
    for v, r in (('ProgramFiles(x86)', r'Microsoft\Edge\Application\msedge.exe'), ('ProgramFiles', r'Microsoft\Edge\Application\msedge.exe'), ('ProgramFiles', r'Google\Chrome\Application\chrome.exe'), ('ProgramFiles(x86)', r'Google\Chrome\Application\chrome.exe'), ('LOCALAPPDATA', r'Google\Chrome\Application\chrome.exe')):
        e = os.path.join(os.environ.get(v) or '?', r)
        if os.path.isfile(e):
            try: subprocess.Popen([e, '--app=' + url, '--window-size=1320,940'], close_fds=True); return
            except OSError: pass
    webbrowser.open(url)

LANZADOR = [0]
def version():                                               # cambia cuando cambia algun archivo del creador
    r = []
    for b in (AQUI, os.path.join(AQUI, 'zonas'), os.path.join(AQUI, 'idioma')): r += ['%s:%d:%d' % (n, os.path.getsize(os.path.join(b, n)), os.path.getmtime(os.path.join(b, n))) for n in sorted(os.listdir(b)) if n.endswith(('.py', '.json', '.txt')) and n != 'registro.txt']
    return '|'.join(r)
VERSION = version()
def jubilar(url):                                            # si quedo abierto un creador de antes de una actualizacion, lo cierra. True si hay que probar de nuevo
    from urllib.request import urlopen
    try:
        with urlopen(url, timeout=3) as h:
            if b'Creador' not in h.read(4000): return False
    except (OSError, ValueError): return False
    try:
        with urlopen(url + 'api/version', timeout=3) as h: v = json.loads(h.read().decode('utf-8')).get('version')
    except (OSError, ValueError, AttributeError): v = None
    if v == VERSION or not WIN: return False
    try: q = subprocess.run(['netstat', '-ano', '-p', 'TCP'], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, creationflags=0x08000000, timeout=20).stdout.decode('ascii', 'ignore')
    except (OSError, subprocess.SubprocessError): return False
    ids = {x[4] for x in (l.split() for l in q.splitlines()) if len(x) >= 5 and x[1] == '127.0.0.1:%d' % PUERTO and x[2].endswith(':0') and x[4].isdigit()} - {'0', str(os.getpid())}
    for i in ids: subprocess.run(['taskkill', '/F', '/PID', i], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=0x08000000)
    time.sleep(1); return bool(ids)
def al_frente(t):                                            # le avisa al launcher que se ponga adelante
    if not WIN or ultimo[0] != t: return                     # hubo otro pedido: el creador sigue abierto
    import ctypes
    from ctypes import wintypes as T
    u = ctypes.WinDLL('user32'); u.FindWindowW.restype = T.HWND; u.FindWindowW.argtypes = [T.LPCWSTR, T.LPCWSTR]; u.PostMessageW.argtypes = [T.HWND, T.UINT, T.WPARAM, T.LPARAM]
    h = u.FindWindowW('RE4UltimateMercenaries', None)
    if h: u.PostMessageW(h, 0x8001, 0, 0)                    # se pone adelante el solo

def vivo(pid):                                               # sigue abierto el launcher?
    if not WIN or not pid: return False
    import ctypes
    k = ctypes.windll.kernel32; k.OpenProcess.restype = ctypes.c_void_p; k.WaitForSingleObject.argtypes = [ctypes.c_void_p, ctypes.c_uint32]; k.CloseHandle.argtypes = [ctypes.c_void_p]
    h = k.OpenProcess(0x100000, False, pid)
    if not h: return False
    r = k.WaitForSingleObject(h, 0); k.CloseHandle(h); return r == 0x102

MARGEN = 5                                              # segundos que se guardan a cada lado de lo elegido
def adelgazar(dirs=None):
    """Del audio completo de cada sonido queda lo elegido y unos segundos a cada lado, para poder correr el recorte. Al abrir el creador y no al elegir:
    mientras se trabaja en la pagina hace falta entero. Devuelve los bytes que sobraban"""
    libres = 0
    for d in dirs or (sorted(os.listdir(AUDIOS)) if os.path.isdir(AUDIOS) else []):
        p = os.path.join(PJ, d); rec = meta(p).get('recortes', {}) if os.path.isfile(os.path.join(p, 'creador.json')) else {}
        for k, ab in list(rec.items()):
            a = os.path.join(AUDIOS, d, k + '.wav')
            try:
                if k not in SONIDOS or len(ab) != 2 or not 0 <= ab[0] < ab[1]: continue
                with open(a, 'rb') as f:
                    c = f.read(44); n = os.path.getsize(a) - 44
                    if c[:4] != b'RIFF' or c[8:16] != b'WAVEfmt ' or c[36:40] != b'data': continue          # solo los que escribio la pagina
                    ca, hz = struct.unpack_from('<HI', c, 22); bl = struct.unpack_from('<H', c, 32)[0]
                    if ca != 1 or bl != 2 or not hz: continue
                    i = max(0, int((ab[0] - MARGEN) * hz)); j = min(n // 2, int((ab[1] + MARGEN) * hz) + 1)
                    if j <= i or n // 2 - (j - i) < hz * 2: continue          # sobran menos de dos segundos
                    f.seek(44 + 2 * i); x = f.read(2 * (j - i))
                if len(x) != 2 * (j - i): continue
                with open(a + '.tmp', 'wb') as f: f.write(c[:4] + struct.pack('<I', 36 + len(x)) + c[8:40] + struct.pack('<I', len(x)) + x)
                os.replace(a + '.tmp', a); rec[k] = [ab[0] - i / hz, ab[1] - i / hz]; meta(p, {'recortes': rec}); libres += n - len(x)
            except (OSError, struct.error, TypeError): continue
    return libres

def main():
    lan = '--ventana' in sys.argv; url = 'http://localhost:%d/' % PUERTO; os.makedirs(PJ, exist_ok=True); guias(); abre = webbrowser.open; espera = 600
    if lan:                                                  # lo abre el launcher, escondido
        q = os.environ.get('RE4_ABRIR', ''); abre = ventana; espera = 150; mp = q.startswith('mapa:'); q = q[5:] if mp else q; url += ('mapas.html' if mp else '') + '#lanzador' + ('/' + ('nuevo' if q == '*' else 'editar/' + quote(q)) if q else '')
        pid = os.environ.get('RE4_LAUNCHER', ''); pid = int(pid) if pid.isdigit() else 0; LANZADOR[0] = pid
        try: sys.stdout = sys.stderr = open(os.path.join(AQUI, 'registro.txt'), 'w', encoding='utf-8', buffering=1)
        except OSError: sys.stdout = sys.stderr = open(os.devnull, 'w')
    try: s = Servidor(('127.0.0.1', PUERTO), H)
    except OSError:                                          # ya estaba abierto
        if not jubilar('http://127.0.0.1:%d/' % PUERTO):
            from urllib.request import urlopen
            try: urlopen('http://127.0.0.1:%d/api/idioma/%s' % (PUERTO, ID.cual()), timeout=3).close()   # que la pagina salga en el idioma de ahora
            except (OSError, ValueError): pass
            abre(url); return
        try: s = Servidor(('127.0.0.1', PUERTO), H)
        except OSError: abre(url); return
    print(('\n  RE4 character creator\n\n  It opens by itself in your browser: %s\n  Keep this window open while you use it. It closes by itself when you close the page.\n' if ID.en() else '\n  Creador de personajes de RE4\n\n  Se abre automáticamente en tu navegador: %s\n  Deja esta ventana abierta mientras lo usas. Se cierra sola cuando cierras la página.\n') % url)
    try: adelgazar()
    except Exception as e: print(e)          # si no se puede, los audios quedan enteros
    def vigilar():
        while time.time() - ultimo[0] < espera or (lan and time.time() - ultimo[0] < 14400 and vivo(pid)): time.sleep(5)
        s.shutdown()
    threading.Thread(target=vigilar, daemon=True).start()
    if '--sin-navegador' not in sys.argv: threading.Timer(.4, abre, (url,)).start()
    s.serve_forever()
if __name__ == '__main__': main()
