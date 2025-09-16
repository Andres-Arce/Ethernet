# Reporte / README de la Actividad VI.1 – Fundamentos y aplicación del módulo ENC28J60

> **Universidad:** Universidad de Colima
> **Plantel:** Facultad de Telemática
> **Carrera:** Ingeniería en Tecnologías de Internet
> **Materia:** Entornos Inteligentes y Tecnologías Disruptivas
> **Academia:** Redes
> **Semestre:** Séptimo
> **Docente(s):** Castellanos Berján Esli; Jaramillo Velasco Ricardo
> **Nombre de la Actividad:** Fundamentos y aplicación del módulo **ENC28J60**
> **Folio de Actividad:** 6.1
> **Tiempo estimado:** 30 min (preparación); 90–120 min (práctica completa recomendada)
> **Realización:** (x) Equipo

---

## 1. Objetivo general

Diseñar y documentar un prototipo Ethernet basado en **ENC28J60 + ESP32** que exponga un **servidor web embebido** para controlar un LED y registrar eventos, dejando una guía profesional (README) que cualquier persona pueda reproducir.

---

## 2. Objetivos específicos

1. Integrar el módulo **ENC28J60** con un **ESP32** usando la interfaz **SPI**.
2. Configurar **red IPv4** (DHCP o IP estática) y verificar conectividad con **ping**.
3. Desplegar un **servidor HTTP** minimalista para **encender/apagar un LED** desde un navegador.
4. Documentar **conexiones de hardware**, dependencias de software y parámetros técnicos clave.
5. Establecer un **formato JSON** para telemetría/comandos y registrar eventos de prueba.
6. Identificar **riesgos de seguridad/privacidad** y proponer **medidas de mitigación**.
7. Elaborar una **sección de troubleshooting** con fallas típicas y su diagnóstico.

---

## 3. Competencias

* Integración HW/SW de interfaces de comunicación (SPI/Ethernet).
* Configuración de redes locales (DHCP, estática, ARP, ping, HTTP).
* Programación embebida con Arduino/ESP-IDF y librerías de red.
* Elaboración de documentación técnica reproducible y orientada a terceros.
* Evaluación de riesgos y aplicación de **buenas prácticas de seguridad**.

---

## 4. Tabla de contenidos

* [1. Objetivo general](#1-objetivo-general)
* [2. Objetivos específicos](#2-objetivos-específicos)
* [3. Competencias](#3-competencias)
* [4. Tabla de contenidos](#4-tabla-de-contenidos)
* [5. Descripción](#5-descripción)
* [6. Requisitos](#6-requisitos)

  * [6.1 Hardware](#61-hardware)
  * [6.2 Software y bibliotecas](#62-software-y-bibliotecas)
  * [6.3 Conocimientos previos](#63-conocimientos-previos)
* [7. Instalación y configuración](#7-instalación-y-configuración)
* [8. Conexiones de hardware](#8-conexiones-de-hardware)
* [9. Parámetros técnicos del ENC28J60](#9-parámetros-técnicos-del-enc28j60)
* [10. Uso y ejemplos de código (guía)](#10-uso-y-ejemplos-de-código-guía)
* [11. Resultados de prueba](#11-resultados-de-prueba)
* [12. Consideraciones éticas y de seguridad](#12-consideraciones-éticas-y-de-seguridad)
* [13. Solución de problemas (troubleshooting)](#13-solución-de-problemas-troubleshooting)
* [14. Contribuciones](#14-contribuciones)
* [15. Referencias](#15-referencias)
* [16. Formato de mensaje JSON (telemetría/comandos)](#16-formato-de-mensaje-json-telemetríacomandos)

---

## 5. Descripción

Esta práctica guía la conexión del **ENC28J60**, un controlador Ethernet 10BASE‑T con interfaz **SPI**, a una **placa ESP32** para exponer un **servidor HTTP** que controle un LED. Se cubre desde la instalación de librerías hasta la validación de red (ping y navegador), junto con aspectos profesionales como **documentación, seguridad y control de cambios**. Es aplicable a entornos inteligentes donde se necesite **conectividad Ethernet de bajo costo** y **control local confiable** (p. ej., domótica, tableros industriales o laboratorios).

---

## 6. Requisitos

### 6.1 Hardware

* 1× **Módulo ENC28J60** con jack RJ‑45 (p. ej., HR911105A).
* 1× **ESP32 DevKit** (recomendado: ESP32‑WROOM‑32).
* 1× **Router/Switch** (p. ej., TP‑Link TL‑WA801N en modo AP/switch) y **cable Ethernet**.
* Cables Dupont macho‑hembra.
* **Alimentación 3.3 V** estable (desde el ESP32 o fuente externa, verificar capacidad de corriente ≥ 200 mA).
* LED + resistencia 220–330 Ω (si no se usa LED integrado).

### 6.2 Software y bibliotecas

* **Arduino IDE 2.x** (o PlatformIO).
* **ESP32 board support** (Administrador de tarjetas > Espressif Systems).
* Librería **UIPEthernet** (compatible ENC28J60).
* Utilidades: **ping**, navegador web, **Wireshark** (opcional) para observar ARP/HTTP.

### 6.3 Conocimientos previos

* Modelo **OSI/802.3**, conceptos **MAC/IP/ARP/DHCP/HTTP**.
* Manejo básico de **SPI** y **GPIO** en ESP32.
* Flujo de trabajo Arduino (compilar, subir, monitor serie).

---

## 7. Instalación y configuración

1. **Preparar IDE**: Instala soporte ESP32. Reinicia el IDE.
2. **Instalar librerías**: Añade **UIPEthernet** desde el Gestor de Librerías.
3. **Crear proyecto**: Abre un sketch `enc28_webserver/`.
4. **Definir pines SPI (VSPI por defecto)** en ESP32: `SCK=18`, `MISO=19`, `MOSI=23`, `CS(SS)=5`, `INT=4`.
5. **Red**: Conecta ENC28J60 al router/switch mediante **cable RJ‑45**.
6. **Alimentación**: Alimenta el ENC28J60 con **3.3 V** (no 5 V).
7. **Config IP**: Usa **DHCP** o configura **IP estática** (p. ej., `192.168.1.50/24`, gateway `192.168.1.1`).
8. **MAC**: Define una **MAC válida y única** (ejemplo de prefijo de laboratorio: `DE:AD:BE:EF:FE:xx`).
9. **Compilar y subir**: Verifica que el monitor serie muestre IP adquirida.
10. **Pruebas**: Desde una PC en la misma red, `ping <IP_ESP32>` y abre `http://<IP_ESP32>/`.

> **Tip**: si usas **HSPI** en lugar de VSPI, ajusta pines (HSPI: `SCK=14`, `MISO=12`, `MOSI=13`) y mantén `CS`/`INT` en GPIO libres (p. ej., 5 y 4).

---

## 8. Conexiones de hardware

| Señal del módulo | Pin en ESP32                                          | Función                                  |
| ---------------- | ----------------------------------------------------- | ---------------------------------------- |
| **VCC (3V3)**    | 3V3                                                   | Alimentación 3.3 V                       |
| **GND**          | GND                                                   | Tierra común                             |
| **SCK**          | GPIO **18** (VSPI SCK)                                | Reloj SPI                                |
| **SI / MOSI**    | GPIO **23** (VSPI MOSI)                               | Datos maestro→esclavo                    |
| **SO / MISO**    | GPIO **19** (VSPI MISO)                               | Datos esclavo→maestro                    |
| **CS / SS**      | GPIO **5**                                            | Selección de chip                        |
| **INT**          | GPIO **4**                                            | Interrupción (opcional pero recomendado) |
| **RST**          | (opcional a GPIO; si no, pull‑up)                     | Reset del ENC28J60                       |
| **LED control**  | GPIO **2** (LED integrado) o GPIO libre + resistencia | Salida digital para LED                  |

> Mantén cortos los cables SPI y evita 5 V en VCC del ENC28J60.

---

## 9. Parámetros técnicos del ENC28J60

| Parámetro         |                Valor típico | Unidad  |
| ----------------- | --------------------------: | :------ |
| Alimentación      |                         3.3 | V DC    |
| Consumo (TX/RX)   |                     120–180 | mA      |
| Interfaz          |  SPI (Mode 0/3), hasta \~10 | MHz     |
| Ethernet          | 10BASE‑T (half/full‑duplex) | 10 Mb/s |
| Buffer compartido |                           8 | KB      |
| MAC/PHY           |                  Integrados | —       |
| Temp. operación   |                   −40 a +85 | °C      |

> Consulta el datasheet para límites y notas eléctricas exactas.

---

## 10. Uso y ejemplos de código (guía)

**Sin pegar código aquí**, organiza el proyecto así:

```
enc28_webserver/
├─ src/
│  ├─ main.ino                # setup(): red + servidor; loop(): atender peticiones
│  ├─ network_config.h        # IP estática/DHCP, MAC, pines SPI, puertos
│  ├─ http_routes.h           # rutas HTTP: GET /, POST /led, GET /status
│  └─ json_utils.h            # serialización JSON de eventos
└─ docs/
   └─ evidencias/             # fotos, capturas, pcap
```

**Buenas prácticas de comentarios:**

* Encabeza cada archivo con **propósito** y **dependencias**.
* En `setup()`: comenta **orden de inicialización** (SPI → ENC → red → servidor).
* En control de LED: comenta **endpoints** y **códigos de estado** (200/400/500).
* En JSON: documenta **esquema** y **tipos** (ver sección 16).

**Pruebas sugeridas:**

* **Ping**; abrir `http://IP/` → botón **ON/OFF**.
* Peticiones `GET /status` y `POST /led {"state":true}` con `curl` o Postman.
* Registrar cada acción en **monitor serie** y (opcional) archivo `.pcap` de Wireshark.

---

## 11. Resultados de prueba

Incluye en `docs/evidencias/`:

* Foto del armado (ESP32 ↔ ENC28J60 ↔ router/switch).
* Captura de **monitor serie** mostrando IP/MAC.
* **Ping** exitoso desde PC (screenshot).
* Navegador mostrando la **página de control** del LED.
* (Opcional) Traza **Wireshark** con ARP → TCP SYN → HTTP 200.

**Checklist de validación:**

* [ ] La IP es alcanzable desde la misma subred.
* [ ] El LED responde a **ON/OFF** en <200 ms.
* [ ] El endpoint `/status` devuelve JSON válido.

---

## 12. Consideraciones éticas y de seguridad

* **Privacidad**: no recolectes datos personales; minimiza telemetría; anonimiza `device_id`.
* **Red**: coloca el prototipo en **VLAN/lab**; evita exponerlo a Internet.
* **Credenciales/API keys**: no las hardcodees; usa `network_config.h.example` + `.gitignore`.
* **Superficie de ataque**: limita endpoints; valida **entrada** (JSON esquema) y usa **códigos HTTP** claros.
* **Disponibilidad**: maneja timeouts, reintentos y `watchdog`.
* **Integridad**: checksum/firmware hashes; control de versión.
* **Seguridad física**: evita cortos; respeta niveles **3.3 V**; disipación y aislamiento básico.

---

## 13. Solución de problemas (troubleshooting)

| Síntoma                          | Causas probables                      | Cómo diagnosticar                     | Solución                                      |
| -------------------------------- | ------------------------------------- | ------------------------------------- | --------------------------------------------- |
| Sin **link** (LED RJ‑45 apagado) | Cable/puerto malo; sin alimentación   | Probar otro cable/puerto; medir 3.3 V | Cambiar cable/puerto; estabilizar 3.3 V       |
| No obtiene **IP (DHCP)**         | Servidor DHCP fuera; MAC inválida     | `arp -a`; monitor serie               | Configurar **IP estática** o corregir MAC     |
| **Ping** falla                   | Subred distinta; firewall PC          | `ipconfig/ifconfig`                   | Alinear subred; permitir ICMP                 |
| HTTP no abre                     | Puerto distinto; servidor no iniciado | `netstat`/logs                        | Fijar puerto (80); revisar `begin()`/handlers |
| LED no responde                  | GPIO mal mapeado                      | Probar LED en otro pin                | Corregir pin en código y cableado             |
| Reset aleatorio                  | Caída de tensión (brown‑out)          | Medir VCC bajo carga                  | Fuente 3.3 V ≥ 200 mA; cables cortos          |
| Ruido SPI                        | Cables largos                         | Osciloscopio o prueba A/B             | Acortar cables; bajar frecuencia SPI          |

---

## 14. Contribuciones

1. **Fork** del repositorio.
2. Crea rama: `feat/…`, `fix/…`, `docs/…`.
3. Commits siguiendo **Conventional Commits**.
4. **PR** con descripción, evidencias y checklist de pruebas.
5. Revisión por pares; squash & merge.

---

## 15. Referencias

* Microchip Technology Inc. (2009). *ENC28J60 Data Sheet (DS39625)*. Microchip Technology Inc.
* Espressif Systems Co., Ltd. (2020). *ESP32 Technical Reference Manual*. Espressif Systems.
* Tretkowski, N. (2017). *UIPEthernet: ENC28J60 Ethernet Library for Arduino*. GitHub.
* Banks, A., & Gupta, R. (2015). *MQTT Version 3.1.1 (OASIS Standard)*. OASIS.
* IEEE Standards Association. (2018). *IEEE Std 802.3‑2018: IEEE Standard for Ethernet*. IEEE.
* Tanenbaum, A. S., & Wetherall, D. J. (2013). *Computer Networks* (5th ed.). Pearson.
* McRoberts, M. (2018). *Practical Internet of Things with ESP32 and Arduino*. Packt.
* Campos, M. A. (2016). *Cableado estructurado y redes locales* (2ª ed.). McGraw‑Hill.
* Hilderman, R. (2017). Embedded architectural patterns: State machines in action. *Embedded Systems Programming, 30*(5), 24–33.
* Stallings, W. (2013). *Data and Computer Communications* (10th ed.). Prentice Hall.

> Ajusta el estilo (APA/IEEE) según lineamientos de tu curso si se requiere estricta uniformidad.

---

## 16. Formato de mensaje JSON (telemetría/comandos)

### 16.1 Telemetría de eventos

```json
{
  "device_id": "enc28-esp32-01",
  "ts": "2025-09-16T17:30:45Z",
  "event": "led_toggle",
  "state": true,
  "ip": "192.168.1.50",
  "mac": "DE:AD:BE:EF:FE:01",
  "fw": "v1.0.0"
}
```

**Validación**: `device_id` (string), `ts` (ISO‑8601), `event` (enum), `state` (bool), `ip`/`mac` (string), `fw` (semver).

### 16.2 Comandos HTTP/JSON

* **POST** `/led`
  **Body**:

  ```json
  { "state": true }
  ```

  **Respuestas**:
  `200 OK` → `{ "ok": true, "state": true }`
  `400 Bad Request` → `{ "ok": false, "error": "schema" }`

> Mantén el **principio de minimización** de datos y evita incluir identificadores personales.
