# Robot autónomo contra incendios

Robot móvil con Arduino que detecta fuego con sensores de llama, se orienta hacia él y lo apaga con una bomba de agua cuya manguera barre la zona movida por un servomotor. Incluye el modelo 3D del chasis diseñado en Tinkercad, el circuito simulado en Proteus, el informe del proyecto y la presentación.

![Robot contra incendios en 3D](capturas/robot-3d.png)

![Robot contra incendios, otra vista](capturas/robot-3d-2.png)

## Qué hace

- **Patrulla** buscando fuego cuando ningún sensor detecta llama: avanza despacio y gira periódicamente a un lado y a otro.
- **Detecta** el fuego con tres sensores de llama (izquierdo, central y derecho) y sabe de qué lado viene.
- **Se orienta y avanza** hacia el fuego, más rápido cuanto más claro es el frente.
- **Apaga** con la bomba de agua mientras el servo barre la manguera sobre la zona del sensor que detectó.
- **Se protege**: para los motores mientras bombea, limita el tiempo de bombeo por ciclo y se detiene del todo si el fuego persiste tras varios ciclos, para no quemar la bomba en seco.

## Componentes

- Arduino Uno
- 3 sensores de llama
- Driver de motores L293D
- 2 motores DC con ruedas
- Servomotor para la manguera
- Bomba de agua (en la simulación de Proteus se representa con un LED)
- Chasis diseñado en Tinkercad 3D: base roja, motores amarillos, sensores azules y depósito naranja

## Tabla de pines

| Pin | Conexión |
|---|---|
| D13 | Sensor de llama izquierdo |
| D12 | Sensor de llama central |
| D11 | Sensor de llama derecho |
| D5 | L293D IN1 (motor izquierdo) |
| D4 | L293D IN2 (motor izquierdo) |
| D3 | L293D IN3 (motor derecho) |
| D2 | L293D IN4 (motor derecho) |
| D9 | L293D ENA + ENB, velocidad por PWM (versión mejorada) |
| D10 | Servomotor de la manguera |
| D6 | Bomba de agua |

## Lógica

| Sensores | Acción |
|---|---|
| Ninguno | Patrulla: avance lento con giros periódicos |
| Central | Avanza rápido y apaga barriendo de 50° a 130° |
| Izquierdo | Gira a la izquierda y apaga barriendo de 40° a 80° |
| Derecho | Gira a la derecha y apaga barriendo de 100° a 140° |
| Izquierdo + derecho | Fuego amplio: avanza y barrido completo |

## Modelo 3D en Tinkercad

Diseño del chasis en Tinkercad 3D: https://www.tinkercad.com/things/eGcqvVtdx2Rrobotcontraincendiosbk

La exportación del modelo está en `tinkercad-3d/` (`tinker.obj` con sus colores en `obj.mtl`) y los renders en `capturas/`.

## Archivos

- `robot-mejorado.ino` — versión mejorada del programa
- `robotAutononomoContraIncendios.ino` — programa original
- `tinkercad-3d/` — modelo 3D exportado de Tinkercad y renders
- `capturas/` — renders del robot
- `circuito-proteus/` — circuito simulado en Proteus
- `INFORME_PROYECTO.pdf` — informe completo del proyecto
- `Guardian-del-Hogar.pptx` — presentación

## Mejoras de la versión nueva

1. **Patrulla** cuando no hay fuego, en vez de quedarse quieto.
2. **Velocidad por PWM** en el pin 9 conectado a ENA y ENB del L293D (hay que quitar el puente a 5 V de los enables): lento en patrulla, medio al girar, alto hacia el fuego.
3. **Bomba orientada** según el sensor que detecta, también en los laterales; antes solo actuaba con fuego al frente.
4. **Parada de seguridad**: motores parados al bombear, bombeo máximo de 4 segundos por ciclo y parada total tras 5 ciclos con fuego persistente.
5. **Comentarios y tabla de pines** claros, y patrulla con `millis()` sin bloqueos largos.

La sintaxis de `robot-mejorado.ino` está verificada; falta probarlo en el robot real o en simulación.

## Cómo simular

- **Proteus**: abrir el proyecto de `circuito-proteus/` y cargar el `.hex` compilado desde el IDE de Arduino. La bomba se simula con un LED porque Proteus no tiene ese componente.
- **Tinkercad**: el modelo 3D se puede ver y editar en el enlace de arriba; para simular el circuito, recrear el montaje en Tinkercad Circuits con los pines de la tabla y pegar el código de `robot-mejorado.ino`.
- **Arduino real**: subir `robot-mejorado.ino` con el IDE de Arduino, conectando ENA y ENB del L293D al pin 9 para el control de velocidad.
