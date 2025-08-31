

# 🐍 Juego de la Viborita (Versión Alfa)

## 📌 Descripción

Este proyecto es una implementación en **C** del clásico juego de la viborita (Snake).
El jugador controla una serpiente que debe comer frutas para crecer, evitando chocar contra los bordes o contra sí misma.
Incluye sistema de puntajes, menú interactivo y sonidos simples.

---

## 📂 Estructuras de datos utilizadas

* **Viborita**: representa la serpiente como un arreglo de segmentos. Cada segmento guarda su posición, dirección de movimiento y un carácter para dibujarse en pantalla.
* **Fruta**: almacena únicamente las coordenadas donde aparece la fruta.
* **Mapa**: se utiliza una matriz bidimensional que contiene los bordes, el espacio vacío, la serpiente y la fruta.
* **Lista enlazada**: se emplea en la construcción del menú principal, donde cada nodo contiene una opción (reiniciar, ver ranking, salir).

---

## 🎮 Funcionamiento del juego

1. **Inicio**

   * Se configura la consola ocultando el cursor y mostrando un título con instrucciones.
   * Se inicializa la serpiente con tres segmentos y se genera una fruta en una posición aleatoria dentro del tablero.

2. **Bucle principal**

   * Se detectan las teclas presionadas para cambiar la dirección de la serpiente (flechas del teclado).
   * La cabeza avanza en la dirección actual y el cuerpo sigue la trayectoria de la cabeza.
   * Se verifican las condiciones de pérdida: chocar contra los bordes o contra sí misma.
   * Si la serpiente come la fruta, aumenta su tamaño y se incrementa el puntaje.
   * En cada iteración se actualiza la pantalla mostrando el tablero con la serpiente y la fruta.

3. **Fin del juego**

   * Se reproducen sonidos que indican derrota.
   * Aparece en pantalla un mensaje de “Game Over” en formato ASCII.
   * Se da la opción de guardar el puntaje en un archivo de texto llamado “ranking-vibora.txt”.
   * Finalmente, se abre el menú para reiniciar, ver el ranking o salir del juego.

---

## 🎨 Detalles importantes

* Se utilizan colores en la consola mediante secuencias ANSI.
* El juego incluye efectos de sonido al iniciar y al perder, usando funciones propias de Windows.
* Los puntajes se almacenan en un archivo de texto plano, lo que permite consultar un ranking.
* El tablero tiene un tamaño fijo de 60 columnas por 28 filas, definido con macros.

---

## ⚠️ Limitaciones actuales

* Solo funciona en sistemas Windows, ya que depende de bibliotecas como conio.h y windows.h.
* El tamaño máximo de la serpiente está limitado a 100 segmentos.
* La velocidad del juego es fija y no aumenta con el progreso.

---

## 🚀 Posibles mejoras

* Incrementar la dificultad aumentando la velocidad a medida que crece la serpiente.
* Utilizar estructuras dinámicas (listas enlazadas) para el cuerpo de la serpiente en lugar de un arreglo fijo.
* Hacer el juego multiplataforma usando librerías como ncurses.
* Mejorar el menú con más opciones y diseño interactivo.

