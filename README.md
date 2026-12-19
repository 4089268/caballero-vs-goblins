# Caballero vs Goblins

Juego 2D en C++20 con SFML 3.1. Proyecto para aprender C++ y desarrollo de videojuegos.

## Sesión 1: entorno y primera ventana

Al terminar debes ver una ventana verde con el caballero en el centro (ver `captura-paso1.png`). `Esc` cierra la ventana.

### En la Mac

1. Instala las herramientas de compilación: `xcode-select --install`
2. Instala CMake 3.28 o más nuevo: `brew install cmake` (si no tienes Homebrew, instálalo desde https://brew.sh)
3. Desde la carpeta del proyecto:
   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
   cmake --build build -j
   cd build/bin && ./juego
   ```
   La primera vez tarda unos minutos porque descarga y compila SFML.

Si prefieres un IDE: CLion o VS Code con la extensión "CMake Tools" abren `CMakeLists.txt` directamente.

### En Windows

1. Instala Visual Studio 2022 (Community) con la carga de trabajo **"Desarrollo para el escritorio con C++"**, que ya incluye CMake.
2. En Visual Studio: **Archivo > Abrir > Carpeta** y elige la carpeta del proyecto. Espera a que termine de configurar CMake.
3. Elige `juego.exe` como elemento de inicio y presiona F5.

Si sale "No se pudo cargar assets/knight.png", el programa se está ejecutando desde otra carpeta. Ejecútalo desde la carpeta donde quedó `juego.exe`, que también tiene la carpeta `assets`.

### Qué observar en `src/main.cpp`

- **`sf::Texture` contra `sf::Sprite`:** la textura es la imagen cargada (pesada, se carga una vez). El sprite es ligero: solo apunta a la textura y guarda posición y escala. Si la textura se destruye antes que el sprite, el programa falla. Esa es la primera lección de tiempo de vida de objetos en C++, algo que en C# resolvía el recolector de basura.
- **Objetos en la pila (stack):** `window`, `knightTexture` y `knight` no usan `new`. Se destruyen solos al salir de `main`. Esto se llama RAII.
- **`std::optional`:** `pollEvent` devuelve un evento o nada, parecido a un tipo nullable de C#.
- **El bucle del juego:** eventos, después actualizar, después dibujar. Todo el juego va a crecer dentro de esa estructura.

### Ejercicios para cerrar la sesión

1. Cambia el color de fondo y la escala del caballero.
2. Mueve al caballero con las flechas (pista: `sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)` y `knight.move({x, y})`).
3. Haz que el movimiento no dependa de los FPS usando `sf::Clock` y el tiempo entre frames (delta time).

## Estructura

```
CMakeLists.txt   configuración de compilación; descarga SFML 3.1 solo
src/             código fuente (.cpp y después .hpp)
assets/          imágenes y sonidos; se copian junto al ejecutable al compilar
```

El caballero de `assets/knight.png` es un dibujo provisional de 16x16. Después lo cambiamos por una hoja de sprites con animaciones.
