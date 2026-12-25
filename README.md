# Semáforo Inteligente con Cruce Peatonal (ESP32)

[![Ver video del semáforo funcionando](https://img.youtube.com/vi/qlUlkAIfkg4/maxresdefault.jpg)](https://youtube.com/shorts/qlUlkAIfkg4)

Sistema de control de tráfico vehicular y peatonal desarrollado en **ESP32** con **C++ (Arduino Framework)**. El proyecto implementa una máquina de estados no bloqueante con transiciones suaves de iluminación (PWM), señalización sonora y animaciones en una pantalla **OLED SSD1306**.

## Características principales

* **Máquina de estados finitos (`enum Estado`):** Gestión ordenada de los ciclos `Reposo`, `Primerpulso`, `Autoamarillo`, `Peatonverde` y `Peatonparpadea`.
* **Temporización no bloqueante (`millis()`):** Ejecución concurrente de los estados, el parpadeo, el buzzer y las transiciones de luz sin congelar el microcontrolador con `delay()`.
* **Atenuación suave de LEDs (PWM):** Función dedicada (`actualizarbrillo`) que interpola gradualmente el brillo de los 5 LEDs mediante `analogWrite()`.
* **Interfaz visual en OLED:** Dibujo de íconos vectoriales personalizados (peatón detenido y caminando) junto con mensajes dinámicos (*"Espere"* / *"Cruce"*).
* **Accesibilidad sonora:** Buzzer piezoeléctrico con tonos diferenciados para confirmar la pulsación del peatón (1000 Hz) y advertir el fin del cruce durante el parpadeo (2000 Hz).

## Componentes y conexión (Pinout)

<img width="887" height="696" alt="image" src="https://github.com/user-attachments/assets/7b77d6d3-c23a-4755-83e9-988aeb97d322" />


| Componente | Pin ESP32 | Descripción |
| :--- | :---: | :--- |
| LED Rojo (Auto) | `GPIO 23` | Luz de detención vehicular |
| LED Amarillo (Auto) | `GPIO 5` | Luz de precaución vehicular |
| LED Verde (Auto) | `GPIO 18` | Luz de paso vehicular |
| LED Rojo (Peatón) | `GPIO 33` | Indicador de espera peatonal |
| LED Verde (Peatón) | `GPIO 32` | Indicador de cruce peatonal |
| Pulsador Peatonal | `GPIO 13` | Entrada con resistencia `INPUT_PULLDOWN` |
| Buzzer | `GPIO 25` | Salida de tono acústico |
| Pantalla OLED (I2C) | `SDA/SCL` (`0x3C`) | SSD1306 128×64 px |

## Librerías utilizadas

* `Adafruit_GFX`
* `Adafruit_SSD1306`
* `Wire` (incluida en el core de ESP32)

## Cómo compilar y ejecutar

1. Clona este repositorio.
2. Abre el proyecto en **VS Code** con **PlatformIO** (o en el simulador **Wokwi**).
3. Instala las dependencias `Adafruit GFX Library` y `Adafruit SSD1306`.
4. Sube el firmware a tu placa **ESP32** o inicia la simulación.
