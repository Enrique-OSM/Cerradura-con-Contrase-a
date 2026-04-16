[cite_start]Aquí tienes el contenido completo para tu archivo **README.md**, estructurado profesionalmente y basado en la documentación técnica y el código de tu proyecto para el Laboratorio de Controladores y Microcontroladores[cite: 18, 114].

---

# Cerradura Electrónica con Teclado y Contraseña

## 📝 Descripción del Proyecto
[cite_start]Este proyecto consiste en un sistema de seguridad clásico automatizado que utiliza un microcontrolador **Arduino Uno R3** como unidad central de procesamiento[cite: 2, 37]. [cite_start]El sistema permite el control de acceso físico mediante la validación de un PIN ingresado a través de un teclado matricial 4x4[cite: 2, 38]. [cite_start]Si la clave es correcta, un servomotor libera el pestillo; de lo contrario, tras tres intentos fallidos, se activa una alarma sonora y visual persistente[cite: 4, 5].

## 📂 Estructura del Proyecto
* **`/src`**: Contiene el código fuente principal (`PIALabMicro.ino`) desarrollado en el ecosistema de Arduino.
* **`/docs`**: Incluye los diagramas técnicos y manuales de laboratorio.
    * [cite_start]`Diagrama_Pictórico.pdf`: Representación física del cableado en protoboard[cite: 34].
    * [cite_start]`Diagrama_Bloques.pdf`: Visión macroscópica de la jerarquía funcional[cite: 130].
    * [cite_start]`Diagrama_Esquemático.pdf`: Simbología técnica y conexiones lógicas[cite: 257].

## 🛠️ Resumen Técnico
El sistema destaca por su enfoque en la **resiliencia y seguridad preventiva**:
* [cite_start]**Persistencia de Datos**: Utiliza la **Memoria EEPROM** del ATmega328P para almacenar la clave maestra y el estado del sistema, garantizando que la configuración no se pierda ante interrupciones de energía[cite: 105, 205].
* [cite_start]**Accionamiento de Precisión**: Emplea señales de **Modulación por Ancho de Pulso (PWM)** para controlar un servomotor en un rango de $0^{\circ}$ a $180^{\circ}$ para el bloqueo físico[cite: 41, 89].
* [cite_start]**Seguridad Activa**: Implementa un contador interno de errores que dispara un protocolo de **alarma escalada** tras 3 fallos consecutivos, incrementando la intensidad sonora del buzzer[cite: 200, 221].

## 📊 Documentación Visual

### Diagrama de Bloques (Arquitectura)
[cite_start]El flujo de información se organiza en tres etapas: Entrada (Captura), Procesamiento (Validación) y Salida (Actuación/Feedback)[cite: 131].

```mermaid
graph LR
    subgraph Entradas
    K[Teclado Matricial 4x4]
    end
    subgraph Procesamiento
    A[Arduino UNO R3] <--> E[(Memoria EEPROM)]
    end
    subgraph Salidas
    A --> S[Servo Motor Pestillo]
    A --> L[Indicadores LED V/R]
    A --> B[Buzzer Alarma]
    end
```
[cite_start][cite: 145-184]

### Conexiones de Hardware (Pines)
| Componente | Pin Arduino | Función |
| :--- | :--- | :--- |
| Teclado 4x4 | D2 - D9 | [cite_start]Entrada de datos (Multiplexación) [cite: 38] |
| Servomotor | D10 | [cite_start]Actuador PWM (Pestillo) [cite: 40] |
| LED Verde | D11 | [cite_start]Feedback visual: Acceso Concedido [cite: 42] |
| LED Rojo | D12 | [cite_start]Feedback visual: Acceso Denegado [cite: 42] |
| Buzzer | A0 | [cite_start]Alerta sonora (Transductor piezoeléctrico) [cite: 44] |

## ⚙️ Requisitos e Instalación

### Requisitos de Hardware
* [cite_start]1 Arduino Uno R3[cite: 66].
* [cite_start]1 Teclado Matricial 4x4[cite: 69].
* [cite_start]1 Micro Servomotor[cite: 71].
* [cite_start]1 Buzzer Piezoeléctrico[cite: 64].
* [cite_start]2 LEDs (Rojo y Verde) y 3 Resistencias de 220 Ω[cite: 56, 58, 60].

### Guía de Instalación paso a paso
1.  **Entorno de Desarrollo**: Instala el [Arduino IDE](https://www.arduino.cc/en/software).
2.  **Librerías**: Desde el gestor de librerías, busca e instala `Keypad` de Mark Stanley y Alexander Brevig.
3.  [cite_start]**Montaje**: Realiza las conexiones siguiendo el **Diagrama Pictórico** proporcionado en los documentos, asegurando que las resistencias limiten la corriente de los LEDs para evitar daños[cite: 34, 47].
4.  **Carga**: Abre el archivo `.ino`, conecta tu Arduino vía USB y presiona "Subir".

## 🚀 Cómo usarlo
* [cite_start]**Ingreso de PIN**: Escribe tu contraseña y presiona la tecla `#` para validar[cite: 4].
* [cite_start]**Acceso Concedido**: El LED verde se enciende y el servomotor gira a $180^{\circ}$ para abrir[cite: 89, 215].
* **Acceso Denegado**: El LED rojo parpadea y suena el buzzer. [cite_start]Al 3er intento, la alarma será continua[cite: 5, 221].

## ❓ FAQ (Preguntas Frecuentes)

**¿Qué pasa si se desconecta la luz?**
La contraseña no se borra. [cite_start]Gracias al uso de la memoria **EEPROM**, el sistema recupera la clave maestra automáticamente al encenderse de nuevo[cite: 205].

**¿Puedo cambiar el tiempo que la puerta permanece abierta?**
Sí, modificando la variable de retardo (`delay`) en la sección de validación exitosa dentro del código fuente.

**¿Por qué se usan resistencias de 220 Ω?**
[cite_start]Actúan como limitadores de corriente para proteger los LEDs y el buzzer de quemaduras por exceso de flujo eléctrico desde los pines del Arduino[cite: 81].

---

[cite_start]**Desarrollado por:** Salazar Mares Enrique Oliband[cite: 27, 120].
[cite_start]**Institución:** Facultad de Ingeniería Mecánica y Eléctrica (FIME), UANL[cite: 14, 15].
