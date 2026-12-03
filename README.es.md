<div align="center">

# Quotamon

**Las cuotas de tus suscripciones de IA, en una pantalla pequeña.**

Codex · Cursor · Copilot · Claude · Grok<br>
Un monitor de 7 pulgadas con compañeros píxel y barras de restante

[![Build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml)
[![ESP32-S3](https://img.shields.io/badge/ESP32--S3-800%C3%97480-70e4bf?labelColor=111e2a)](firmware)
[![LVGL](https://img.shields.io/badge/LVGL-8.4-65bbff?labelColor=111e2a)](native)
[![BLE](https://img.shields.io/badge/Orca-BLE-bca3ff?labelColor=111e2a)](orca-integration)
[![License](https://img.shields.io/badge/License-MIT-91a6b8?labelColor=111e2a)](LICENSE)

<details>
<summary><strong>Español</strong> · 16</summary>

[English](README.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [हिन्दी](README.hi.md) · **Español** · [العربية](README.ar.md)<br>
[Français](README.fr.md) · [বাংলা](README.bn.md) · [Português](README.pt.md) · [Bahasa Indonesia](README.id.md) · [اردو](README.ur.md) · [Русский](README.ru.md) · [Naijá](README.pcm.md) · [العربية المصرية](README.ar-EG.md)

</details>

[Abrir en el idioma del navegador](https://cdn.jsdelivr.net/gh/guyster323/ESP32_7inch_Quotamon@main/assets/readme/language.html) · [Inicio rápido](#quick-start) · [Novedades](#whats-new) · [Cambios](#changelog) · [Portable](docs/PORTABLE_BRIDGE.md) · [Firmware](docs/UPLOAD.md) · [Arquitectura](docs/ARCHITECTURE.md)

<a href="assets/readme/es/quotamon-demo.mp4">
  <img src="assets/readme/es/quotamon-demo.gif" width="1000" alt="Quotamon · Español">
</a>

<sub><a href="assets/readme/es/quotamon-demo.mp4">Abrir MP4</a> · <a href="assets/readme/es/quotamon-display.png">Imagen fija</a></sub>

</div>

La imagen y el movimiento usan el **código LVGL compartido con la placa**. Las cifras son ejemplos. El marco, el toque, el apagado y el encendido son una simulación, no una foto del aparato.

## Primero la vista general; el detalle, al tocar

| Cinco cuentas a la vez | Tiempo hasta el reinicio | Saber si el dato es reciente |
|---|---|---|
| Tres cuentas de Codex junto a Cursor y Copilot. Hasta 20 cuentas por páginas. | El plan de 5 horas y el semanal se ven juntos. Cursor comparte un reinicio. | La actualización de la pantalla y la hora de origen van por separado. |

| El personaje indica el estado | Detalle con un toque | Conserva tu Orca |
|---|---|---|
| Normal, precaución, crítico, agotado, sin conexión e información antigua. | Cada límite, la elección de cuentas y los ajustes de pantalla. | Una app portátil de Windows envía los datos por BLE. Incluye Node y .NET. |

## Lo que se lee en la pantalla

[![Inicio en español](visuals/locales/lcd-es-home.png)](visuals/locales/lcd-es-home.png)

En el inicio de Codex y en el panel web, `Reset Tickets n ea` muestra el total. Debajo aparecen los dos tickets que caducan antes, `Ticket1` y `Next`. En el LCD puedes recorrer la lista completa con los días, horas y minutos restantes. Las barras `5H`, `W` y `M` indican cuánto falta para el reinicio de cinco horas, semanal o mensual.

## Cómo se conecta

```mermaid
flowchart LR
    A["Orca existente"] --> B["Quotamon portátil"]
    B <-->|BLE| C["Pantalla táctil ESP32-S3"]
    D["Teléfono emparejado"] <-->|BLE| C
```

El ESP32 dibuja y recibe el toque. Un PC cercano con Orca y el puente portátil envía los datos de suscripción. No hace falta Wi-Fi ni iniciar sesión en la pantalla. El envío es cada **60 segundos** y el latido cada **10 segundos**. Si se corta o pasan **35 segundos** sin tráfico válido, se borra lo mostrado.

## Inicio rápido

1. **Prepara la placa.** El objetivo es **Waveshare ESP32-S3-Touch-LCD-7 Rev1.2, 800×480**. [Firmware](docs/UPLOAD.md).
2. **Ejecuta la app portátil.** Descarga `Quotamon-Portable-win-x64-preview` de una [compilación de Windows](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml) correcta, descomprime todo el ZIP y abre **Quotamon.exe**.
3. **Elige las cuentas.** Abre tu Orca y guarda cuentas, alias, planes y orden.
4. **Conecta por BLE.** Inicia el emparejamiento en el aparato, busca la pantalla en el PC y aprueba el mismo número de 6 cifras en ambos lados.

Hace falta Windows 10 2004 o posterior / Windows 11, x64 y Bluetooth LE. Conserva la carpeta completa. Si falla antes del número, consulta la [recuperación de Windows](docs/PORTABLE_BRIDGE.md).

## Idioma y apagado programado

En la **pantalla inicial** de la web portátil o del ESP32, elegir uno de los 16 idiomas lo guarda al momento. También vale **Ajustes → Idioma → Guardar**. **Ajustes → Apagado programado** apaga solo la retroiluminación según la hora local del PC. BLE sigue recibiendo. Tocar la pantalla apagada la enciende **5 minutos**. En el ESP32 se toca la hora y se escriben 4 cifras: `0730` es `07:30`. [Guía](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

## Control de pantalla con un teléfono emparejado

La placa empareja **un PC y un teléfono** por separado. El PC envía el uso y la conexión autenticada del teléfono indica si estás cerca. En la LCD abre **Conexión BLE → Presencia del teléfono → Registrar teléfono**, elige Quotamon en el Bluetooth del teléfono y aprueba el mismo número.

- A los **60 segundos** de desconectarse el teléfono registrado, la pantalla se apaga y vuelve a encenderse con la reconexión autenticada.
- El horario tiene prioridad. Un toque enciende 5 minutos con el brillo guardado.
- No usa otra app, escaneo de anuncios, coincidencia de nombres ni Wi-Fi. El teléfono no lee los datos de las cuentas.
- La reconexión probada usa un HID de control de consumidor, sin teclado, ratón ni entradas automáticas.

## Los compañeros píxel

Parpadean, respiran y cambian el gesto según el restante y el estado de la fuente. Varias cuentas del mismo servicio se mueven en momentos distintos.

| Servicio | Datos | Cuentas |
|---|---|---|
| Codex | Límites de 5 horas y semanales de Orca, y el vencimiento de los créditos de reinicio | Predeterminada + administradas |
| Claude | Límites semanales y de modelos extra de Orca | Predeterminada + administradas |
| Cursor | Cursor Models · Other Models | Cuenta activa |
| Grok | Grupos de uso que entrega Orca | Cuenta activa |
| Copilot | SDK de cuota de la CLI de Copilot para Windows, en npm global o en la ruta de GitHub Copilot CLI | Cuenta CLI actual · experimental |

<a name="whats-new"></a>

## Novedades

### 2026-12-03 — Total de tickets, caducidades y barras de reinicio

La pantalla de inicio y el panel web muestran el total de tickets de reinicio de Codex y los dos que caducan primero. Toca la tarjeta de Codex en el LCD para recorrer toda la lista. Las barras 5H, W y M indican cuánto falta para cada reinicio. Las capturas, GIF y MP4 se han actualizado en los 16 idiomas.

[Total de tickets, caducidades y barras de reinicio](docs/UI_CONSISTENCY.md) · [MP4](assets/readme/es/quotamon-demo.mp4) · [PNG](assets/readme/es/quotamon-display.png)

<a name="changelog"></a>

## Cambios

- **2026-12-03:** Se publicaron el total de tickets de reinicio de Codex, la lista desplazable de caducidades en el LCD y las barras del plan. Se actualizaron los README, las capturas, los GIF y los MP4 en los 16 idiomas.
- **2026-11-18:** Botones del inicio más compactos y 16 idiomas guardados desde la primera pantalla.
- **2026-11-17:** Créditos de reinicio de Codex, color del plan y detección de la CLI de Copilot para Windows.
- **2026-10-20:** Conexiones autenticadas separadas de PC y teléfono para controlar la pantalla.
- **2026-10-16:** Cinco idiomas, apagado diario y animación de los personajes.
- Los cambios anteriores están en el [README en inglés](README.md#changelog).

## Desarrollo y documentación

| | |
|---|---|
| [Portable](docs/PORTABLE_BRIDGE.md) | [Architecture](docs/ARCHITECTURE.md) |
| [Firmware](docs/UPLOAD.md) | [BLE](docs/BLE_PROTOCOL.md) |

## Créditos

El pixel art y las barras de porcentaje parten de [F108pro Usage Monitor](https://github.com/guyster323/F108pro_Usage_monitor). El robot violeta de Copilot es una ilustración nueva de este proyecto. Código: [MIT](LICENSE). Avisos de terceros: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

