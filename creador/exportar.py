# -*- coding: utf-8 -*-
"""Exportar e importar personajes y mapas, en un ZIP que se elige donde guardar.
El de un mapa lleva el plan, los nombres y la foto: nada del juego. Quien lo importa lo arma con el suyo.
El de un personaje es su carpeta. Lo que se importa puede venir de cualquiera: se mira archivo por archivo y no se copia nada que no sea de un personaje"""
import os, re, json, shutil, zipfile
import mapas as MAPAS
Mal = MAPAS.Mal
AQUI = os.path.dirname(os.path.abspath(__file__)); TMP = os.path.join(AQUI, '_exportar'); MARCA = 'ultimate_mercenaries.json'; VERSION = 1
JUEGO = re.compile(r'(?:Em|ImagePackHD|ImagePack|snd|cmn)/[A-Za-z0-9_-]{1,40}\.(?:udas|das|pack|xwb|xsb|dat)(?:\.yz2)?(?:\.lfs)?$'); NUMERO = re.compile(r'sonidos/\d{1,3}\.wav$')
TOPE = 900 << 20
listo = {}                                                    # lo ultimo que se preparo para bajar

def limpia():
    shutil.rmtree(TMP, ignore_errors=True); os.makedirs(TMP, exist_ok=True); listo.clear()
def nombre_archivo(n, que):
    n = re.sub(r'\s+', ' ', re.sub(r'[\\/:*?"<>|\x00-\x1f]', '', n)).strip(' .') or que
    return '%s (%s).zip' % (n[:60], que)
def cierra(f, n, **mas):
    listo.update(ruta=f, nombre=n); return dict({'archivo': n, 'bytes': os.path.getsize(f)}, **mas)

def modelo_limpio(m):                                        # del modelo queda solo la version elegida, y sin rutas raras
    if not isinstance(m, dict): return None
    ops = m.get('opciones') if isinstance(m.get('opciones'), list) else []; i = m.get('elegida', 0); r = {'titulo': str(m.get('titulo') or '')[:120], 'opciones': [], 'elegida': 0, 'avisos': []}
    if isinstance(i, int) and 0 <= i < len(ops) and isinstance(ops[i], dict):
        o = ops[i]; t = {k: str(o[k])[:300] if o.get(k) else None for k in ('raiz', 'pl', 'em', 'pack', 'reemplaza', 'voz', 'nombre')}
        if not any('..' in (v or '') or ':' in (v or '') or '\\' in (v or '') for k, v in t.items() if k in ('em', 'pack', 'voz')) and o.get('base') in ('leon', 'ada', 'hunk', 'krauser', 'wesker'):
            r['opciones'] = [dict(t, sd=bool(o.get('sd')), base=o['base'], traje=o['traje'] if isinstance(o.get('traje'), int) else 0, extra=[])]
    if m.get('mov') in ('leon', 'ada'): r['mov'] = m['mov']
    return r
def meta_limpia(m):
    r = {}
    if not isinstance(m, dict): return r
    if isinstance(m.get('balance'), dict): r['balance'] = {'auto': bool(m['balance'].get('auto', True))}
    if isinstance(m.get('mano'), int): r['mano'] = m['mano']
    x = modelo_limpio(m.get('modelo'))
    if x: r['modelo'] = x
    return r

# ---------- exportar ----------
def personaje(p, nombre, permitidos, meta, que):
    limpia(); f = os.path.join(TMP, 'sale.zip'); d = re.sub(r'^\d+\s*', '', os.path.basename(p)) or 'personaje'
    with zipfile.ZipFile(f, 'w', zipfile.ZIP_DEFLATED, compresslevel=5) as z:
        z.writestr(MARCA, json.dumps({'tipo': 'personaje', 'version': VERSION, 'nombre': nombre}, ensure_ascii=False)); z.write(os.path.join(p, 'personaje.ini'), d + '/personaje.ini')
        x = meta_limpia(meta)
        if x: z.writestr(d + '/creador.json', json.dumps(x, ensure_ascii=False, indent=1))
        for b, ds, fs in os.walk(p):
            ds[:] = sorted(q for q in ds if not q.startswith(('_', '.')))
            for n in sorted(fs):
                r = os.path.relpath(os.path.join(b, n), p).replace(os.sep, '/')
                if r in permitidos or JUEGO.match(r) or NUMERO.match(r): z.write(os.path.join(b, n), d + '/' + r)
    return cierra(f, nombre_archivo(nombre, que))
def mapa(p, i, que):
    g = os.path.join(p, 'plan.json')
    if not os.path.isfile(g): raise Mal('Este mapa ya viene con Ultimate Mercenaries y no hace falta exportarlo. Si quieres compartirlo con cambios, edítalo y guárdalo primero.')
    with open(g, encoding='utf-8') as h: plan = MAPAS.limpio(json.load(h))
    limpia(); f = os.path.join(TMP, 'sale.zip'); n = i.get('nombre') or os.path.basename(p)
    with zipfile.ZipFile(f, 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr(MARCA, json.dumps({'tipo': 'mapa', 'version': VERSION, 'nombre': n, 'nombre_en': i.get('nombre_en', ''), 'plan': plan}, ensure_ascii=False))
        if os.path.isfile(os.path.join(p, 'foto.png')): z.write(os.path.join(p, 'foto.png'), 'foto.png')
    return cierra(f, nombre_archivo(i.get('nombre_en') or n if que == 'map' else n, que))

# ---------- importar ----------
def leer(z, n, tope):
    b = z.open(n).read(tope + 1)
    if len(b) > tope: raise Mal('Ese archivo es demasiado grande.')
    return b
def abre(ruta, quiero):
    """devuelve el zip abierto, sus archivos {nombre: entrada} y la marca"""
    NO = 'Ese archivo no sirve. Tiene que ser un ZIP exportado desde el creador de Ultimate Mercenaries.'
    try: z = zipfile.ZipFile(ruta)
    except (zipfile.BadZipFile, OSError): raise Mal(NO)
    try:
        A = {e.filename.replace('\\', '/'): e for e in z.infolist() if not e.is_dir()}
        if len(A) > 3000 or sum(e.file_size for e in A.values()) > TOPE: raise Mal('Ese archivo es demasiado grande.')
        k = {}; tipo = None
        if MARCA in A:
            k = json.loads(leer(z, A[MARCA], 4 << 20).decode('utf-8')); tipo = k.get('tipo') if isinstance(k, dict) else None
            if tipo in ('personaje', 'mapa') and isinstance(k.get('version'), int) and k['version'] > VERSION: raise Mal('Ese archivo se hizo con una versión más nueva de Ultimate Mercenaries. Actualiza el mod para importarlo.')
        elif any(n.split('/')[-1] == 'personaje.ini' for n in A): tipo = 'personaje'      # la carpeta comprimida a mano tambien vale
        if tipo not in ('personaje', 'mapa'): raise Mal(NO)
        if tipo != quiero: raise Mal('Ese archivo es de un mapa. Se importa desde el creador de mapas.' if tipo == 'mapa' else 'Ese archivo es de un personaje. Se importa desde el creador de personajes.')
        return z, A, k
    except (ValueError, RuntimeError, NotImplementedError, zipfile.BadZipFile): z.close(); raise Mal(NO)
    except BaseException: z.close(); raise
def trae_mapa(ruta):
    z, A, k = abre(ruta, 'mapa')
    with z:
        try: plan = MAPAS.limpio(k['plan'])
        except (KeyError, TypeError, AttributeError, ValueError, IndexError): raise Mal('Ese mapa tiene algo mal y no se pudo leer.')
        foto = False
        if 'foto.png' in A:
            b = leer(z, A['foto.png'], 20 << 20)
            if b[:8] == b'\x89PNG\r\n\x1a\n':
                with open(os.path.join(TMP, 'foto.png'), 'wb') as f: f.write(b)
                foto = True
    return {'nombre': str(k.get('nombre') or '')[:40], 'nombre_en': str(k.get('nombre_en') or '')[:40], 'plan': plan, 'foto': foto}
FIRMA = {'.png': b'\x89PNG', '.wav': b'RIFF', '.udas': None, '.xwb': None}
def trae_personaje(ruta, permitidos):
    """deja los archivos en _exportar/pj y devuelve esa carpeta"""
    z, A, k = abre(ruta, 'personaje'); o = os.path.join(TMP, 'pj'); shutil.rmtree(o, ignore_errors=True); os.makedirs(o)
    with z:
        r = min((n[:-len('personaje.ini')] for n in A if n == 'personaje.ini' or n.endswith('/personaje.ini')), key=len, default=None)
        if r is None: raise Mal('A ese personaje le falta su ficha (personaje.ini).')
        total = 0
        for n, e in A.items():
            if not n.startswith(r): continue
            q = n[len(r):]
            if q == 'personaje.ini': tope = 200000
            elif q == 'creador.json': tope = 1 << 20
            elif q in permitidos or JUEGO.match(q) or NUMERO.match(q): tope = 400 << 20
            else: continue
            d = os.path.join(o, *q.split('/')); os.makedirs(os.path.dirname(d), exist_ok=True); firma = FIRMA.get(os.path.splitext(q)[1].lower()); van = 0
            try:
                with z.open(e) as a, open(d, 'wb') as f:
                    while True:
                        b = a.read(1 << 20)
                        if not b: break
                        if not van and firma and not b.startswith(firma): raise Mal('El archivo %s está dañado.' % q)
                        van += len(b); total += len(b)
                        if van > tope or total > TOPE: raise Mal('Ese archivo es demasiado grande.')
                        f.write(b)
            except (RuntimeError, NotImplementedError, zipfile.BadZipFile, EOFError, OSError): raise Mal('El archivo %s está dañado.' % q)
    m = os.path.join(o, 'creador.json')
    if os.path.isfile(m):
        try:
            with open(m, encoding='utf-8') as f: x = meta_limpia(json.load(f))
        except (ValueError, OSError): x = {}
        with open(m, 'w', encoding='utf-8') as f: json.dump(x, f, ensure_ascii=False, indent=1)
    return o
