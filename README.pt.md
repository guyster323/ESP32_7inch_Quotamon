<div align="center">

# Quotamon

**As cotas das suas assinaturas de IA, numa tela pequena.**

Codex · Cursor · Copilot · Claude · Grok<br>
Um monitor de 7 polegadas com companheiros em pixel e barras de restante

[![Build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml)
[![ESP32-S3](https://img.shields.io/badge/ESP32--S3-800%C3%97480-70e4bf?labelColor=111e2a)](firmware)
[![LVGL](https://img.shields.io/badge/LVGL-8.4-65bbff?labelColor=111e2a)](native)
[![BLE](https://img.shields.io/badge/Orca-BLE-bca3ff?labelColor=111e2a)](orca-integration)
[![License](https://img.shields.io/badge/License-MIT-91a6b8?labelColor=111e2a)](LICENSE)

<details>
<summary><strong>Português</strong> · 16</summary>

[English](README.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [हिन्दी](README.hi.md) · [Español](README.es.md) · [العربية](README.ar.md)<br>
[Français](README.fr.md) · [বাংলা](README.bn.md) · **Português** · [Bahasa Indonesia](README.id.md) · [اردو](README.ur.md) · [Русский](README.ru.md) · [Naijá](README.pcm.md) · [العربية المصرية](README.ar-EG.md)

</details>

[Abrir no idioma do navegador](https://cdn.jsdelivr.net/gh/guyster323/ESP32_7inch_Quotamon@main/assets/readme/language.html) · [Início rápido](#quick-start) · [Novidades](#whats-new) · [Mudanças](#changelog) · [Portátil](docs/PORTABLE_BRIDGE.md) · [Firmware](docs/UPLOAD.md) · [Arquitetura](docs/ARCHITECTURE.md)

<a href="assets/readme/pt/quotamon-demo.mp4">
  <img src="assets/readme/pt/quotamon-demo.gif" width="1000" alt="Quotamon · Português">
</a>

<sub><a href="assets/readme/pt/quotamon-demo.mp4">Abrir MP4</a> · <a href="assets/readme/pt/quotamon-display.png">Imagem estática</a></sub>

</div>

A imagem e o movimento usam o **código LVGL compartilhado com a placa**. Os números são exemplos. A moldura, o toque, o desligar e o acender são uma simulação, não uma foto do aparelho.

## Primeiro a visão geral; o detalhe, ao tocar

| Cinco contas de uma vez | Tempo até reiniciar | Saber se o dado é recente |
|---|---|---|
| Três contas Codex junto de Cursor e Copilot. Até 20 contas em páginas. | O plano de 5 horas e o semanal aparecem juntos. O Cursor partilha um reinício. | A atualização da tela e a hora da origem ficam separadas. |

| O personagem mostra o estado | Detalhe com um toque | Manter o Orca atual |
|---|---|---|
| Normal, atenção, crítico, esgotado, desligado e informação antiga. | Cada limite, a escolha de contas e os ajustes de tela. | Um aplicativo portátil do Windows envia os dados por BLE. |

## O que a tela mostra

[![Início em português](visuals/locales/lcd-pt-home.png)](visuals/locales/lcd-pt-home.png)

Na tela inicial do Codex e no painel web, `Reset Tickets n ea` mostra o total de tickets. Os dois que vencem primeiro aparecem como `Ticket1` e `Next`. Role a lista no LCD para conferir os dias, horas e minutos restantes de cada ticket. As barras `5H`, `W` e `M` mostram a fração de tempo restante para a redefinição de cinco horas, semanal ou mensal.

## Como se conecta

```mermaid
flowchart LR
    A["Orca existente"] --> B["Quotamon portátil"]
    B <-->|BLE| C["Tela de toque ESP32-S3"]
    D["Telefone emparelhado"] <-->|BLE| C
```

O ESP32 desenha e recebe o toque. Um PC próximo, com o Orca e a ponte portátil, envia os dados da assinatura. Não precisa de Wi-Fi nem de login na tela. O envio é a cada **60 segundos** e o batimento a cada **10 segundos**. Uma queda ou **35 segundos** sem tráfego válido apaga o que está na tela.

## Início rápido

1. **Prepare a placa.** O alvo é **Waveshare ESP32-S3-Touch-LCD-7 Rev1.2, 800×480**. [Firmware](docs/UPLOAD.md).
2. **Execute o aplicativo portátil.** Baixe `Quotamon-Portable-win-x64-preview` de uma [compilação do Windows](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml) bem-sucedida, extraia o ZIP inteiro e abra **Quotamon.exe**.
3. **Escolha as contas.** Abra o Orca e salve contas, apelidos, planos e ordem.
4. **Conecte por BLE.** Inicie o emparelhamento no aparelho, procure a tela no PC e aprove o mesmo número de 6 dígitos nos dois lados.

É preciso Windows 10 2004 ou mais recente / Windows 11, x64 e Bluetooth LE. Mantenha a pasta inteira. Se falhar antes do número, veja a [recuperação no Windows](docs/PORTABLE_BRIDGE.md).

## Idioma e desligamento programado

Na **tela inicial** da web portátil ou do ESP32, escolher um dos 16 idiomas salva na hora. Também dá para usar **Configurações → Idioma → Salvar**. **Configurações → Desligamento programado** apaga só a luz de fundo no horário local do PC. O BLE continua. Tocar a tela apagada acende por **5 minutos**. No ESP32, toque a hora e digite 4 números: `0730` é `07:30`. [Guia](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

## Controlar a tela com um telefone emparelhado

A placa emparelha **um PC e um telefone** separadamente. O PC envia o uso e a ligação autenticada do telefone indica presença. Na LCD, abra **Ligação BLE → Presença do telefone → Registrar telefone**, escolha Quotamon no Bluetooth do telefone e aprove o mesmo número.

- **60 segundos** depois de o telefone registrado desligar, a tela apaga e volta a acender na reconexão autenticada.
- O horário tem prioridade. Um toque acende 5 minutos no brilho salvo.
- Não usa outro aplicativo, varredura de anúncios, comparação de nomes nem Wi-Fi. O telefone não lê os dados das contas.
- A reconexão testada usa um HID de controle do consumidor, sem teclado, rato nem entrada automática.

## Os companheiros em pixel

Piscam, respiram e mudam o gesto conforme o restante e o estado da fonte. Várias contas do mesmo serviço movem-se em momentos diferentes.

| Serviço | Dados | Contas |
|---|---|---|
| Codex | Limites de 5 horas e semanais do Orca e o vencimento dos créditos | Padrão + contas administradas |
| Claude | Limites semanais e de modelos extra do Orca | Padrão + contas administradas |
| Cursor | Cursor Models · Other Models | Conta ativa |
| Grok | Grupos de uso fornecidos pelo Orca | Conta ativa |
| Copilot | SDK de cota da CLI do Copilot para Windows, no npm global ou no caminho do GitHub Copilot CLI | Conta CLI atual · experimental |

<a name="whats-new"></a>

## Novidades

### 2026-12-03 — Total de tickets, vencimentos e barras de redefinição

A tela inicial e o painel web mostram o total de tickets de redefinição do Codex e os dois vencimentos mais próximos. Abra o cartão Codex no LCD para rolar a lista completa. As barras 5H, W e M mostram o tempo até cada redefinição. As capturas, os GIFs e os MP4 foram atualizados nos 16 idiomas.

[Total de tickets, vencimentos e barras de redefinição](docs/UI_CONSISTENCY.md) · [MP4](assets/readme/pt/quotamon-demo.mp4) · [PNG](assets/readme/pt/quotamon-display.png)

<a name="changelog"></a>

## Mudanças

- **2026-12-03:** Foram publicados o total de tickets de redefinição do Codex, a lista de vencimentos com rolagem no LCD e as barras de redefinição. Os README, as capturas de tela, os GIFs e os MP4 foram atualizados nos 16 idiomas.
- **2026-11-18:** botões iniciais mais compactos e 16 idiomas salvos na primeira tela.
- **2026-11-17:** créditos do Codex, cor do plano e deteção da CLI do Copilot para Windows.
- **2026-10-20:** ligações autenticadas separadas do PC e do telefone.
- **2026-10-16:** cinco idiomas, desligamento diário e animação dos personagens.
- As entradas anteriores estão no [README em inglês](README.md#changelog).

## Desenvolvimento e documentação

| | |
|---|---|
| [Portable](docs/PORTABLE_BRIDGE.md) | [Architecture](docs/ARCHITECTURE.md) |
| [Firmware](docs/UPLOAD.md) | [BLE](docs/BLE_PROTOCOL.md) |

## Créditos

A arte em pixel e as barras de percentagem vêm do [F108pro Usage Monitor](https://github.com/guyster323/F108pro_Usage_monitor). O robô violeta do Copilot é uma ilustração nova deste projeto. Código: [MIT](LICENSE). Licenças de terceiros: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

