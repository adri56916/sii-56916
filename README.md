# Práctica de Sistemas Informáticos Industriales
Archivo que guarda el código de programación del juego "Tenis" para las prácticas del laboratorio de Sistemas Informáticos Industriales.

Práctica 1 - 08/10/2026: 
Introducción y familiarización con Github y la consola de Linux.
Aprendizaje de comandos básicos para la navegación y programación dentro de la consola Linux.

Práctica 2 - 22/10/2026:
Hemos actualizado el juego "Tenis" añadiendo un sistema de puntos para los dos jugadores, y la regla de que si uno de ellos llega a tres puntos, se acaba la partida.
Además, hemos trabajado con las ramas "Branch" y copiado un archivo "logger.cpp" de una carpeta a otra.

Práctica 3 - 4/11/2026:
Hemos implementado la memoria compartida, y copiado el archivo "bot" desde el directorio "external" al directorio "src" para modificarlo, y conseguir que uno de los jugadores mueva su posición de manera automática, según la posición actual de la esfera.

Práctica 4 - 26/11/2026:
Hemos separado el juego en "servidor" (comunicado con el "logger") y "cliente" (comunicado con el "bot") enlazados con tuberías FIFO para enviar coordenadas y teclas. También empleamos un hilo (pthread) para recibir los comandos de forma concurrente, sin bloquear el juego.

Práctica 5 - 10/12/2026:
Hemos implementado la versión distribuida del juego de tenis sustituyendo las tuberías entre cliente y servidor por comunicación mediante sockets POSIX (a través de la clase `Socket`), permitiendo la ejecución tanto en local (`127.0.0.1`) como en red. Además, el servidor se ha adaptado a un modelo concurrente con hilos (`pthread`) para gestionar múltiples clientes simultáneos, y controlar ambas raquetas de forma independiente.
