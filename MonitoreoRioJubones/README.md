#  JUBONES ALERT
### Sistema de monitoreo y alerta temprana del río Jubones

**JUBONES ALERT** es un proyecto académico basado en tecnología IoT que busca monitorear las condiciones del río Jubones mediante sensores conectados a un microcontrolador ESP32. Su propósito es recopilar información, identificar posibles situaciones de riesgo y facilitar la visualización de los datos mediante una plataforma web conectada a Firebase.

---

## Objetivo del proyecto

Desarrollar un sistema de monitoreo que permita observar variables relacionadas con el estado del río, implementar alertas automáticas y representar su funcionamiento mediante una maqueta tecnológica.

##  Componentes electrónicos

- ESP32: microcontrolador principal.
- Sensores ultrasónicos HC-SR04: medición del nivel del río y del tanque de la bomba.
- Sensor DS18B20: medición de temperatura del agua.
- Sensor de turbidez: detección de cambios en la claridad del agua.
- Sensor LDR: detección de iluminación ambiental para el control automático de luces.
- LEDs indicadores: representación de estados del sistema.
- Buzzer: señalización sonora.
- Servomotor: control de la compuerta.
- Módulo relé: activación de la bomba y del sistema de iluminación.
- Sistema de iluminación solar: representación del alumbrado automático.

**Nota:** En la simulación de Wokwi, la lectura de turbidez se representa mediante una entrada analógica simulada.

## Funcionamiento del sistema

1. Los sensores recopilan información del entorno.
2. El ESP32 procesa las lecturas recibidas.
3. El sistema clasifica el nivel del río y determina sus estados.
4. Los LEDs y el buzzer representan las condiciones detectadas.
5. El servomotor controla la compuerta según el estado del río.
6. El sistema controla la bomba según el nivel del tanque.
7. El sensor LDR permite controlar automáticamente la iluminación según las condiciones de luz.
8. Los datos se envían a Firebase Realtime Database.
9. La página web permite visualizar la información del sistema.

##  Tecnologías utilizadas

| Tecnología | Aplicación |
|---|---|
| C++ / Arduino | Programación del ESP32 |
| Java | Implementación del algoritmo |
| PSeInt | Diseño del pseudocódigo |
| Wokwi | Simulación electrónica |
| Firebase Realtime Database | Almacenamiento de datos |
| HTML, CSS y JavaScript | Desarrollo de la página web |
| Git y GitHub | Control de versiones y alojamiento del código |

##  Estructura del repositorio

```text
JUBONES-ALERT/
│
├── Electronica/
│   └── Jubones-Alert.ino
│
└── MonitoreoRioJubones/
    ├── Java/
    │   └── Main.java
    │
    └── Pseint/
        └── Jubones.psc
```

## Plataforma web

Página oficial del proyecto:

https://monitoreoriojubones.web.app/

## Base de datos

El proyecto utiliza Firebase Realtime Database para almacenar las mediciones y estados del sistema, permitiendo su consulta desde la plataforma web.

##  Simulación

La simulación electrónica se desarrolla en Wokwi para comprobar el funcionamiento del ESP32, los sensores, actuadores y mecanismos de alerta.

##  Equipo de trabajo

- María Celeste Díaz Guartatanga
- Cristopher Raúl Ramírez Alcivar
- Winston Joel Espinoza Zari
- Ashlly Yamilexy Torres Parra
- Keneth Renato García Herrera
- Ayrton Jimmy Rodríguez Bravo
- Dereck Jahir Vivero Solorzano
- Jean Sebastián Rey Hidalgo

## Evidencias del proyecto

En esta sección se incorporarán fotografías de la elaboración de la maqueta, montaje electrónico, componentes, pruebas y simulaciones.

## Estado del proyecto

**En desarrollo.**

Proyecto académico orientado al monitoreo del río Jubones y la implementación de un sistema de alerta temprana.

---

**JUBONES ALERT — Tecnología para la prevención y el monitoreo ambiental.**