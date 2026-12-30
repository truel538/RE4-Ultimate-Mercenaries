"""Los sonidos propios de algunos enemigos (motosierras, garrador, ametralladora) no estan con el enemigo sino en el banco de sonidos de la sala de
Mercenarios donde aparece. Una zona de la historia que no los tenia los deja mudos: aca se le agregan los que le faltan"""
import json, os, struct
AQUI = os.path.dirname(os.path.abspath(__file__)); DESDE = 0x3B; TOTAL = 128
SALAS = {0x16: 'r400', 0x1C: 'r402', 0x1D: 'r403', 0x20: 'r404'}       # numero de enemigo -> sala de la que salen
H = lambda d, o: struct.unpack_from('<H', d, o)[0]
I = lambda d, o: struct.unpack_from('<I', d, o)[0]
class Raro(Exception): pass

def crc(b):
    c = 0xFFFF
    for x in b:
        c ^= x
        for _ in range(8): c = c >> 1 ^ 0x8408 if c & 1 else c >> 1
    return c ^ 0xFFFF

class Lista:
    """.xsb: que onda suena con cada numero"""
    def __init__(s, d):
        if d[:4] != b'SDBK' or H(d, 4) != 0x2E or H(d, 6) != 0x2B or d[0x1B] != 1 or H(d, 0x13): raise Raro('lista')
        s.d = d; s.n = H(d, 0x15); s.cues = I(d, 0x26); s.nombres = I(d, 0x2A); s.cubos = I(d, 0x3E); s.claves = I(d, 0x42); s.voz = I(d, 0x46)
        s.fila = [d[s.cues + 15 * k:s.cues + 15 * k + 15] for k in range(s.n)]
        if any(f[0] != 5 for f in s.fila): raise Raro('fila')
    def sonido(s, k):                                        # (bytes, donde empezaba, lugares con una direccion, lugares con una onda)
        o = I(s.fila[k], 1); d = s.d[o:o + H(s.d, o + 7)]
        if not d[0] & 1: return d, o, [], [9]
        p = 10
        for m in (0x0E, 0x10): p += H(d, p) if d[0] & m else 0
        dirs = []; on = []
        for c in range(d[9]):
            q = p + 9 * c; dirs.append(q + 1); e = I(d, q + 1) - o; m = e + 1
            for _ in range(d[e]):
                t = I(d, m) & 0x1F
                if t not in (1, 4) or d[e] != 1: raise Raro('evento %d' % t)
                on.append(m + 8); m += 1
        return d, o, dirs, on

class Ondas:
    """.xwb: las ondas"""
    def __init__(s, d):
        if d[:4] != b'WBND' or I(d, 4) != 0x2E: raise Raro('ondas')
        s.d = d; s.seg = [struct.unpack_from('<2I', d, 12 + 8 * k) for k in range(5)]; b = s.seg[0][0]; s.n = I(d, b + 4)
        if I(d, b) & 0x20000 or I(d, b + 0x48) != 24 or s.seg[2][1] or s.seg[3][1]: raise Raro('ondas')
        s.al = I(d, b + 0x50); s.fila = [struct.unpack_from('<6I', d, s.seg[1][0] + 24 * k) for k in range(s.n)]
    def onda(s, k): f = s.fila[k]; o = s.seg[4][0] + f[2]; return f, s.d[o:o + f[3]]

def tabla(u):
    """La parte de sonidos de un .udas"""
    p = next((I(u, 0x20 + 32 * k + 12) for k in range(8) if I(u, 0x20 + 32 * k) == 4), 0)
    if not p or I(u, p + 0x20) != 1 or I(u, p + 0x30) != 6: raise Raro('tabla')
    b = p + I(u, p + 0x2C); t = b + I(u, b); n, a, e, c = struct.unpack_from('<4I', u, t)
    return p, b, t, e, I(u, b + 4), [u[t + e + 24 * k:t + e + 24 * k + 24] for k in range(n)]
usada = lambda e: not H(e, 0x16) & 0x8000

class Tonos:
    """Los datos de cada tono, que van delante de los numeros. Un numero que pide un tono que no esta hace que el juego lea basura y se cierre"""
    def __init__(s, u):
        p, b, t, e, az, E = tabla(u); a = I(u, t + 4); s.d = d = u[t + a:t + e]; h = s.h = struct.unpack_from('<6I', d, 0)
        s.ind = [H(d, h[1] + 2 * k) for k in range((h[2] - h[1]) // 2)]; s.reg = [d[h[2] + 24 * k:h[2] + 24 * k + 24] for k in range((h[3] - h[2]) // 24)]; s.gru = d[h[3]:h[4]]
        s.ond = [d[h[4] + 16 * k:h[4] + 16 * k + 16] for k in range((h[5] - h[4]) // 16)]; n = 1 + max(H(x, 12) for x in s.ond if h[5] + 46 * (H(x, 12) + 1) <= len(d)); s.dsp = [d[h[5] + 46 * k:h[5] + 46 * k + 46] for k in range(n)]
    def hay(s, w):                                       # w: el numero de tono como lo guarda el juego (pagina de 128 y lugar)
        q = (w >> 8) * 128 + (w & 255)
        if w & 255 > 127 or q >= len(s.ind) or s.ind[q] >= len(s.reg): return False
        o = I(s.reg[s.ind[q]], 20); return o < len(s.ond) and H(s.ond[o], 12) < len(s.dsp)
    def dame(s, w): x = s.reg[s.ind[(w >> 8) * 128 + (w & 255)]]; o = s.ond[I(x, 20)]; return x, o, s.dsp[H(o, 12)]
    def suma(s, x, o, z):
        q = len(s.ind); x = bytearray(x); o = bytearray(o); struct.pack_into('<I', x, 0, q); struct.pack_into('<2I', x, 16, 0, len(s.ond)); struct.pack_into('<H', o, 12, len(s.dsp))
        s.ind.append(len(s.reg)); s.reg.append(bytes(x)); s.ond.append(bytes(o)); s.dsp.append(bytes(z)); return q // 128 << 8 | q % 128
    def bytes(s):
        r = bytearray(s.d[:s.h[1]]); h = list(s.h)
        def pon(k, b, al): r.extend(b'\0' * (-len(r) % al)); h[k] = len(r); r.extend(b)
        pon(1, b''.join(struct.pack('<H', v) for v in s.ind), 4); pon(2, b''.join(s.reg), 4); pon(3, s.gru, 4); pon(4, b''.join(s.ond), 4); pon(5, b''.join(s.dsp), 4); r.extend(b'\0' * (-len(r) % 16)); struct.pack_into('<6I', r, 0, *h); return bytes(r)

def poner_tabla(u, E, T):
    """Cambia la parte de sonidos de un .udas por estos numeros y estos tonos"""
    p, b, t, _, az, _ = tabla(u); a = I(u, t + 4); k1 = p + 0x20; tam = I(u, k1 + 4); viejo = u[b:b + tam]; cab = bytearray(viejo[:t - b + a]) + T.bytes(); e = len(cab) - (t - b)
    nuevo = cab + b''.join(E); nuevo += b'\0' * (-len(nuevo) % 32); struct.pack_into('<I', nuevo, 4, len(nuevo)); struct.pack_into('<I', nuevo, t - b, len(E)); struct.pack_into('<I', nuevo, t - b + 8, e); nuevo += viejo[az:]; nuevo += b'\0' * (-len(nuevo) % 32)
    dif = len(nuevo) - (tam + -tam % 32); y = bytearray(u[:b]) + nuevo + u[b + tam + -tam % 32:]; struct.pack_into('<I', y, k1 + 4, len(nuevo))
    for q in range(1, 8):
        c = p + 0x20 + 32 * q
        if I(y, c) not in (1, 2): break
        if I(y, c) == 1 and I(y, c + 12) > b - p: struct.pack_into('<I', y, c + 12, I(y, c + 12) + dif)
    return bytes(y)

def reparar(u):
    """Los mapas hechos antes tenian numeros con tonos que no estaban. Devuelve el archivo arreglado, o None si estaba bien"""
    with open(os.path.join(AQUI, 'voces.json'), encoding='utf-8') as f: res = json.load(f)
    T = Tonos(u); E = tabla(u)[5]; ya = {}; n = 0
    for k, e in enumerate(E):
        if not usada(e): continue
        for s in SALAS.values():                         # de que sala se habia copiado
            v = bytes.fromhex(res[s].get(str(k), ''))
            if v and v[:0x13] + b'\0' + v[0x14:] == e:
                w = H(v, 0)
                if (s, w) not in ya: ya[s, w] = T.suma(*map(bytes.fromhex, res['tonos'][s][str(w)]))
                E[k] = struct.pack('<H', ya[s, w]) + e[2:]; n += 1; break
        else:
            if not T.hay(H(e, 0)): raise Raro('tono')
    return poner_tabla(u, E, T) if n else None

# la voz del que lleva la motosierra va siempre en los mismos numeros: en unas zonas es la de un hombre y en otras la de ellas. Se pisa con la que toca
MOTO = {'hermanas': 'r400', 'doctor': 'r101'}; LUGARES = ('61', '63', '64', '65', '86', '89')
# La ametralladora de J.J. (el disparo, los impactos y el giro del cano) usa numeros bajos, que en otras zonas son cualquier otra cosa o nada. Con
# soldados en el mapa se pisan siempre con los suyos, aunque el no este en la lista: en Debes morir cualquier soldado puede salir convertido en J.J.
def faltan(u, ems, res, moto=None):
    e = tabla(u)[5]; r = {}
    for em in sorted(ems):
        for k, v in res.get(SALAS.get(em), {}).items():
            k = int(k)
            if k not in r and not (k < len(e) and usada(e[k])): r[k] = (SALAS[em], bytes.fromhex(v))
    if 0x1D in ems: r.update({int(k): (SALAS[0x1D], bytes.fromhex(v)) for k, v in res['jj'].items()})
    if moto: r.update({int(k): (MOTO[moto], bytes.fromhex(res[MOTO[moto]][k])) for k in LUGARES})
    return r

def completar(st4, room, ems, moto=None):
    """st4: carpeta del mapa con r400.udas/xsb/xwb. room: BIO4/snd/room del juego. Devuelve cuantos agrego"""
    with open(os.path.join(AQUI, 'voces.json'), encoding='utf-8') as f: res = json.load(f)
    ru, rs, rw = (os.path.join(st4, 'r400.' + x) for x in ('udas', 'xsb', 'xwb'))
    if not all(os.path.isfile(x) for x in (ru, rs, rw)): return 0
    lee = lambda p: open(p, 'rb').read()
    u = lee(ru); f = faltan(u, ems, res, moto)
    if not f: return 0
    L = Lista(lee(rs)); W = Ondas(lee(rw)); base = {}
    for s in {s for s, _ in f.values()}: base[s] = (Lista(lee(os.path.join(room, 'st' + s[1], s + '.xsb'))), Ondas(lee(os.path.join(room, 'st' + s[1], s + '.xwb'))))
    M = next((b[0] for b in base.values() if b[0].n == TOTAL), None) or L                                   # los nombres 0 a 127 son iguales en todas: se copian
    if M.n != TOTAL or L.n > TOTAL: raise Raro('cantidad')
    # ondas
    cuerpo = bytearray(W.d[W.seg[4][0]:W.seg[4][0] + W.seg[4][1]]); filas = [list(x) for x in W.fila]; van = {}
    def onda(s, k):
        if (s, k) not in van:
            q, b = base[s][1].onda(k); cuerpo.extend(b'\0' * (-len(cuerpo) % 4)); van[s, k] = len(filas); filas.append([q[0], q[1], len(cuerpo), *q[3:]]); cuerpo.extend(b)
        return van[s, k]
    # sonidos: primero los de la zona, tal cual, y atras los nuevos
    fin = min([L.cues, L.cubos, L.claves, L.nombres]); son = bytearray(L.d[L.voz:fin]); cue = list(L.fila) + [L.fila[-1]] * (TOTAL - L.n); hechos = {}; mudo = None
    usados = {I(x, 1) for x in L.fila}; ns = H(L.d, 0x1C)
    for k, (s, _) in sorted(f.items()):
        S = base[s][0]; o = I(S.fila[k], 1)
        if (s, o) not in hechos:
            d, o0, dirs, on = S.sonido(k); d = bytearray(d); a = L.voz + len(son)
            for q in dirs: struct.pack_into('<I', d, q, I(d, q) - o0 + a)
            for q in on: struct.pack_into('<H', d, q, onda(s, H(d, q)))
            hechos[s, o] = a; son += d; ns += 1
        cue[k] = S.fila[k][:1] + struct.pack('<I', hechos[s, o]) + S.fila[k][5:]
    c = L.voz + len(son); cu = c + 15 * TOTAL; cl = cu + 2 * TOTAL; no = cl + 6 * TOTAL
    cla = bytearray(M.d[M.claves:M.claves + 6 * TOTAL])
    for k in range(TOTAL): struct.pack_into('<I', cla, 6 * k, I(cla, 6 * k) - M.nombres + no)
    x = bytearray(L.d[:L.voz]) + son + b''.join(cue) + M.d[M.cubos:M.cubos + 2 * TOTAL] + cla + M.d[M.nombres:]
    struct.pack_into('<H', x, 0x15, TOTAL); struct.pack_into('<H', x, 0x19, TOTAL); struct.pack_into('<H', x, 0x1C, ns); x[0x1E:0x22] = M.d[0x1E:0x22]
    for q, v in ((0x26, c), (0x2A, no), (0x3E, cu), (0x42, cl)): struct.pack_into('<I', x, q, v)
    struct.pack_into('<H', x, 8, crc(x[18:]))
    b0, bl = W.seg[0]; ini = W.seg[1][0]; meta = b''.join(struct.pack('<6I', *q) for q in filas); dat = ini + len(meta); dat += -dat % 4
    w = bytearray(W.d[:ini]) + meta; w += b'\0' * (dat - len(w)) + cuerpo; struct.pack_into('<I', w, b0 + 4, len(filas))
    for k, v in ((1, (ini, len(meta))), (2, (dat, 0)), (3, W.seg[3] if not W.seg[3][0] else (dat, 0)), (4, (dat, len(cuerpo)))): struct.pack_into('<2I', w, 12 + 8 * k, *v)
    # tabla del juego
    p, b, t, e, az, E = tabla(u); vacia = next((q for q in E if not usada(q)), None) or b'\0' * 22 + b'\0\x80'; E = E + [vacia] * (TOTAL - len(E))
    T = Tonos(u); ya = {}
    for k, (q, v) in f.items():
        v = bytearray(v); v[0x13] = 0; o = H(v, 0)
        if (q, o) not in ya: ya[q, o] = T.suma(*map(bytes.fromhex, res['tonos'][q][str(o)]))
        struct.pack_into('<H', v, 0, ya[q, o]); E[k] = bytes(v)
    y = poner_tabla(u, E, T)
    for r, q in ((ru, y), (rs, x), (rw, w)):
        with open(r + '.tmp', 'wb') as h: h.write(q)
        os.replace(r + '.tmp', r)
    return len(f)

def de_lista(esl): return {esl[32 * k + 1] for k in range(len(esl) // 32) if esl[32 * k + 1]}
