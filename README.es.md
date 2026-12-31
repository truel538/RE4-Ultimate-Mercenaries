# RE4 Ultimate Mercenaries

[English](README.md)

[![Wesker rodeado de enemigos en el Laberinto](capturas/portada.jpg)](https://youtu.be/aYszTq_ms2Y)

Un mod hecho por fans para **Los Mercenarios** de Resident Evil 4 (2005, Steam). Agrega mapas, modos de juego, tus propios personajes y las herramientas para crearlos. Funciona con el juego original y con el RE4 HD Project 1.1.

### [▶ Ver el tráiler](https://youtu.be/aYszTq_ms2Y)

### [⬇ Descargar la última versión](https://github.com/truel538/RE4-Ultimate-Mercenaries/releases/latest)

Gratis, en español y en inglés. Es el archivo `.zip`, no "Source code".

## Qué agrega

- **4 mapas**: La cabaña, Cementerio, Galería y Laberinto, hechos con zonas de la historia.
- **4 modos**: Competencia, Carrera armamentística, Desafío y Debes morir.
- **Creador de personajes**: modelo, armas, vida, voces, música e imágenes de los menús.
- **Creador de mapas**: eliges una zona del juego, colocas enemigos, relojes y objetos en 3D, y la juegas.
- **Marcadores**, **modo foto** (F9) y soporte para control.
- Español e inglés.

## Capturas

| | |
| --- | --- |
| ![Los modos nuevos en el menú principal](capturas/menu.jpg)<br>Los modos nuevos en el menú principal | ![Laberinto](capturas/laberinto.jpg)<br>Laberinto |
| ![Cementerio, en modo foto](capturas/cementerio.jpg)<br>Cementerio, en modo foto | ![Creador de mapas](capturas/creador_de_mapas.jpg)<br>Creador de mapas |

![El launcher](capturas/launcher.png)

## Qué hace falta

- Resident Evil 4 (2005) de Steam, **versión 1.0.6** (con la 1.1.0 no funciona)
- [re4_tweaks](https://github.com/nipkownix/re4_tweaks) (el HD Project ya lo trae)
- El **parche de 4 GB** en `bio4.exe`, para que el juego pueda usar más memoria. Si re4_tweaks ofrece aplicarlo, acéptalo
- Windows 10 u 11 de 64 bits
- La historia terminada, para que aparezca Los Mercenarios

## Instalar

Descarga el archivo `.zip` de la [última versión](https://github.com/truel538/RE4-Ultimate-Mercenaries/releases/latest), no "Source code". Descomprímelo fuera de la carpeta del juego, abre `RE4 Ultimate Mercenaries.exe` y pulsa **Jugar**.

## Sin archivos del juego

Ni este repositorio ni el paquete llevan archivos de Capcom ni del HD Project. Cada mapa se reparte como una receta chica (`receta.bin`) que dice qué partes tomar del juego de cada uno, y el launcher lo arma. Las fotos de los mapas (`foto.png`, `portada.jpg`) y las de `capturas/` son capturas de pantalla.

## Qué hay en cada carpeta

| Carpeta | Qué es |
| --- | --- |
| `mod/` | El mod: `X3DAudio1_7.dll`, C++ de 32 bits sin la biblioteca estándar |
| `launcher/` | El launcher: C++ de 64 bits, solo con la API de Windows |
| `creador/` | Los creadores de personajes y de mapas: un servidor local en Python y páginas web |
| `creador/zonas/` | Convierte una zona de la historia en un mapa de Los Mercenarios |
| `mapas/` | Los 4 mapas, y los carteles de los menús en `_comun` |
| `recetas/` | Hace `receta.bin` a partir de un mapa terminado |
| `herramientas/`, `logo/` | Programas que dibujan los carteles y el ícono, y recortan el Python incluido |
| `paquete/` | Los textos que van en el paquete |

## Armarlo

En Linux, con `clang`, `lld`, `llvm` y `node`:

```
./armar.sh carpeta/del/python-incluido
```

El resultado queda en `salida/RE4 Ultimate Mercenaries`. El parámetro es una carpeta hecha con `herramientas/python_incluido.py` a partir del Python 3.13 oficial para Windows. Sin ella se arma todo menos el Python incluido, que los creadores necesitan.

## Avisar de un problema

Completa el [formulario de errores](https://github.com/truel538/RE4-Ultimate-Mercenaries/issues/new/choose). Adjunta el registro: launcher, pestaña **Juego**, **Registro de la última partida**.

## Créditos

- nipkow y colaboradores, por [re4_tweaks](https://github.com/nipkownix/re4_tweaks)
- Albert y Cris, por el [RE4 HD Project](https://www.re4hd.com)
- Letras y otros componentes: [THIRD-PARTY.txt](THIRD-PARTY.txt)

La mayor parte del código se escribió con ayuda de inteligencia artificial (Claude).

## Licencia

[MIT](LICENSE). Resident Evil 4 es de Capcom. Este mod no es oficial ni tiene relación con Capcom.
