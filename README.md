# friesfetch
![Captura de friesfetch en Debian Trixie](friesfetch.png)

Herramienta de información del sistema en formato fetch (estilo neofetch) desarrollada en C++ con arte ASCII personalizado y paleta de colores ANSI.

## Descripción

`friesfetch` lee directamente desde los archivos del kernel de Linux (`/proc` y `/etc`) para mostrar en la terminal especificaciones del sistema operativo, kernel, arquitectura, uptime, CPU, memoria RAM y paleta de colores de forma rápida y ligera.

## Requisitos

- Compilador de C++ (`g++`) compatible con C++17
- Sistema operativo Linux (requiere lectura de `/proc` y `/etc/os-release`)

## Compilación y Ejecución

El proyecto incluye un Makefile para simplificar la compilación y ejecución.

### 1. Compilar el programa
```bash
make
```

### 2. Compilar y ejecutar en un solo paso
```bash
make run
```

### Compilación manual con g++
Si prefieres compilarlo manualmente sin el Makefile:
```bash
g++ main.cpp -o friesfetch -O3
```

## Instalación opcional en el sistema

Para tener `friesfetch` disponible en todo tu sistema mediante la terminal, puedes copiar el binario compilado a tu directorio local de binarios:

```bash
mkdir -p ~/.local/bin
cp friesfetch ~/.local/bin/
```
*(Asegúrate de tener `~/.local/bin` agregado a tu variable de entorno `PATH`)*
