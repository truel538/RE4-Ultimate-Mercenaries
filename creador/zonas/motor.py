# -*- coding: utf-8 -*-
"""Arma mapas de Mercenarios a partir de una zona de la historia y de un plan (lo que se puso en la pagina de mapas).
Solo usa lo que trae Python. Los archivos del juego llegan ya descomprimidos (los descomprime la pagina)."""
import os, json, math, shutil, struct, collections
from armador import Zona, Suelo, Piso, repartir, sin_saltos, PASO
import voces

AQUI = os.path.dirname(os.path.abspath(__file__))
def _json(n):
    with open(os.path.join(AQUI, n), encoding='utf-8') as f: return json.load(f)
ZONAS = {z['sala']: z for z in _json('zonas.json')}; ARRANQUES = _json('arranques.json'); AJUSTES = _json('ajustes.json'); ABREN = _json('abren.json')
class Falla(Exception): pass

# puertas, segun la lista del propio juego; cajas y barriles, segun la suya
PUERTAS = {0x3, 0x13, 0x18, 0x20, 0x22, 0x3d, 0x40, 0xd, 0x16, 0x17, 0x21, 0x24, 0x27, 0x2a, 0x2b, 0x39, 0x3b, 0x32, 0x33, 0x34, 0x3e, 0x3f, 0x41, 0x45, 0x46, 0x47, 0x49, 0x4d, 0x59, 0x63, 0x62, 0x23, 0x37, 0x31, 0x4e, 0x9, 0x68, 0x69}
REJAS = {0xf, 0x1b, 0x26, 0x28, 0x3a, 0x4c, 0x43, 0x4b, 0x4f, 0x61, 0x67}; PUERTAS |= REJAS      # rejas y compuertas: en la historia las abre un guion, aca no se abren nunca
CAJAS = {0x1, 0x2, 0x11, 0x1e, 0x1f, 0x2e, 0x2f}; MEDALLON = 0x1a; VIDRIO = {0x52: -317, 0x53: -276}; ROMPEN = CAJAS | set(VIDRIO); NIDO = 0x1f; MAX_ADENTRO = 24      # los tanques de vidrio del laboratorio, y a que altura tienen el estante
COSAS = {0, 4, 6, 7, 0x18, 0x20, 1, 2, 0xe, 5, 0x19}      # los objetos de los que Mercenarios trae modelo
# cada arma y lo que mide su modelo: a lo largo, alto y grueso
ARMAS = {16: ((-353, 255), (-138, 52), (-465, 465)), 62: ((-266, 266), (-130, 130), (-49, 49)), 71: ((-288, 237), (-107, 66), (-20, 20)), 82: ((-253, 253), (-528, 816), (-43, 42)), 3: ((-310, 310), (-96, 96), (-27, 24)), 33: ((-116, 116), (-82, 81), (-17, 19)), 35: ((-120, 132), (-88, 91), (-20, 17)), 37: ((-207, 206), (-104, 108), (-23, 26)), 39: ((-125, 124), (-89, 91), (-24, 19)), 41: ((-179, 184), (-23, 23), (-64, 86)), 42: ((-128, 128), (-16, 16), (-100, 100)), 44: ((-568, 487), (-155, 39), (-22, 21)), 45: ((-293, 292), (-87, 141), (-86, 86)), 46: ((-549, 653), (-111, 129), (-27, 49)), 47: ((-511, 492), (-130, 112), (-29, 29)), 48: ((-155, 155), (-130, 130), (-31, 31)), 52: ((-429, 429), (-133, 132), (-20, 30)), 53: ((-604, 605), (-131, 131), (-70, 70)), 54: ((-489, 377), (-164, 114), (-109, 73)), 55: ((-214, 215), (-90, 94), (-28, 28)), 65: ((-613, 312), (-126, 142), (-121, 121)), 148: ((-520, 520), (-114, 114), (-25, 34))}
SUELTOS = {66, 67, 68, 69, 170, 197, 28, 18, 19, 20, 21, 22, 168, 8, 9, 10, 149, 151}      # accesorios, curas, huevos y peces: van sin cantidad
PONIBLES = COSAS | set(ARMAS) | SUELTOS | {26, 106, 70, 114, 17}      # de estos el modelo lo carga el mod
RELOJ, BONUS = 0x73, 0x75; MAX_RELOJES, MAX_BONUS, MAX_COSAS, MAX_PAREDES, MAX_PUNTOS = 15, 8, 48, 24, 40
# clase: archivo de lista, sala de donde se copian, modelo, cuerpos, vida (desde, hasta)
CLASES = {'aldeanos': ('omake01', 0x400, 0x16, {3, 4, 11, 12}, (700, 2500)), 'hermanas': ('omake01', 0x400, 0x16, {11, 12}, (3000, 9000)),
          'monjes': ('omake01', 0x402, 0x1c, {7, 9}, (300, 1500)), 'garrador': ('omake01', 0x402, 0x1c, {10, 13}, (2000, 9000)),
          'soldados': ('omake02', 0x403, 0x1d, set(range(14, 22)), (300, 1500)), 'jj': ('omake02', 0x403, 0x1d, {2}, (1500, 9000)),
          'combatientes': ('omake02', 0x404, 0x20, set(range(14, 22)), (300, 1500)), 'salvador': ('omake02', 0x404, 0x20, {22}, (3000, 9000))}
# los de la historia: modelo, cuerpo, modo (0: anda suelto), vida, y si es jefe. Mercenarios no los trae en sus listas, asi que el renglon se arma aca
HISTORIA = {'doctor': (0x16, (4,), 4500, 1, 0x10000000), 'gigante': (0x2b, (0,), 1000, 1), 'verdugo': (0x2c, (0,), 10000, 1), 'mendez': (0x35, (0,), 1500, 1), 'regenerador': (0x36, (0,), 1000, 1), 'doncella': (0x36, (2,), 1000, 1),
            'krauser': (0x39, (2,), 7000, 1), 'u3': (0x32, (0,), 4500, 1), 'armaduras': (0x3c, (0, 1, 3), 1000, 0), 'colmillos': (0x22, (0,), 1200, 0), 'novistadores': (0x2d, (0,), 1000, 0), 'plagas': (0x25, (0,), 1000, 0)}
CLASES.update({k: ('', 0, v[0], set(v[1]), (2600, 30000) if k == 'doctor' else (0, 65535)) for k, v in HISTORIA.items()})
# cuantos modelos distintos entran juntos: el juego tiene cuatro lugares, y cada uno ocupa memoria (megas ya descomprimido, el mas grande de sus versiones)
MAX_TIPOS, MAX_MEGAS = 4, 18.0; MEGAS = {0x16: 3.8, 0x1c: 4.7, 0x1d: 4.4, 0x20: 4.5, 0x2b: 4.7, 0x2c: 3.3, 0x2d: 3.6, 0x36: 4.0, 0x35: 4.2, 0x39: 4.3, 0x22: 1.0, 0x32: 6.0, 0x3c: 1.6, 0x25: .8}
def tipos(cl): t = {CLASES[k][2] for k, v in cl.items() if v and k in CLASES}; return t, sum(MEGAS[e] for e in t)
JEFES = {'hermanas', 'garrador', 'jj', 'salvador'} | {k for k, v in HISTORIA.items() if v[3]}
CIRCULO = bytes.fromhex('00000000010200008012844000007a440000fa43f50ed847cdd13dc70000000000000000000000000000000000000000000000000303020102010000000000000000000008000000002d000000000000000000000000000000000000290adb4726686244d60141c700000000000000000000000000000000180000000500030000000001000000000000484400000000c7feda3ec1a8943e00000000')

def archivos(sala):
    """Los que hacen falta del juego: nombre en la carpeta de trabajo -> ruta dentro de BIO4"""
    return {'r%s.udas' % sala: 'St%s/r%s.udas' % (sala[0], sala), 'r400.udas': 'St4/r400.udas', 'omake01.esl': 'Etc/omake01.esl', 'omake02.esl': 'Etc/omake02.esl'}

# el jefe para el Desafio y Debes morir en un mapa que no tiene ninguno. Cada familia trae el suyo sin ocupar otro lugar; en los demas se elige. Si los
# cuatro lugares ya estan ocupados, en esos dos modos uno de los comunes le deja el suyo, asi que siempre hay jefe
JEFE_DE = {'aldeanos': 'hermanas', 'monjes': 'garrador', 'soldados': 'jj', 'combatientes': 'salvador'}
def jefe_modos(plan):
    """(jefe, el comun que le deja el lugar o None)"""
    cl = {k: v for k, v in plan['clases'].items() if v and k in CLASES}
    if not cl or any(k in JEFES for k in cl): return None, None
    k = next((JEFE_DE[c] for c in JEFE_DE if c in cl), None) or (plan.get('jefe') if plan.get('jefe') in JEFES else 'garrador')
    def entra(c): t, mb = tipos(dict(c, **{k: 1})); return len(t) <= MAX_TIPOS and mb <= MAX_MEGAS
    if entra(cl): return k, None
    for c in sorted(cl, key=lambda c: (cl[c], ['plagas', 'colmillos', 'armaduras', 'novistadores'].index(c) if c not in JEFE_DE else 9)):
        if entra({x: v for x, v in cl.items() if x != c}): return k, c
    return None, None

def plantillas(lee):
    r = {}; d = {}
    for k, (f, s, em, cu, (a, b)) in CLASES.items():
        if k in HISTORIA: r[k] = [struct.pack('<4BIH22x', 0, em, c, 0, (HISTORIA[k] + (0,))[4], HISTORIA[k][2]) for c in HISTORIA[k][1]]; continue
        o = d.get(f) or d.setdefault(f, lee(f + '.esl')); L = [bytes(o[32 * i:32 * i + 32]) for i in range(len(o) // 32)]
        r[k] = [x for x in L if x[1] == em and x[2] in cu and x[0] == 0 and struct.unpack_from('<H', x, 24)[0] == s and a <= struct.unpack_from('<H', x, 8)[0] <= b]
        if not r[k]: raise Falla('La lista de enemigos del juego no es la esperada.')
    return r

def tabla(b, t): return [bytes(b[16 + 156 * k:172 + 156 * k]) for k in range(struct.unpack_from('<H', b, 6)[0])]
def en(v, a, b): return max(a, min(b, v))
def adornos(z):
    if not any(e[:3] == b'ETS' for e, _ in z.p): return []
    b = z[b'ETS']; return [struct.unpack_from('<2H9f', b, 16 + 40 * i) for i in range(struct.unpack_from('<H', b)[0])]

# lo que agrega el codigo de la zona al entrar (la orden "o"): vehiculos, vagonetas, columnas. Los que van en el mismo lugar son uno solo
LLAMAN = {('100', 25): 'Patrulla con los dos policías', ('100', 27): 'Camión', ('30f', 44): 'Camión'}
def agregados(sala, ar, p):
    r = {}
    for i, x in enumerate(ar):
        if x[0] != 'o': continue
        v = [0.0 if q != q else float(q) for q in x[3:9]]; c = tuple(v) if any(v[:3]) else (x[1], *v)
        u = r.setdefault(c, {'k': 'o%d' % x[1] if ('o%d' % x[1]) not in {q['k'] for q in r.values()} else 'o%d' % (200 + i), 'nom': LLAMAN.get((sala, x[1]), ''), 'x': round(v[0]), 'y': round(v[1]), 'z': round(v[2]), 'g': v[4], 'm': [], 'l': []}); u['l'].append(i)
        if [x[1], x[2], *v] not in u['m']: u['m'].append([x[1], x[2], *v])
    for u in r.values():                                     # cuanto ocupa, medido en su propio modelo
        P = []
        for m in u['m']:
            b = p[m[0]][1]; n = struct.unpack_from('<H', b, 0x38)[0]; o = struct.unpack_from('<I', b, 0x30)[0]; P += [struct.unpack_from('<3f', b, o + 12 * j) for j in range(n) if o + 12 * j + 12 <= len(b)]
        u['caja'] = [f(q[a] for q in P) for f in (min, max) for a in (0, 2)] if P else [0, 0, 0, 0]
    return list(r.values())
def pisa(u, e):                                          # si esa pared invisible es la del objeto: cae en su lugar y mide parecido
    if not (u['x'] or u['z']): return False
    q = [struct.unpack_from('<2f', e, 20 + 8 * k) for k in range(4)]; x, z = sum(a for a, _ in q) / 4 - u['x'], sum(b for _, b in q) / 4 - u['z']; c, n = math.cos(u['g']), math.sin(u['g']); a, b = x * c - z * n, x * n + z * c; x0, z0, x1, z1 = u['caja']
    return x0 - 500 < a < x1 + 500 and z0 - 500 < b < z1 + 500 and max(math.dist(q[0], q[2]), math.dist(q[1], q[3])) < 1.5 * math.hypot(x1 - x0, z1 - z0)
def suelto(d): return d[0] not in PUERTAS and d[0] not in ROMPEN and d[0] != MEDALLON      # un adorno que solo esta ahi

def acostar(e, id, lugar=None):
    """Deja el arma de costado. lugar: (x, piso, z, giro, largo libre, corrimiento del centro) del cofre donde va; devuelve a que tamano entra"""
    rx = 0 if id in (41, 42, 16) else -1.5615; ry = math.radians(lugar[3]) if lugar else 0; b = ARMAS[id]      # las magnum y la ballesta ya vienen acostadas
    cruz = 2 if id == 16 else 1 if id == 82 else 0; cy, sy = math.cos(ry), math.sin(ry); ry += math.pi / 2 if cruz and lugar else 0      # la ballesta y el arco son mas largos de punta a punta: van cruzados
    struct.pack_into('<3f', e, 0x8c, rx, ry, .001)
    if not lugar: return 1
    x, piso, z, _, libre, corr = lugar; largo = b[cruz][1] - b[cruz][0]; k = en((libre - 30) / largo, .4, 1); k = min(k, 340 / (b[0][1] - b[0][0])) if cruz else k; medio = largo * k / 2; A, D, C, E = math.cos(rx), math.sin(rx), math.cos(ry), math.sin(ry)
    m = 0 if abs(corr) + medio <= libre / 2 else corr if medio >= libre / 2 else math.copysign(abs(corr) + medio - libre / 2, corr)      # lo justo para que no toque las paredes
    P = [(C * u + E * (D * v + A * w), A * v - D * w, -E * u + C * (D * v + A * w)) for u in b[0] for v in b[1] for w in b[2]]; lo = [min(p[q] for p in P) * k for q in range(3)]; hi = [max(p[q] for p in P) * k for q in range(3)]
    struct.pack_into('<3f', e, 0x5c, x + cy * m - (lo[0] + hi[0]) / 2, piso + 6 - lo[1], z - sy * m - (lo[2] + hi[2]) / 2); return k
def vale(c): return isinstance(c, dict) and (c.get('t') in ('reloj', 'bonus') or c.get('id') in PONIBLES)      # algo que puede ir adentro
def pared(p):
    """(x1, z1, x2, z2, y) -> esquinas, en el orden que usa el juego"""
    x1, z1, x2, z2 = p[:4]; l = math.hypot(x2 - x1, z2 - z1) or 1; g = 175; ux, uz = (x2 - x1) / l, (z2 - z1) / l; x1 -= ux * g; z1 -= uz * g; x2 += ux * g; z2 += uz * g; nx, nz = -uz * g, ux * g
    q = [(x1 - nx, z1 - nz), (x2 - nx, z2 - nz), (x2 + nx, z2 + nz), (x1 + nx, z1 + nz)]
    a = sum(q[k][0] * q[(k + 1) % 4][1] - q[(k + 1) % 4][0] * q[k][1] for k in range(4)); return q if a > 0 else q[::-1]

class Trabajo:
    """Una zona abierta, con su suelo ya calculado"""
    def __init__(s, sala, lee, op=None):
        if sala not in ZONAS: raise Falla('Esa zona no es conocida.')
        op = op or {}; s.sala = sala; s.op = {k: bool(op.get(k)) for k in ('sin_saltos', 'sin_escaleras')}; s.paredes = [list(p) for p in op.get('paredes', [])][:MAX_PAREDES]; z = s.z = Zona(lee('r%s.udas' % sala)); s.ar = [x for x in ARRANQUES.get(sala, []) if x[0] not in 'ko' or x[0] == 'k' and x[2] < len(z.p) and x[3] < max(1, z.p[x[2]][1][1]) or x[0] == 'o' and max(x[1:3]) < len(z.p) and z.p[x[1]][0][:3] == b'BIN' and z.p[x[2]][0][:3] == b'TPL']   # capas que no existen, afuera
        s.ev = tabla(z[b'AEV'], 0); act = {x[1]: x[2] for x in s.ar if x[0] == 'a'}
        s.agr = agregados(sala, s.ar, z.p); s.quita = {q for q in op.get('quita', []) if q[0] == 'o'}; fuera = [u for u in s.agr if u['k'] in s.quita]
        if fuera:                                            # con el objeto se van sus paredes, la de los enemigos incluida
            l = {i for u in fuera for i in u['l']}; s.ar = [x for i, x in enumerate(s.ar) if i not in l and not (x[0] == 'k' and any((u['x'] or u['z']) and abs(x[4] - u['x']) < 2 and abs(x[6] - u['z']) < 2 for u in fuera))]
            s.ev = [e for e in s.ev if e[0x35] != 0xB or not any(pisa(u, e) for u in fuera)]
        sin, s.saltos = sin_saltos(z[b'SAT'])
        if s.op['sin_saltos']: z[b'SAT'] = sin
        libres = [i for i in range(1, 120) if i not in {e[0x36] for e in tabla(z[b'AEV'], 0)}]
        for k, p in enumerate(s.paredes):
            if k >= len(libres): raise Falla('En esta zona no caben tantas paredes.')
            e = bytearray(156); e[4:8] = b'\1\1\0\0'; struct.pack_into('<3f', e, 8, p[4] - 300, 3800, 750); struct.pack_into('<8f', e, 20, *[v for c in pared(p) for v in c]); e[0x34:0x3c] = bytes([3, 0xB, libres[k], 1, 2, 1, 0, 0]); e[0x44] = 2; e[0x49] = 0x2d; s.ev.append(bytes(e))
        s.muros = [(struct.unpack_from('<f', e, 8)[0], struct.unpack_from('<f', e, 12)[0], [struct.unpack_from('<2f', e, 20 + 8 * k) for k in range(4)]) for e in s.ev if e[0x35] == 0xB and act.get(e[0x36], e[0x34] & 1)]
        extra = []
        for x in s.ar:                                   # rejas y columnas que pone el codigo de la zona
            if x[0] == 'k' and x[1] == 0:
                c, n = math.cos(x[8]), math.sin(x[8]); extra += [tuple((a * c + g * n + x[4], b + x[5], -a * n + g * c + x[6]) for a, b, g in t) for t in Piso(z.p[x[2]][1], x[3]).t]
        s.su = Suelo(z[b'SAT'], s.muros, extra, AJUSTES.get(sala, {}).get('pasos', ()))
    def huecos(s):
        """Lo que puede tener algo adentro: lo que se abre (cofres, armarios, maletines) y lo que se rompe (cajas, barriles, vitrinas)"""
        r = []; it = tabla(s.z[b'ITA'], 0); ev = {e[0x36]: e for e in s.ev if e[0x35] != 0xB}
        for at, k, *med in ABREN.get(s.sala, []):
            e = next((x for x in it if x[0x36] == k), None)
            if at not in ev or e is None: continue
            x, y, w = struct.unpack_from('<3f', e, 0x5c); a = ev[at]; q = [struct.unpack_from('<2f', a, 20 + 8 * i) for i in range(4 if a[5] == 1 else 1)]; cx, cz = sum(p[0] for p in q) / len(q), sum(p[1] for p in q) / len(q)
            if math.hypot(x - cx, w - cz) > 4000: x, y, w = cx, struct.unpack_from('<f', a, 8)[0] + 900, cz
            med = med or [-40, 0, 500, 0]; r.append({'k': 'c%d' % at, 't': 'abre', 'lugar': (x, y + med[0], w, *med[1:]), 'n': at, 'x': round(x), 'y': round(y), 'z': round(w), 'e': e, 'id': struct.unpack_from('<H', e, 0x78)[0], 'c': struct.unpack_from('<H', e, 0x7c)[0]})
        for d in adornos(s.z):
            if d[0] in ROMPEN and d[1] < 64: r.append({'k': 'e%d' % d[1], 't': 'rompe', 'n': d[1], 'm': d[0], 'x': round(d[8]), 'y': round(d[9] + VIDRIO.get(d[0], 0)), 'z': round(d[10])})
        return r
    def nodo(s, x, y, w, dist=2500): return s.su.cerca(x, y, w, dist)
    def salidas(s):
        r = []
        for x, y, w, g in ZONAS[s.sala]['salidas']:
            n = s.nodo(x, y, w)
            if not n: continue
            if not s.su.libre(n[0] * PASO, n[1] * PASO, n[2], 2): n = min([q for q in s.su.llega(n) if s.su.libre(q[0] * PASO, q[1] * PASO, q[2], 2)] or [n], key=lambda q: math.dist((q[0] * PASO, q[1] * PASO), (x, w)))
            r.append((n, g, len(s.su.llega(n))))
        return r
    def objetos(s, D):
        r = []; ya = {h["e"][0x36] for h in s.huecos() if h["t"] == "abre"}      # lo que va adentro de un cofre no queda suelto
        for e in tabla(s.z[b'ITA'], 0):
            if e[0x36] in ya: continue
            i, _, n = struct.unpack_from('<3H', e, 0x78); x, y, w = struct.unpack_from('<3f', e, 0x5c); a, b = round(x / PASO), round(w / PASO)
            if i not in COSAS or e[0x80] in (2, 4, 5): continue
            if any((a + p, b + q, h) in D and -500 < y - h < 2000 for p in range(-3, 4) for q in range(-3, 4) for h in s.su.nodo.get((a + p, b + q), ())): r.append({'t': 'objeto', 'id': i, 'n': n, 'x': round(x), 'y': round(y), 'z': round(w)})
        return r[:24]
    def solo(s, salida=None, clase=None):
        """El reparto automatico, desde una salida dada o desde la mejor"""
        if salida:
            n = s.nodo(*salida[:3], dist=4000)
            if not n: raise Falla('El personaje no tiene piso donde empezar.')
            g = salida[3]
        else:
            mejor = None
            for q in s.salidas():
                if mejor is None or q[2] > 1.3 * mejor[2]: mejor = q
            if not mejor: raise Falla('En esta zona no se encontró dónde empezar.')
            n, g = mejor[0], round(math.degrees(mejor[1]))
        D = s.su.llega(n); lej = max(D.values()); m2 = round(len(D) * PASO * PASO / 1e6); bu = [q for q in D if s.su.libre(q[0] * PASO, q[1] * PASO, q[2], 2)]
        lejos = [q for q in bu if D[q] > 4000]; R = repartir(lejos, max(5, min(12, m2 // 200)), [n]); B = repartir(lejos, 3, [n] + R); P = repartir([q for q in bu if D[q] >= 10000] or [q for q in bu if D[q] >= .5 * lej], 14)
        if len(P) < 4: P = sorted(repartir(sorted(bu, key=lambda q: -D[q]) or list(D), 8, [n] if len(bu) > 12 else []), key=lambda q: -D[q])[:6] or [max(D, key=D.get)]
        pto = lambda q: {'x': q[0] * PASO, 'y': round(q[2]), 'z': q[1] * PASO}
        cosas = [dict(pto(q), t='reloj', n=60 if D[q] > lej * .5 else 30) for q in R] + [dict(pto(q), t='bonus') for q in B] + s.objetos(D)
        c = clase or {'1': 'aldeanos', '2': 'monjes', '3': 'soldados'}[s.sala[0]]
        return {'zona': s.sala, 'salida': [n[0] * PASO, round(n[2]), n[1] * PASO, g], 'cosas': cosas, 'enemigos': [pto(q) for q in P], 'clases': {c: 2}, 'a_la_vez': 10, 'vida': 100, 'medallon': 15, 'rejas': True, 'puertas': [r[1] for r in adornos(s.z) if r[0] == 0x1b], 'quita': sorted(s.quita), 'adentro': {h['k']: {'t': 'objeto', 'id': h['id'], 'n': h['c']} for h in s.huecos() if h['t'] == 'abre' and h['id'] in COSAS}, 'paredes': s.paredes, 'sin_saltos': s.op['sin_saltos'], 'sin_escaleras': s.op['sin_escaleras']}
    def dibujo(s):
        """Lo que necesita la pagina para dibujar el plano"""
        T = s.su.ps.t; ad = adornos(s.z); sat = s.z[b'SAT']; b0 = s.su.ps.f + 16; bor = [[round(sum(p[a] for p in s.su.ps.t[k]) / 3) for a in range(3)] + ['b' if sat[b0 + 20 * k] & 4 else 'v'] for k in range(s.su.ps.nf) if sat[b0 + 20 * k] & 20]; esc = [e for e in s.ev if e[0x35] == 0x10]
        return {'sala': s.sala, 'nombre': ZONAS[s.sala]['nombre'], 'paso': PASO, 'saltos': s.saltos, 'tri': [round(v) for t in T for p in t for v in p], 'nodos': [v for (i, j), ys in s.su.nodo.items() for y in ys for v in (i, j, round(y))],
                'puertas': [{'n': r[1], 'x': round(r[8]), 'y': round(r[9]), 'z': round(r[10]), 'g': round(r[6], 3), 'r': (2 if r[0] == 0x1b else 1) if r[0] in REJAS else 0} for r in ad if r[0] in PUERTAS], 'agregados': [{k: u[k] for k in ('k', 'nom', 'x', 'y', 'z', 'm')} for u in s.agr], 'sueltos': [{'k': 'e%d' % r[1], 'x': round(r[8]), 'y': round(r[9]), 'z': round(r[10])} for r in ad if suelto(r)], 'cajas': [[round(v) for v in r[8:11]] + [r[1]] for r in ad if r[0] in CAJAS], 'medallones': [[round(v) for v in r[8:11]] + [r[1]] for r in ad if r[0] == MEDALLON],
                'bordes': bor, 'huecos': [{k: h[k] for k in ('k', 't', 'x', 'y', 'z')} for h in s.huecos()], 'escaleras': [[round(sum(struct.unpack_from('<f', e, 20 + 8 * k + q)[0] for k in range(4)) / 4) if e[5] == 1 else round(struct.unpack_from('<f', e, 20 + q)[0]) for q in (0, 4)] + [round(struct.unpack_from('<f', e, 8)[0])] for e in esc],
                'muros': [[round(y), round(h), [[round(a), round(b)] for a, b in q]] for y, h, q in s.muros[:len(s.muros) - len(s.paredes)]], 'maximos': {'adentro': MAX_ADENTRO, 'reloj': MAX_RELOJES, 'bonus': MAX_BONUS, 'total': MAX_COSAS, 'pared': MAX_PAREDES, 'enemigo': MAX_PUNTOS}}

def orden(clases):
    """La lista de enemigos: los comunes mezclados parejo y un jefe cada tantos. clases: comunes 1, 2 o 4; jefes, cada cuantos"""
    com = {k: v for k, v in clases.items() if k in CLASES and k not in JEFES and v}; jef = {k: max(5, int(v)) for k, v in clases.items() if k in JEFES and v}
    if not com: com = {k: 1 for k in jef}; jef = {}
    if not com: raise Falla('Elige al menos un tipo de enemigo.')
    mx = max(jef.values(), default=0); LARGO = 240 // mx * mx if mx > 30 or mx and 120 % mx else 120      # que de una cantidad justa de vueltas
    r = [None] * LARGO
    for q, (k, cada) in enumerate(jef.items()):
        for i in range(cada - 1 - 3 * q % cada, LARGO, cada):
            while i < LARGO and r[i]: i += 1
            if i < LARGO: r[i] = k
    tot = sum(com.values()); deuda = {k: 0.0 for k in com}
    for i in range(LARGO):
        if r[i]: continue
        for k in com: deuda[k] += com[k] / tot
        m = max(deuda, key=deuda.get); deuda[m] -= 1; r[i] = m
    return r

def revisar(tr, plan):
    """Lo que no deja armar el mapa (mal) y lo que conviene saber (avisos)"""
    mal = []; av = []; n = tr.nodo(*plan['salida'][:3], dist=2500)
    if not n: return ['El personaje empieza donde no hay piso.'], av, {}
    D = tr.su.llega(n)      # a que cosas se llega lo revisa la pagina, que mide las puertas angostas y conoce las escaleras (plano.js). Esta cuenta es mas gruesa
    if not plan['enemigos']: mal.append('Pon al menos un lugar de donde salgan enemigos.')
    t, mb = tipos(plan['clases'])
    if len(t) > MAX_TIPOS or mb > MAX_MEGAS: mal.append('Son demasiados tipos de enemigos juntos: no caben en la memoria del juego. Quita alguno.')
    if not any(c.get('t') == 'reloj' for c in plan['cosas'] + list((plan.get('adentro') or {}).values())): av.append('No hay ningún reloj: la partida dura los 2 minutos del comienzo.')
    return mal, av, D

def armar(tr, lee, plan, sal, sonidos):
    """Escribe la carpeta del mapa. tr: Trabajo abierto con las mismas opciones del plan"""
    mal, av, D = revisar(tr, plan)
    if mal: raise Falla(mal[0])
    z = Zona(tr.z.d); z.p = [list(p) for p in tr.z.p]; m = Zona(lee('r400.udas')); PL = plantillas(lee); a = z[b'AEV']
    # puertas a otras zonas, escenas y mensajes afuera; quedan las paredes invisibles, las escaleras de mano y los saltos de lugar
    q = [e for e in tr.ev if e[0x35] in ((0x0B, 0x13) if plan.get('sin_escaleras') else (0x0B, 0x10, 0x13)) or e[0x35] != 0xB and e[0x36] in {h['n'] for h in tr.huecos() if h['t'] == 'abre'}]; z[b'AEV'] = a[:6] + struct.pack('<H', len(q)) + a[8:16] + b''.join(q) + b'\0' * 16
    z[b'MDT'] = m[b'MDT']; z[b'ITM'] = m[b'ITM']; sac = set(plan.get('puertas', [])); fue = {q for q in plan.get('quita', []) if q[0] == 'e'}
    if (sac or fue) and any(e[:3] == b'ETS' for e, _ in z.p):
        b = z[b'ETS']; L = [b[16 + 40 * i:56 + 40 * i] for i in range(struct.unpack_from('<H', b)[0])]; L = [r for r in L if not (struct.unpack_from('<H', r)[0] in PUERTAS and struct.unpack_from('<H', r, 2)[0] in sac or suelto(struct.unpack_from('<H', r)) and 'e%d' % struct.unpack_from('<H', r, 2)[0] in fue)]; c = struct.pack('<H', len(L)) + b[2:16] + b''.join(L); z[b'ETS'] = c + b'\0' * (-len(c) % 32)
    ita = z[b'ITA']; src = m[b'ITA']; L = []; rel = bon = 0
    def poner(k, c, arriba, cam):
        e = bytearray(CIRCULO); e[0x5c:156] = src[16 + 156 * k + 0x5c:172 + 156 * k]; n = tr.nodo(c['x'], c['y'], c['z'], 2500); piso = n[2] if n and abs(n[2] - c['y']) < 2500 else c['y']; i0, j0 = round(c['x'] / PASO), round(c['z'] / PASO)
        # arriba de una mesa: se agarra parado en el piso de al lado, asi que cuenta desde ahi
        K = [(math.hypot(i * PASO - c['x'], j * PASO - c['z']), -h) for i in range(i0 - 2, i0 + 3) for j in range(j0 - 2, j0 + 3) for h in tr.su.nodo.get((i, j), ()) if (i, j, h) in D and c['y'] - 1800 < h < c['y'] + 300]
        rad = 600
        if K and -min(K)[1] < c['y'] - 400: piso = min(piso, -min(K)[1]); rad = max(600, min(1000, min(K)[0]))
        struct.pack_into('<3f', e, 8, min(piso, c['y']), max(1000, c['y'] - piso + 1000), rad); struct.pack_into('<2f', e, 20, c['x'], c['z']); struct.pack_into('<3f', e, 0x5c, c['x'], c['y'] + arriba, c['z'])
        for o, v in cam.items(): struct.pack_into('<H', e, o, v)
        L.append(e)
    cuantas = lambda c: 0 if c['id'] in ARMAS or c['id'] in SUELTOS else en(int(c.get('n', 0)), 0, 200)      # las armas vienen cargadas
    chicas = []
    def en_hueco(e, c, lugar=None):
        nonlocal rel, bon; t = c.get('t') or 'objeto'
        if t == 'reloj':
            if rel >= MAX_RELOJES: return False
            e[0x78:0x83] = src[16 + 156 * 6 + 0x78:16 + 156 * 6 + 0x83]; struct.pack_into('<3H', e, 0x7a, 0x3c + rel, en(int(c.get('n', 30)), 10, 300), 0); rel += 1
        elif t == 'bonus':
            if bon >= MAX_BONUS: return False
            e[0x78:0x83] = src[16 + 156 * 26 + 0x78:16 + 156 * 26 + 0x83]; struct.pack_into('<H', e, 0x7e, 100 + bon); bon += 1
        else:
            struct.pack_into('<4H', e, 0x78, c['id'], 0, cuantas(c), 40 + len(L))
            if c['id'] in ARMAS:
                k = acostar(e, c['id'], lugar)
                if k < .995: chicas.append(('s', len(L), round(k * 100)))
        L.append(e); return True
    # cada cosa lleva un numero propio para recordar que ya se agarro
    for c in plan['cosas'][:MAX_COSAS]:
        if c['t'] == 'reloj' and rel < MAX_RELOJES: poner(6, c, 110, {0x7a: 0x3c + rel, 0x7c: en(int(c.get('n', 30)), 10, 300), 0x7e: 0}); rel += 1
        elif c['t'] == 'bonus' and bon < MAX_BONUS: poner(26, c, 60, {0x7e: 100 + bon}); bon += 1
        elif c['t'] == 'objeto' and c['id'] in PONIBLES:
            poner(18, c, 0, {0x78: c['id'], 0x7a: 0, 0x7c: cuantas(c), 0x7e: 40 + len(L)})
            if c['id'] in ARMAS: acostar(L[-1], c['id'])
    # adentro de lo que se rompe: el juego lo suelta cuando se rompe. Adentro de lo que se abre: va donde la historia tenia lo suyo
    ade = plan.get('adentro') or {}; H = tr.huecos(); van_ = [h for h in H if vale(ade.get(h['k']))][:MAX_ADENTRO]; molde = next(e for e in tabla(src, 0) if e[0x46] == 2); abre = []
    if len(L) + len(van_) > 59: raise Falla('Hay demasiados objetos en el mapa. Quita alguno.')
    for h in van_:
        if h['t'] == 'rompe' and h['m'] in VIDRIO:         # queda en el estante, y se agarra desde el piso de al lado
            poner(18, h, 0, {}); e = L.pop(); e[0x46:0x48] = bytes([2, h['n']]); e[0x84] = 1; en_hueco(e, ade[h['k']], (h['x'], h['y'] - 43, h['z'], 90, 900 if h['m'] == 0x52 else 430, 0))
        elif h['t'] == 'rompe':
            e = bytearray(molde); e[0x47] = h['n']
            if h['m'] == NIDO: e[0x80] = 1; e[0x84] = 0x40; struct.pack_into('<f', e, 0x88, 1000)      # cae al piso, como en la historia
            en_hueco(e, ade[h['k']])
        elif en_hueco(bytearray(h['e']), ade[h['k']], h['lugar']): h['ita'] = len(L) - 1
    for h in H:
        if h['t'] == 'abre': abre.append(('c', int(tr.sala, 16), h['n'], h.get('ita', -1)))
    for k, e in enumerate(L): e[0x36] = k
    z[b'ITA'] = ita[:6] + struct.pack('<H', len(L)) + ita[8:16] + b''.join(bytes(e) for e in L) + b'\0' * 16
    cn = z[b'CNS']; k = struct.unpack_from('<I', cn)[0]; ma = struct.unpack_from('<I', cn, 4)[0]; v = struct.unpack_from('<%di' % k, cn, 8); cup = {0: 150, 1: 200, 2: 1300, 5: 100, 6: 2200, 7: 500, 8: 524288, 10: 20}
    for i in range(min(k, 12)):
        if ma >> i & 1: cup[i] = max(cup.get(i, 0), v[i])
    N = max(cup) + 1; c = struct.pack('<2I%di' % N, N, sum(1 << i for i in cup), *[cup.get(i, 0) for i in range(N)]); z[b'CNS'] = c + b'\0' * (-len(c) % 32)
    z.p.append(list(m.p[45])); final = len(z.p) - 1
    # enemigos
    P = plan['enemigos'][:MAX_PUNTOS]; van = collections.Counter(); usa = collections.Counter(); q = b''; NE = 0; vida = en(int(plan.get('vida', 100)), 25, 400)
    for p in P:
        if max(abs(p['x']), abs(p['z'])) > 326000: raise Falla('Hay enemigos demasiado lejos del centro de la zona.')
    for c in orden(plan['clases']):
        R = [p for p in P if p.get('c') == c] or [p for p in P if not p.get('c')]
        if not R: continue
        k = van[c]; van[c] += 1; r = bytearray(PL[c][k % len(PL[c])]); u = usa['libre'] if not R[0].get('c') else usa[c]; usa['libre' if not R[0].get('c') else c] += 1
        p = R[u * 5 % len(R)] if len(R) % 5 else R[u % len(R)]; r[0] = 0; j = (u // len(R)) % 9; x, w = p['x'], p['z']; n = tr.nodo(x, p['y'], w, 1500); lib = n and tr.su.libre(n[0] * PASO, n[1] * PASO, n[2], 2)
        if lib: x += (j % 3 - 1) * 150; w += (j // 3 - 1) * 150
        struct.pack_into('<3h', r, 12, *[max(-32768, min(32767, round(t / 10))) for t in (x, p['y'] + 50, w)]); struct.pack_into('<H', r, 8, en(struct.unpack_from('<H', r, 8)[0] * vida // 100, 50, 30000)); struct.pack_into('<2H', r, 24, 0x400, 60); q += bytes(r); NE += 1
    if not NE: raise Falla('Los lugares de enemigos son todos de tipos que no elegiste.')
    jm, cede = jefe_modos(plan); NJ = 0
    if jm:
        R = [p for p in P if not p.get('c')] or P
        for i in range(min(12, 255 - NE, max(len(R), len(PL[jm])))):      # van despues de los comunes: el mod los usa solo en esos dos modos
            p = R[i % len(R)]; r = bytearray(PL[jm][i % len(PL[jm])]); r[0] = 0; struct.pack_into('<3h', r, 12, *[max(-32768, min(32767, round(t / 10))) for t in (p['x'], p['y'] + 50, p['z'])])
            struct.pack_into('<H', r, 8, en(struct.unpack_from('<H', r, 8)[0] * vida // 100, 50, 30000)); struct.pack_into('<2H', r, 24, 0x400, 60); q += bytes(r); NJ += 1
    os.makedirs(sal + '/st4', exist_ok=True); os.makedirs(sal + '/etc', exist_ok=True); z.guardar(sal + '/st4/r400.udas')
    with open(sal + '/etc/omake01.esl', 'wb') as f: f.write(q + bytes(8160 - len(q)))
    et = tr.sala[0]
    for ex in ('xsb', 'xwb'):
        for d, f in (('room', 'r%s' % tr.sala), ('foot', 'r%sf' % tr.sala)):
            o = os.path.join(sonidos, d, 'st' + et, f + '.' + ex)
            if os.path.isfile(o): shutil.copyfile(o, '%s/st4/r400%s.%s' % (sal, f[4:], ex))
    try: voces.completar(sal + '/st4', os.path.join(sonidos, 'room'), voces.de_lista(q), 'hermanas' if van['hermanas'] or jm == 'hermanas' else 'doctor' if van['doctor'] or jm == 'doctor' else None)
    except (voces.Raro, OSError, ValueError, struct.error): av.append('Algunos enemigos pueden quedar sin su sonido especial, como la motosierra.')
    s = plan['salida']
    ini = [('salida', '%d, %d, %d, %d' % (s[0], s[1] + 50, s[2], round(s[3]))), ('a_la_vez', en(int(plan.get('a_la_vez', 10)), 1, 20)), ('enemigos', NE), ('medallon', en(int(plan.get('medallon', 15)), 0, 300)), ('paquete', int(tr.sala, 16)), ('final', final)] + ([('jefes', NJ)] if NJ else []) + ([('quita', CLASES[cede][2])] if NJ and cede else [])
    with open(sal + '/arranque.txt', 'w', newline='') as f: f.write(''.join(' '.join(str(v) for v in x) + '\r\n' for x in tr.ar + chicas + abre))
    return ini, av, {'relojes': rel, 'bonus': bon, 'objetos': len(L) - rel - bon, 'abren': len(abre), 'puntos': len(P), 'm2': round(len(D) * PASO * PASO / 1e6)}

def leer_plan(sala, ini, udas, esl, lee):
    """Un mapa que no se hizo en la pagina: saca el plan de sus archivos"""
    z = Zona(udas); o = Zona(lee('r%s.udas' % sala)); oe = {e for e in tabla(o[b'AEV'], 0)}; ev = tabla(z[b'AEV'], 0); par = []
    for e in ev:
        if e[0x35] == 0xB and e not in oe:
            q = [struct.unpack_from('<2f', e, 20 + 8 * k) for k in range(4)]; m = lambda a, b: ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2)
            l = (m(q[0], q[3]), m(q[1], q[2])) if math.dist(q[0], q[1]) >= math.dist(q[1], q[2]) else (m(q[0], q[1]), m(q[3], q[2])); g = min(175, math.dist(*l) / 2); d = math.dist(*l) or 1; ux, uz = (l[1][0] - l[0][0]) / d * g, (l[1][1] - l[0][1]) / d * g
            par.append([round(l[0][0] + ux), round(l[0][1] + uz), round(l[1][0] - ux), round(l[1][1] - uz), round(struct.unpack_from('<f', e, 8)[0] + 300)])
    op = {'sin_saltos': z[b'SAT'] != o[b'SAT'], 'sin_escaleras': any(e[0x35] == 0x10 for e in oe) and not any(e[0x35] == 0x10 for e in ev), 'paredes': par}; tr = Trabajo(sala, lee, op); cosas = []
    for e in tabla(z[b'ITA'], 0):
        i, _, n = struct.unpack_from('<3H', e, 0x78); x, y, w = struct.unpack_from('<3f', e, 0x5c); c = {'x': round(x), 'y': round(y), 'z': round(w)}
        if i == RELOJ: cosas.append(dict(c, t='reloj', n=n, y=c['y'] - 110))
        elif i == BONUS: cosas.append(dict(c, t='bonus', y=c['y'] - 60))
        elif i in COSAS and e[0x80] not in (2, 4, 5): cosas.append(dict(c, t='objeto', id=i, n=n))
    pts = {}; cl = collections.Counter()
    for k in range(min(255, int(ini.get('enemigos', 64)))):
        r = esl[32 * k:32 * k + 32]
        if len(r) < 32 or not r[1]: continue
        x, y, w = [10 * v for v in struct.unpack_from('<3h', r, 12)]; n = tr.nodo(x, y - 50, w, 2500); q = n or (round(x / PASO), round(w / PASO), y - 50)
        if not any(abs(q[0] - p[0]) <= 1 and abs(q[1] - p[1]) <= 1 for p in pts): pts[q] = 1
        for c, (_, _, em, cu, (a, b)) in CLASES.items():
            if r[1] == em and r[2] in cu and a <= struct.unpack_from('<H', r, 8)[0] <= b: cl[c] += 1; break
    t = [float(v) for v in ini['salida'].split(',')]; tot = sum(cl.values()) or 1; quedan = {r[1] for r in adornos(z)}
    com = {c: n for c, n in cl.items() if c not in JEFES}; mx = max(com.values() or [1]) if com else 1
    return tr, {'zona': sala, 'salida': [round(t[0]), round(t[1] - 50), round(t[2]), round(t[3])], 'cosas': cosas, 'enemigos': [{'x': q[0] * PASO, 'y': round(q[2]), 'z': q[1] * PASO} for q in list(pts)[:MAX_PUNTOS]],
                'clases': {c: (max(5, round(tot / n)) if c in JEFES else 4 if n > .75 * mx and len(com) > 1 else 2 if n > .35 * mx else 1) for c, n in cl.items()} or {'aldeanos': 2}, 'a_la_vez': int(ini.get('a_la_vez', 10)), 'vida': 100, 'medallon': int(ini.get('medallon', 15)),
                'puertas': [r[1] for r in adornos(o) if r[0] in PUERTAS and r[1] not in quedan], 'quita': ['e%d' % r[1] for r in adornos(o) if suelto(r) and r[1] not in quedan], 'paredes': par, 'sin_saltos': op['sin_saltos'], 'sin_escaleras': op['sin_escaleras']}
