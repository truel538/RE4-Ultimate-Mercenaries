# arma creador/python: el Python oficial de Windows, solo con lo que usan los creadores. Uso: creador_python.py <partes> <salida>   (con Python 3.13)
import sys,os,py_compile,zipfile,shutil,importlib.util,marshal
assert sys.version_info[:2]==(3,13); A,B=sys.argv[1:3]; os.makedirs(B,exist_ok=True)
for f in ('pythonw.exe','python313.dll','python3.dll','vcruntime140.dll','vcruntime140_1.dll','LICENSE.txt'): shutil.copyfile(f'{A}/{f}',f'{B}/{f}')
for f in ('_ctypes.pyd','libffi-8.dll','_socket.pyd','select.pyd','unicodedata.pyd','_bz2.pyd','_lzma.pyd'): shutil.copyfile(f'{A}/DLLs/{f}',f'{B}/{f}')
z=zipfile.ZipFile(f'{B}/python313.zip','w',zipfile.ZIP_DEFLATED,compresslevel=9); n=0
for b,_,fs in sorted(os.walk(f'{A}/Lib')):
    for f in sorted(fs):
        r=os.path.relpath(os.path.join(b,f),f'{A}/Lib').replace(os.sep,'/'); c=compile(open(os.path.join(b,f),'rb').read(),r,'exec',dont_inherit=True)
        z.writestr(zipfile.ZipInfo(r+'c',(2026,1,1,0,0,0)),importlib.util.MAGIC_NUMBER+bytes(12)+marshal.dumps(c),zipfile.ZIP_DEFLATED); n+=1
z.close(); open(f'{B}/python313._pth','w',newline='').write('python313.zip\r\n.\r\n..\r\n'); print(n,'modulos',sum(os.path.getsize(f'{B}/{x}') for x in os.listdir(B)))
