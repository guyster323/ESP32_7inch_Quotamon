<div align="center">

# Quotamon

**Vos quotas d’abonnement IA, sur un petit écran.**

Codex · Cursor · Copilot · Claude · Grok<br>
Un moniteur 7 pouces avec des compagnons pixel et des barres de reste

[![Build](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml)
[![ESP32-S3](https://img.shields.io/badge/ESP32--S3-800%C3%97480-70e4bf?labelColor=111e2a)](firmware)
[![LVGL](https://img.shields.io/badge/LVGL-8.4-65bbff?labelColor=111e2a)](native)
[![BLE](https://img.shields.io/badge/Orca-BLE-bca3ff?labelColor=111e2a)](orca-integration)
[![License](https://img.shields.io/badge/License-MIT-91a6b8?labelColor=111e2a)](LICENSE)

<details>
<summary><strong>Français</strong> · 16</summary>

[English](README.md) · [한국어](README.ko.md) · [简体中文](README.zh-CN.md) · [日本語](README.ja.md) · [Deutsch](README.de.md) · [हिन्दी](README.hi.md) · [Español](README.es.md) · [العربية](README.ar.md)<br>
**Français** · [বাংলা](README.bn.md) · [Português](README.pt.md) · [Bahasa Indonesia](README.id.md) · [اردو](README.ur.md) · [Русский](README.ru.md) · [Naijá](README.pcm.md) · [العربية المصرية](README.ar-EG.md)

</details>

[Ouvrir dans la langue du navigateur](https://cdn.jsdelivr.net/gh/guyster323/ESP32_7inch_Quotamon@main/assets/readme/language.html) · [Démarrage](#quick-start) · [Nouveautés](#whats-new) · [Historique](#changelog) · [Portable](docs/PORTABLE_BRIDGE.md) · [Micrologiciel](docs/UPLOAD.md) · [Architecture](docs/ARCHITECTURE.md)

<a href="assets/readme/fr/quotamon-demo.mp4">
  <img src="assets/readme/fr/quotamon-demo.gif" width="1000" alt="Quotamon · Français">
</a>

<sub><a href="assets/readme/fr/quotamon-demo.mp4">Ouvrir le MP4</a> · <a href="assets/readme/fr/quotamon-display.png">Image fixe</a></sub>

</div>

L’image et le mouvement viennent du **code LVGL partagé avec la carte**. Les chiffres sont des exemples. Le cadre, le toucher, l’extinction et l’allumage sont une simulation, pas une photo de l’appareil.

## D’abord la vue d’ensemble, le détail au toucher

| Cinq comptes à l’écran | Temps avant réinitialisation | Voir si la donnée est fraîche |
|---|---|---|
| Trois comptes Codex avec Cursor et Copilot. Jusqu’à 20 comptes par pages. | Le créneau de 5 heures et la semaine s’affichent ensemble. Cursor partage une réinitialisation. | Le rafraîchissement de l’écran et l’heure de collecte sont distincts. |

| Le personnage porte l’état | Le détail au toucher | Garder Orca tel quel |
|---|---|---|
| Normal, attention, critique, épuisé, hors ligne, information ancienne. | Chaque limite, le choix des comptes et les réglages d’affichage. | Une application portable Windows envoie les données en BLE. |

## Ce que l’écran affiche

[![Accueil en français](visuals/locales/lcd-fr-home.png)](visuals/locales/lcd-fr-home.png)

Sur l’accueil de Codex et le tableau de bord Web, `Reset Tickets n ea` indique le nombre total. Les deux tickets qui expirent en premier apparaissent sous `Ticket1` et `Next`. Faites défiler les détails sur le LCD pour voir le temps restant de chaque ticket en jours, heures et minutes. Les barres `5H`, `W` et `M` indiquent le temps restant avant la réinitialisation sur cinq heures, une semaine ou un mois.

## La connexion

```mermaid
flowchart LR
    A["Orca existant"] --> B["Quotamon portable"]
    B <-->|BLE| C["Écran tactile ESP32-S3"]
    D["Téléphone appairé"] <-->|BLE| C
```

L’ESP32 dessine et gère le toucher. Un PC proche, avec Orca et le pont portable, fournit les données d’abonnement. Pas de Wi-Fi ni de connexion sur l’écran. Envoi toutes les **60 secondes**, battement toutes les **10 secondes**. Une coupure ou **35 secondes** sans trafic valide efface l’affichage.

## Démarrage

1. **Préparez la carte.** Cible : **Waveshare ESP32-S3-Touch-LCD-7 Rev1.2, 800×480**. [Micrologiciel](docs/UPLOAD.md).
2. **Lancez l’application portable.** Téléchargez `Quotamon-Portable-win-x64-preview` depuis une [compilation Windows](https://github.com/guyster323/ESP32_7inch_Quotamon/actions/workflows/build.yml) réussie, extrayez tout le ZIP et lancez **Quotamon.exe**.
3. **Choisissez les comptes.** Ouvrez Orca et enregistrez comptes, alias, formules et ordre.
4. **Connectez-vous en BLE.** Démarrez l’appairage sur l’appareil, trouvez l’écran sur le PC et approuvez le même nombre à 6 chiffres des deux côtés.

Windows 10 2004 ou plus récent / Windows 11, x64 et Bluetooth LE. Gardez le dossier entier. Si l’appairage échoue avant le nombre : [récupération Windows](docs/PORTABLE_BRIDGE.md).

## Langue et extinction programmée

Sur l’**écran d’accueil** du Web portable ou de l’ESP32, choisir une des 16 langues l’enregistre tout de suite. **Réglages → Langue → Enregistrer** fonctionne aussi. **Réglages → Extinction programmée** coupe seulement le rétroéclairage selon l’heure locale du PC. Le BLE continue. Toucher l’écran éteint l’allume **5 minutes**. Sur l’ESP32, touchez l’heure et saisissez 4 chiffres : `0730` devient `07:30`. [Guide](docs/LANGUAGES_AND_SCREEN_SCHEDULE.md)

## Contrôler l’écran avec un téléphone appairé

La carte appaire **un PC et un téléphone** séparément. Le PC envoie l’usage ; la liaison authentifiée du téléphone sert à la présence. Sur l’écran LCD, ouvrez **Connexion BLE → Présence du téléphone → Enregistrer le téléphone**, choisissez Quotamon dans le Bluetooth du téléphone et approuvez le même nombre.

- **60 secondes** après la déconnexion du téléphone enregistré, l’écran s’éteint et se rallume lors d’une reconnexion authentifiée.
- L’horaire prime sur la présence. Un toucher allume 5 minutes à la luminosité enregistrée.
- Pas d’application supplémentaire, de scan publicitaire, de correspondance de nom ni de Wi-Fi. Le téléphone ne lit pas les comptes.
- La reconnexion testée utilise un HID de contrôle consommateur, sans clavier, souris ni saisie automatique.

## Les compagnons pixel

Ils clignent des yeux, respirent et changent de geste selon le reste et l’état de la source. Plusieurs comptes du même service bougent à des moments différents.

| Service | Données | Comptes |
|---|---|---|
| Codex | Limites de 5 heures et hebdomadaires d’Orca, plus l’expiration des crédits | Compte par défaut + comptes gérés |
| Claude | Limites hebdomadaires et modèles supplémentaires d’Orca | Compte par défaut + comptes gérés |
| Cursor | Cursor Models · Other Models | Compte actif |
| Grok | Pools fournis par Orca | Compte actif |
| Copilot | SDK de quota de la CLI Copilot pour Windows, via npm global ou le chemin GitHub Copilot CLI | Compte CLI actuel · expérimental |

<a name="whats-new"></a>

## Nouveautés

### 2026-12-03 — Nombre de tickets, liste des expirations et barres de réinitialisation

L’accueil et le tableau de bord Web affichent le nombre total de tickets Codex et les deux prochaines expirations. Sur le LCD, ouvrez la carte Codex pour faire défiler la liste complète. Les barres 5H, W et M indiquent le temps restant avant la réinitialisation. Les captures, GIF et MP4 sont à jour dans les 16 langues.

[Nombre de tickets, liste des expirations et barres de réinitialisation](docs/UI_CONSISTENCY.md) · [MP4](assets/readme/fr/quotamon-demo.mp4) · [PNG](assets/readme/fr/quotamon-display.png)

<a name="changelog"></a>

## Historique

- **2026-12-03 :** Publication du nombre total de tickets Codex, de la liste des expirations que l’on peut faire défiler sur le LCD et des barres de réinitialisation. Les README, captures, GIF et MP4 ont été mis à jour dans les 16 langues.
- **2026-11-18 :** boutons d’accueil resserrés et 16 langues enregistrées depuis l’écran d’accueil.
- **2026-11-17 :** crédits Codex, couleur du plan et détection de la CLI Copilot pour Windows.
- **2026-10-20 :** liaisons authentifiées séparées pour le PC et le téléphone.
- **2026-10-16 :** cinq langues, extinction quotidienne et animation des personnages.
- Les entrées plus anciennes sont dans le [README anglais](README.md#changelog).

## Développement et documentation

| | |
|---|---|
| [Portable](docs/PORTABLE_BRIDGE.md) | [Architecture](docs/ARCHITECTURE.md) |
| [Firmware](docs/UPLOAD.md) | [BLE](docs/BLE_PROTOCOL.md) |

## Crédits

Les pixels et les barres de pourcentage viennent de [F108pro Usage Monitor](https://github.com/guyster323/F108pro_Usage_monitor). Le robot violet Copilot est une illustration nouvelle de ce projet. Code : [MIT](LICENSE). Licences tierces : [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

