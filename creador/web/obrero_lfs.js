// descomprime los archivos del juego aparte, asi la pagina no se traba
importScripts('conversor.js');onmessage=e=>{try{const d=Conv.lfs(new Uint8Array(e.data));postMessage({ok:d},[d.buffer])}catch(x){postMessage({mal:x.message})}};
