// Arma web/en: las mismas paginas con los textos en ingles. Uso: node --expose-internals idioma/generar.js
const fs=require('fs'),path=require('path'),P=require('./partes.js');const W=path.join(__dirname,'..','web'),E=path.join(W,'en');fs.mkdirSync(E,{recursive:true});
const D=new Map,usado=new Set;for(const l of fs.readFileSync(path.join(__dirname,'en_paginas.txt'),'utf8').split(/\r?\n/)){if(!l||l[0]==='#')continue;const[a,b]=l.split(' ||| ');if(b===undefined)throw Error(l);if(D.has(a)&&D.get(a)!==b)throw Error('repetido: '+a);D.set(a,b)}
// las comillas de cada texto, para escapar bien
const acorn=require('internal/deps/acorn/acorn/dist/acorn'),marcas=new Map;for(const f of fs.readdirSync(W).filter(x=>/\.js$/.test(x))){const s=fs.readFileSync(path.join(W,f),'utf8'),l=[];const w=n=>{if(!n||typeof n!=='object')return;if(Array.isArray(n))return n.forEach(w);if(n.type==='Literal'&&typeof n.value==='string')l.push([n.start,n.end,s[n.start]]);for(const k in n)if(typeof n[k]==='object')w(n[k])};w(acorn.parse(s,{ecmaVersion:'latest',sourceType:'script'}));marcas.set(s,l)}
let faltan=0;const RARO=/[áéíóúñ¿¡]|\b(el|la|los|las|un|una|que|para|con|del|por|no|se|está|hay|tu|sin|este|esta|ese|esa)\b/i;
for(const f of fs.readdirSync(W).filter(x=>/\.js$/.test(x))){const s=fs.readFileSync(path.join(W,f),'utf8');const c=P(s,(x)=>{if(D.has(x)){usado.add(x);return D.get(x)}if(RARO.test(x)&&!/void main|^input|^[#.\[]|display:none|\(\w+\)$/.test(x)){console.log('FALTA '+f+': '+x);faltan++}});
  c.sort((a,b)=>b[0]-a[0]);let r=s;for(const[i,j,t]of c){if(s.slice(i,j).includes('\\')===false&&t.includes('\\'))throw Error(t);const q=marca(s,i);r=r.slice(0,i)+(q==="'"?t.replace(/'/g,"\\'"):q==='"'?t.replace(/"/g,'\\"'):t)+r.slice(j)}
  r=r.replace(/(BALAS\[\w\]\[0\])\.toLowerCase\(\)/g,'$1');                     // TMP ammo, no tmp ammo
  if(r!==s)fs.writeFileSync(path.join(E,f),r);else if(fs.existsSync(path.join(E,f)))fs.unlinkSync(path.join(E,f));console.log(f,c.length)}
function marca(s,i){return marcas.get(s)?.find(m=>i>=m[0]&&i<m[1])?.[2]||'`'}
for(const f of ['index.html','mapas.html']){let s=fs.readFileSync(path.join(W,f),'utf8').replace('lang="es"','lang="en"').replace('<body','<!-- Creador --><body');s=s.replace(/>([^<>]+)</g,(m,t)=>D.has(t)?(usado.add(t),'>'+D.get(t)+'<'):/[a-z]{3}/.test(t)&&!/ Creador /.test(t)?(console.log('FALTA '+f+': '+t),faltan++,m):m).replace('aria-label="Pasos"','aria-label="Steps"');fs.writeFileSync(path.join(E,f),s)}
for(const k of D.keys())if(!usado.has(k))console.log('SOBRA: '+k);console.log('faltan',faltan);
