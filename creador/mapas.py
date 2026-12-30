# -*- coding: utf-8 -*-
"""Pagina de mapas: lista, plano, guardado. Lo usa creador.py"""
import idioma as ID
import os, re, sys, json, time, shutil, tempfile, unicodedata, subprocess
AQUI = os.path.dirname(os.path.abspath(__file__)); RAIZ = os.path.dirname(AQUI); sys.path.insert(0, os.path.join(AQUI, 'zonas'))
import motor
GUARDADOS = os.path.join(RAIZ, 'guardados', 'mapas'); TRABAJO = os.path.join(AQUI, '_zonas'); FOTOS = {'foto.png', 'nombre.png', 'nombre_en.png', 'portada.jpg'}
_abiertas = {}

class Mal(Exception): pass

def base():
    for p in (os.path.join(RAIZ, 'mapas'), os.path.join(RAIZ, 'mapas prueba', 'mapas')):
        if os.path.isdir(p): return p
    return os.path.join(RAIZ, 'mapas')

def valida(d):
    if not d or d.startswith(('_', '.')) or re.search(r'[\\/:*?"<>|]', d) or '..' in d: raise Mal('Mapa no válido.')
    return d
def carpeta(d):
    valida(d)
    for b in (base(), GUARDADOS):
        p = os.path.join(b, d)
        if os.path.isfile(os.path.join(p, 'mapa.ini')): return p
    raise Mal('Ese mapa ya no está.')

def ini(p):
    r = {}
    with open(os.path.join(p, 'mapa.ini'), encoding='utf-8-sig', errors='replace') as f:
        for l in f:
            if '=' in l and l[0] not in '#;': k, v = l.split('=', 1); r[k.strip()] = v.strip()
    return r
def escribir_ini(p, r):
    t = os.path.join(p, 'mapa.ini.tmp')
    with open(t, 'w', encoding='utf-8', newline='') as f: f.write(''.join('%s = %s\r\n' % (k, v) for k, v in r.items()))
    os.replace(t, os.path.join(p, 'mapa.ini'))

def sala_de(r):
    try: s = '%x' % int(r.get('paquete', ''))
    except ValueError: s = '11c'
    return s if s in motor.ZONAS else None

def lista():
    r = []
    for b, act in ((base(), True), (GUARDADOS, False)):
        if not os.path.isdir(b): continue
        for d in os.listdir(b):
            p = os.path.join(b, d)
            if d.startswith(('_', '.')) or not os.path.isfile(os.path.join(p, 'mapa.ini')): continue
            try: i = ini(p)
            except OSError: continue
            s = sala_de(i); f = os.path.join(p, 'foto.png'); o = i.get('orden', '')
            r.append({'dir': d, 'nombre': i.get('nombre') or d, 'nombre_en': i.get('nombre_en', ''), 'orden': int(o) if o.isdigit() else 1000, 'zona': motor.ZONAS[s]['nombre'] if s else '', 'activo': act, 'foto': int(os.path.getmtime(f)) if os.path.isfile(f) else 0})
    return sorted(r, key=lambda x: (not x['activo'], x['orden'], x['dir'].lower()))

def zonas():
    r = []
    for z in motor.ZONAS.values():
        t = z['tipo']; m = z.get('camina', 0)
        if t in ('especial: vehículo', 'especial: agua') or m < 30 or z['falta']: continue
        r.append({'sala': z['sala'], 'nombre': z['nombre'], 'grupo': z['grupo'], 'tamano': '%s · %d m²' % ('Muy grande' if m >= 800 else 'Grande' if m >= 300 else 'Mediana' if m >= 120 else 'Pequeña' if m >= 60 else 'Muy pequeña', m)})
    return r

# ---------- archivos del juego ----------
def ruta_juego(juego, rel):
    """devuelve (ruta, comprimido)"""
    for s in ('BIO4', ''):
        p = os.path.join(juego, s, *rel.split('/'))
        if os.path.isfile(p + '.lfs'): return p + '.lfs', True
        if os.path.isfile(p): return p, False
    return None, False
def _listo(n, juego, rel):
    p, comp = ruta_juego(juego, rel); t = os.path.join(TRABAJO, n)
    if not p: raise Mal('Ultimate Mercenaries no encuentra el juego instalado y necesita sus zonas. Abre el creador desde el launcher y revisa la pestaña Juego.')
    return p, comp, t, not comp or os.path.isfile(t) and os.path.getmtime(t) >= os.path.getmtime(p)
def faltan(sala, juego):
    if sala not in motor.ZONAS: raise Mal('Esa zona no es conocida.')
    return [n for n, rel in motor.archivos(sala).items() if not _listo(n, juego, rel)[3]]
def crudo(sala, n, juego):
    rel = motor.archivos(sala).get(n) if sala in motor.ZONAS else None
    if not rel: raise Mal('Archivo no válido.')
    with open(_listo(n, juego, rel)[0], 'rb') as f: return f.read()
def modelo(sala, que, juego):
    """el modelo 3D de una zona, como viene en el juego: lo abre la pagina"""
    if sala not in motor.ZONAS: raise Mal('Esa zona no es conocida.')
    n = '44000%s.pack' % sala
    for rel in (['St%s/r%s.udas' % (sala[0], sala)] if que == 'udas' else ['St%s/r%s_%02d.DAT' % (sala[0], sala, int(que[1:]))] if que[0] == 't' else ['ImagePack/07000000.pack', 'ImagePack/07000000.pack.yz2'] if que == 'comun' else ['ImagePackHD/' + n, 'ImagePackHD/' + n + '.yz2', 'ImagePack/' + n, 'ImagePack/' + n + '.yz2']):
        p = ruta_juego(juego, rel)[0]
        if p:
            with open(p, 'rb') as f: return f.read()
    raise Mal('Ese archivo no está en el juego.')
def limpiar():                                               # quedan las ultimas 8 zonas descomprimidas
    if os.path.isdir(TRABAJO):
        l = sorted([os.path.join(TRABAJO, x) for x in os.listdir(TRABAJO) if re.fullmatch(r'r[0-9a-f]{3}\.udas', x) and x != 'r400.udas'], key=os.path.getmtime)
        for x in l[:-8]:
            try: os.remove(x)
            except OSError: pass
def lector(sala, juego):
    A = motor.archivos(sala)
    def lee(n):
        p, comp, t, ok = _listo(n, juego, A[n])
        if not ok: raise Mal('Falta preparar la zona. Vuelve a abrirla.')
        with open(t if comp else p, 'rb') as f: return f.read()
    return lee

def abrir(sala, op, juego):
    op = {'sin_saltos': bool(op.get('sin_saltos')), 'sin_escaleras': bool(op.get('sin_escaleras')), 'quita': sorted(q for q in op.get('quita') or [] if q[0] == 'o'), 'paredes': [[round(float(v)) for v in p[:5]] for p in op.get('paredes', []) if len(p) >= 5][:motor.MAX_PAREDES]}
    k = json.dumps([sala, op], sort_keys=True)
    if k not in _abiertas:
        t = motor.Trabajo(sala, lector(sala, juego), op)
        while len(_abiertas) > 3: _abiertas.pop(next(iter(_abiertas)))
        _abiertas[k] = t
    return _abiertas[k]

def numero(v, a, b, d):
    try: return max(a, min(b, round(float(v))))
    except (TypeError, ValueError, OverflowError): return d
def limpio(j):
    """el plan que manda la pagina, con todo en su rango"""
    pto = lambda c: {'x': numero(c.get('x'), -500000, 500000, 0), 'y': numero(c.get('y'), -100000, 100000, 0), 'z': numero(c.get('z'), -500000, 500000, 0)}
    if j.get('zona') not in motor.ZONAS: raise Mal('Esa zona no es conocida.')
    cosas = []; cu = {'reloj': 0, 'bonus': 0}
    for c in j.get('cosas', [])[:motor.MAX_COSAS]:
        t = c.get('t'); q = dict(pto(c), t=t)
        if t in cu:
            cu[t] += 1
            if cu[t] > (motor.MAX_RELOJES if t == 'reloj' else motor.MAX_BONUS): continue
            if t == 'reloj': q['n'] = numero(c.get('n'), 10, 300, 30)
        elif t == 'objeto' and c.get('id') in motor.PONIBLES: q['id'] = c['id']; q['n'] = numero(c.get('n'), 0, 200, 0)
        else: continue
        cosas.append(q)
    s = j.get('salida') or [0, 0, 0, 0]
    ade = {}
    for k, v in list((j.get('adentro') or {}).items())[:200]:
        if not re.fullmatch(r'[ce]\d{1,3}', k) or not motor.vale(v): continue
        t = v['t'] if v.get('t') in cu else 'objeto'; ade[k] = {'t': t, 'n': numero(v.get('n'), 10, 300, 30)} if t == 'reloj' else {'t': t} if t == 'bonus' else {'t': t, 'id': v['id'], 'n': numero(v.get('n'), 0, 200, 0)}
    return {'zona': j['zona'], 'rejas': bool(j.get('rejas')), 'adentro': ade if isinstance(j.get('adentro'), dict) else None, 'salida': [numero(v, -500000, 500000, 0) for v in (list(s) + [0] * 4)[:4]], 'cosas': cosas, 'enemigos': [dict(pto(c), **({'c': c['c']} if c.get('c') in motor.CLASES else {})) for c in j.get('enemigos', [])[:motor.MAX_PUNTOS]],
            'clases': {k: numero(v, 0, 100, 0) for k, v in (j.get('clases') or {}).items() if k in motor.CLASES and v}, **({'jefe': j['jefe']} if isinstance(j.get('jefe'), str) and j['jefe'] in motor.JEFES else {}), 'a_la_vez': numero(j.get('a_la_vez'), 1, 20, 10), 'vida': numero(j.get('vida'), 25, 400, 100), 'medallon': numero(j.get('medallon'), 0, 300, 15), 'puertas': sorted({numero(v, 0, 65535, 0) for v in j.get('puertas', [])}),
            'quita': sorted({q for q in j.get('quita') or [] if isinstance(q, str) and re.fullmatch(r'[eo]\d{1,3}', q)}), 'paredes': [[numero(v, -500000, 500000, 0) for v in p[:5]] for p in j.get('paredes', []) if len(p) >= 5][:motor.MAX_PAREDES], 'sin_saltos': bool(j.get('sin_saltos')), 'sin_escaleras': bool(j.get('sin_escaleras'))}

def simple(s):
    s = unicodedata.normalize('NFKD', s).encode('ascii', 'ignore').decode(); return re.sub(r'\s+', ' ', re.sub(r'[^A-Za-z0-9 _-]', '', s)).strip(' .-_').lower()[:40]

def traer(d, juego):
    """un mapa ya hecho, con su plan"""
    p = carpeta(d); i = ini(p); s = sala_de(i); f = os.path.join(p, 'plan.json')
    if not s: raise Mal('Ese mapa es de una zona desconocida.')
    if os.path.isfile(f):
        with open(f, encoding='utf-8') as h: plan = limpio(json.load(h))
        tr = abrir(plan['zona'], plan, juego)
    else:
        if not os.path.isfile(os.path.join(p, 'st4', 'r400.udas')): raise Mal('Este mapa todavía no está preparado. Abre el launcher y espera a que termine.')
        with open(os.path.join(p, 'st4', 'r400.udas'), 'rb') as h: u = h.read()
        with open(os.path.join(p, 'etc', 'omake01.esl'), 'rb') as h: e = h.read()
        tr, plan = motor.leer_plan(s, i, u, e, lector(s, juego))
    return {'dir': d, 'nombre': i.get('nombre') or d, 'nombre_en': i.get('nombre_en', ''), 'plan': plan, 'zona': tr.dibujo(), 'foto': os.path.isfile(os.path.join(p, 'foto.png')), 'original': not os.path.isfile(f)}

def guardar(j, juego):
    n, en = (re.sub(r'\s+', ' ', re.sub(r'[\x00-\x1f=#;]', '', j.get(k) or '')).strip()[:40] for k in ('nombre', 'nombre_en'))
    if en and not simple(en): raise Mal('Pon un nombre con letras o números.')
    n = n or en; en = '' if en == n else en
    if not simple(n): raise Mal('Pon un nombre con letras o números.')
    plan = limpio(j.get('plan') or {}); d = j.get('dir') or None; L = lista()
    if any(x['nombre'].lower() == n.lower() and x['dir'] != d for x in L): raise Mal('Ya hay un mapa que se llama %s.' % n)
    if d: dst = carpeta(d); viejo = ini(dst)
    else:
        if len([x for x in L if x['activo']]) >= 60: raise Mal('Ya hay 60 mapas, que es el máximo.')
        b = d = simple(n); k = 2; ya = {x['dir'].lower() for x in L}
        while d in ya or os.path.exists(os.path.join(base(), d)): d = '%s %d' % (b, k); k += 1
        dst = os.path.join(base(), d); viejo = {'orden': max([x['orden'] for x in L if x['orden'] < 1000] or [0]) + 1}
    if not juego: raise Mal('Ultimate Mercenaries no encuentra el juego instalado.')
    tr = abrir(plan['zona'], plan, juego); os.makedirs(TRABAJO, exist_ok=True); tmp = tempfile.mkdtemp(prefix='arma_', dir=TRABAJO)
    try:
        q, av, inf = motor.armar(tr, lector(plan['zona'], juego), plan, tmp, os.path.join(juego, 'BIO4', 'snd'))
        r = {'nombre': n, **({'nombre_en': en} if en else {}), 'orden': viejo.get('orden', 1000)}; r.update(q); escribir_ini(tmp, r)
        with open(os.path.join(tmp, 'plan.json'), 'w', encoding='utf-8') as f: json.dump(plan, f, ensure_ascii=False)
        for b, _, fs in os.walk(tmp):                        # recien ahora se toca el mapa: si algo falla antes, queda como estaba
            o = os.path.normpath(os.path.join(dst, os.path.relpath(b, tmp))); os.makedirs(o, exist_ok=True)
            for x in fs:
                if x != 'mapa.ini': os.replace(os.path.join(b, x), os.path.join(o, x))
        os.replace(os.path.join(tmp, 'mapa.ini'), os.path.join(dst, 'mapa.ini'))
        try: os.remove(os.path.join(dst, 'receta.bin'))      # la receta era para armar el mapa como venia: ya no corresponde
        except FileNotFoundError: pass
        if not en:                                           # si no, en ingles seguiria saliendo el nombre de antes
            try: os.remove(os.path.join(dst, 'nombre_en.png'))
            except FileNotFoundError: pass
    finally: shutil.rmtree(tmp, ignore_errors=True)
    limpiar(); return {'dir': d, 'nombre': n, 'nombre_en': en, 'avisos': av, 'info': inf}

def mover(d, de, a):
    o, t = os.path.join(de, valida(d)), os.path.join(a, d)
    if not os.path.isfile(os.path.join(o, 'mapa.ini')): raise Mal('Ese mapa ya no está.')
    if os.path.exists(t): raise Mal('Ya existe una carpeta con ese nombre.')
    os.makedirs(a, exist_ok=True); shutil.move(o, t)

def duplicar(d):
    p = carpeta(d); i = ini(p); L = lista()
    if len([x for x in L if x['activo']]) >= 60: raise Mal('Ya hay 60 mapas, que es el máximo.')
    ya = {x['nombre'].lower() for x in L}; b = (i.get('nombre') or d)[:23].strip() + ID.T(' copia'); n = b; k = 2
    while n.lower() in ya: n = '%s %d' % (b, k); k += 1
    s = simple(n) or 'mapa'; dd = s; k = 2; hay = {x['dir'].lower() for x in L}
    while dd in hay or os.path.exists(os.path.join(base(), dd)): dd = '%s %d' % (s, k); k += 1
    dst = os.path.join(base(), dd); os.makedirs(os.path.join(AQUI, '_borrar'), exist_ok=True); t = tempfile.mkdtemp(dir=os.path.join(AQUI, '_borrar'))
    try:                                                     # se arma aparte: recien aparece cuando esta entero
        c = os.path.join(t, 'mapa'); shutil.copytree(p, c); i['nombre'] = n; ing = i.pop('nombre_en', ''); i['orden'] = max([x['orden'] for x in L if x['orden'] < 1000] or [0]) + 1; en = ing and ing[:23].strip() + ' copy' + (' %s' % m[1] if (m := re.search(r' (\d+)$', n)) and n != b else '')
        if en: i['nombre_en'] = en
        elif os.path.isfile(os.path.join(c, 'nombre_en.png')): os.remove(os.path.join(c, 'nombre_en.png'))
        escribir_ini(c, i); os.rename(c, dst)
    finally: shutil.rmtree(os.path.join(AQUI, '_borrar'), ignore_errors=True)
    return {'dir': dd, 'nombre': n, 'nombre_en': en}

def eliminar(d):
    """primero lo aparta entero: si algun archivo esta abierto, no borra nada"""
    p = carpeta(d); b = os.path.join(AQUI, '_borrar'); shutil.rmtree(b, ignore_errors=True); os.makedirs(b, exist_ok=True); t = tempfile.mkdtemp(dir=b)
    try: os.rename(p, os.path.join(t, 'mapa'))
    except OSError: raise Mal('No se pudo eliminar porque alguno de sus archivos está abierto. Cierra el juego y prueba de nuevo.')
    shutil.rmtree(b, ignore_errors=True)

def igualar(a, b):
    """deja en b lo mismo que en a; solo copia lo que cambio"""
    os.makedirs(b, exist_ok=True); va = set()
    for x in os.scandir(a):
        if x.name == 'portada.jpg': continue
        va.add(x.name.lower()); o = os.path.join(b, x.name)
        if x.is_dir(): igualar(x.path, o); continue
        s = x.stat()
        if os.path.isfile(o):
            t = os.stat(o)
            if t.st_size == s.st_size and abs(t.st_mtime - s.st_mtime) < 2: continue
            os.chmod(o, 0o666)
        shutil.copy2(x.path, o)
    for x in os.scandir(b):
        if x.name.lower() in va or x.name == '_armado': continue           # _armado lo hace el juego
        if x.is_file(): os.chmod(x.path, 0o666); os.remove(x.path)
        elif x.is_dir() and not x.is_symlink(): shutil.rmtree(x.path, ignore_errors=True)
def abierto():
    if os.name != 'nt': return False
    r = subprocess.run(['tasklist', '/fi', 'imagename eq bio4.exe', '/nh'], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, creationflags=0x08000000); return b'bio4.exe' in r.stdout.lower()
def dar_pase(me):                                             # lo que deja el launcher al pulsar Jugar: sin esto el mod no se despierta
    with open(os.path.join(me, 'pase.txt'), 'w', newline='') as f: f.write('hora = %d' % ((int((time.time() + 11644473600) * 10**7) >> 23) & 0xFFFFFFFF))
def adaptar(me, d):
    """El HD Project cambia los modelos y el orden de las texturas de los objetos. El launcher sabe adaptar el mapa al juego instalado: se le pide sin ventana"""
    e = os.environ.get('RE4_EXE') or ''
    if not os.path.isfile(e): e = next((x for x in (os.path.join(RAIZ, n) for n in ('RE4 Ultimate Mercenaries.exe', os.path.join('launcher', 'RE4 Ultimate Mercenaries.exe'))) if os.path.isfile(x)), '')
    if not e: raise Mal('Falta el launcher (RE4 Ultimate Mercenaries.exe). Tiene que estar en la carpeta del mod.')
    try: subprocess.run([e, '--preparar'], stdin=subprocess.DEVNULL, timeout=180, creationflags=0x08000000 if os.name == 'nt' else 0)
    except (OSError, subprocess.SubprocessError): raise Mal('No se pudo preparar el mapa para tu juego. Pulsa Jugar en el launcher y elige el mapa ahí.')
    try: L = open(os.path.join(me, '_preparado', 'marca.txt'), encoding='utf-8').read().splitlines()
    except OSError: return                                    # el juego original no necesita nada
    if any(x.startswith('m %s ' % d) and x.endswith(' x') for x in L): raise Mal('No se pudo preparar el mapa: los archivos del juego no son los esperados.')
def probar(d, j, juego):
    """Pasa este mapa al juego y le deja un pedido: al abrirse entra solo. El juego lo borra al leerlo, y despues de cinco minutos no vale"""
    p = carpeta(d); b = os.path.join(juego or '', 'Bin32'); me = os.path.join(b, 'mercenario'); dll = os.path.join(b, 'X3DAudio1_7.dll'); pj = j.get('personaje') or ''
    if not os.path.isfile(os.path.join(b, 'bio4.exe')): raise Mal('Ultimate Mercenaries no encuentra el juego instalado. Revisa la pestaña Juego del launcher.')
    if os.path.dirname(p) != base(): raise Mal('Ese mapa está guardado aparte. Primero vuelve a ponerlo.')
    if pj and (re.search(r'[\\/:*?"<>|\r\n]', pj) or pj.startswith(('_', '.')) or not os.path.isfile(os.path.join(RAIZ, 'personajes', pj, 'personaje.ini'))): raise Mal('Elige un personaje.')
    if abierto(): raise Mal('El juego ya está abierto. Ciérralo y vuelve a pulsar Probar.')
    if not os.path.isdir(me) or not os.path.isfile(dll): raise Mal('El mod todavía no está en el juego. Pulsa Jugar una vez en el launcher y vuelve.')
    try:
        mia = next((x for x in (os.path.join(RAIZ, 'instalar', 'X3DAudio1_7.dll'), os.path.join(RAIZ, 'X3DAudio1_7.dll')) if os.path.isfile(x)), None)
        if mia and open(mia, 'rb').read() != open(dll, 'rb').read(): os.chmod(dll, 0o666); shutil.copyfile(mia, dll)
        for a, c in ((p, os.path.join(me, 'mapas', d)), *(((os.path.join(RAIZ, 'personajes', pj), os.path.join(me, 'personajes', pj)),) if pj else ()), (os.path.join(base(), '_comun'), os.path.join(me, 'mapas', '_comun')), (os.path.join(RAIZ, 'personajes', '_comun'), os.path.join(me, 'personajes', '_comun'))):
            if os.path.isdir(a): igualar(a, c)
        adaptar(me, d)
        hora = (int((time.time() + 11644473600) * 10**7) >> 23) & 0xFFFFFFFF
        with open(os.path.join(me, 'prueba.txt'), 'w', encoding='mbcs' if os.name == 'nt' else 'utf-8', newline='') as f: f.write('mapa = %s\r\npersonaje = %s\r\nenemigos = %d\r\nhora = %d\r\n' % (d, pj, bool(j.get('enemigos')), hora))
        dar_pase(me)
    except (PermissionError, UnicodeError): raise Mal('Windows no permitió copiar el mapa al juego. Abre el launcher como administrador y prueba de nuevo.')
    if os.name == 'nt': os.startfile('steam://rungameid/254700')
    return {}

def api(h, m, r, q, juego):
    """/api/mapas/..."""
    try:
        if m == 'GET' and not r: return {'app': 'mapas', 'mapas': lista(), 'zonas': zonas()}
        if m == 'GET' and len(r) == 2 and r[0] == 'faltan': return faltan(r[1], juego)
        if m == 'GET' and len(r) == 3 and r[0] == 'crudo': return crudo(r[1], r[2], juego)
        if m == 'GET' and len(r) == 3 and r[0] == 'modelo' and re.fullmatch('udas|pack|comun|t[0-9]', r[2]): return modelo(r[1], r[2], juego)
        if m == 'PUT' and len(r) == 3 and r[0] == 'listo':
            if r[1] not in motor.ZONAS or r[2] not in motor.archivos(r[1]): raise Mal('Archivo no válido.')
            h.cuerpo_a(os.path.join(TRABAJO, r[2])); _abiertas.clear(); return {}
        if m == 'POST' and len(r) == 2 and r[0] == 'nuevo':
            aj = motor.AJUSTES.get(r[1], {}); op = {k: aj.get(k) for k in ('sin_saltos', 'sin_escaleras')}; tr = abrir(r[1], op, juego); return {'dir': None, 'nombre': '', 'plan': tr.solo(), 'zona': tr.dibujo(), 'foto': False}
        if m == 'POST' and r == ['rehacer']:                 # cambiaron paredes, saltos o escaleras: el suelo es otro
            p = limpio(h.json()); tr = abrir(p['zona'], p, juego); return {'zona': tr.dibujo()}
        if m == 'POST' and r == ['repartir']:
            p = limpio(h.json()); tr = abrir(p['zona'], p, juego); return tr.solo(p['salida'])
        if m == 'POST' and r == ['revisar']:
            p = limpio(h.json()); a, b, _ = motor.revisar(abrir(p['zona'], p, juego), p); return {'mal': a, 'avisos': b}
        if m == 'POST' and r == ['guardar']: return guardar(h.json(), juego)
        if m == 'POST' and r == ['orden']:
            for k, d in enumerate(h.json().get('dirs', [])): p = carpeta(d); i = ini(p); i['orden'] = k + 1; escribir_ini(p, i)
            return lista()
        if len(r) >= 2 and r[0] == 'uno':
            d = valida(r[1])
            if m == 'GET' and r[2:] == ['zona']: s = sala_de(ini(carpeta(d))); f = os.path.join(carpeta(d), 'plan.json'); return {'sala': json.load(open(f, encoding='utf-8'))['zona'] if os.path.isfile(f) else s}
            if m == 'GET' and len(r) == 2: return traer(d, juego)
            if m == 'POST' and r[2:] == ['probar']: return probar(d, h.json(), juego)
            if m == 'POST' and r[2:] == ['exportar']:
                import exportar; p = carpeta(d); return exportar.mapa(p, ini(p), 'map' if ID.en() else 'mapa')
            if m == 'POST' and r[2:] == ['duplicar']: return duplicar(d)
            if m == 'DELETE' and len(r) == 2: eliminar(d); return lista()
            if m == 'POST' and r[2:] == ['poner']: mover(d, GUARDADOS, base()); return lista()
            if m == 'PUT' and len(r) == 3 and r[2] in FOTOS: h.cuerpo_a(os.path.join(carpeta(d), r[2])); return {}
    except motor.Falla as e: raise Mal(str(e))
    except (KeyError, IndexError, ValueError, StopIteration) as e:
        import traceback; traceback.print_exc(); raise Mal('Esa zona tiene algo inesperado y no se pudo abrir. Prueba con otra.')
    raise Mal('Pedido no válido.')
