"""Idioma de los creadores. En español no cambia nada; en ingles manda las paginas de web\\en y traduce los mensajes del programa al salir.
Lo elige el launcher (pestaña Juego). Si se abre sin el launcher, vale lo ultimo que quedo ahi"""
import os, re
AQUI = os.path.dirname(os.path.abspath(__file__)); RAIZ = os.path.dirname(os.path.dirname(AQUI))
_l = [None]; _d = {}; _p = []

def poner(x):
    if x in ('es', 'en'): _l[0] = x
def cual():
    if _l[0]: return _l[0]
    x = os.environ.get('RE4_IDIOMA', '')
    if x not in ('es', 'en'):
        try:
            with open(os.path.join(RAIZ, 'launcher.ini'), encoding='utf-8-sig', errors='replace') as f: m = re.search(r'^idioma_actual\s*=\s*(\w+)', f.read(), re.M)
            x = m.group(1) if m else ''
        except OSError: x = ''
    _l[0] = x if x in ('es', 'en') else 'es'
    return _l[0]
def en(): return cual() == 'en'

def _leer():
    with open(os.path.join(AQUI, 'en_programa.txt'), encoding='utf-8-sig') as f:
        for l in f:
            if ' ||| ' not in l or l[0] == '#': continue
            a, b = l.rstrip('\r\n').split(' ||| ')
            if '%s' in a or '%d' in a:
                n = iter(re.findall('%[sd]', a)); r = re.escape(a).replace('%s', '(.+?)').replace('%d', r'(\d+)')
                _p.append((re.compile('^' + r + '$', re.S), b))
            else: _d[a] = b
def T(s):
    if not en() or not isinstance(s, str): return s
    if not _d: _leer()
    if s in _d: return _d[s]
    for r, b in _p:
        m = r.match(s)
        if m:
            g = [_d.get(x, x) for x in m.groups()]      # {1}, {2}...: cada parte en el lugar que pide el ingles
            return re.sub(r'\{(\d)\}', lambda k: g[int(k.group(1)) - 1], b)
    return s
# que parte de una respuesta son textos del programa. Los nombres que puso el usuario no se tocan
TEXTOS = {'error', 'mal', 'avisos', 'grupo'}
def respuesta(o, zona=False):
    if not en(): return o
    if isinstance(o, dict):
        r = {}
        for k, v in o.items():
            if k in TEXTOS: r[k] = [T(x) for x in v] if isinstance(v, list) else T(v)
            elif k == 'zonas' and isinstance(v, list): r[k] = [dict(z, nombre=T(z['nombre']), grupo=T(z['grupo']), tamano=T(z['tamano'])) for z in v]
            elif k == 'zona' and isinstance(v, dict) and 'nombre' in v: r[k] = dict(v, nombre=T(v['nombre']), agregados=[dict(u, nom=T(u['nom'])) for u in v.get('agregados', [])])
            elif k == 'zona' and isinstance(v, str): r[k] = T(v)
            elif k == 'opciones' and isinstance(v, list): r[k] = [dict(x, nombre=T(x['nombre'])) if isinstance(x, dict) and 'nombre' in x else x for x in v]
            else: r[k] = respuesta(v)
        return r
    if isinstance(o, list): return [respuesta(x) for x in o]
    return o
