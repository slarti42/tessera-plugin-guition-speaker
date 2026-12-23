# Guition-speaker

> Vraagt eerst een kleine aanpassing op het bord: standaard is de speakeruitgang niet aangesloten (hieronder, "Voordat
> je hem toevoegt"). Niet samen met Guition relays: beide gebruiken dezelfde drie pinnen.

Het Guition 4-inch-scherm (ESP32-S3-4848S040) heeft een versterker voor een kleine luidspreker op het bord, maar
Tessera gebruikt hem niet. Deze plugin maakt er de speaker van het scherm van, zodat plugins met geluid ook op dit
scherm werken: de **Wekker** (Alarm clock), **Timers**, **Pomodoro** en **Tap sound**, en het geluid dat de app bij
een melding speelt.

## Voordat je hem toevoegt

- **Het bord.** De versterker (een NS4168) deelt zijn drie pinnen met de relaisconnector (L1, L2, L3). Op de meeste
  borden sturen kleine weerstandjes van 0 ohm naast de versterker die pinnen naar de relaisconnector, niet naar de
  versterker. Kijk op je eigen bord: voor de speakeruitgang moeten die weerstandjes verplaatst of de pads doorverbonden
  worden, zoals beschreven in de draad over dit scherm op de Home Assistant-community. Zonder dat bouwt en draait de
  plugin, en hoor je niets. De plugin kan niet zien hoe het bord bedraad is; de naam van het bord alleen zegt het niet.
- **Een luidspreker** op de speakerconnector van het bord (P7): een kleine van 4 of 8 ohm, op zijn eigen twee draden.
  Verbind nooit een van zijn aansluitingen met massa. Verander de bedrading met alle stroom eraf, en houd het scherm van
  zijn netvoedingsbasis zolang je het op de werkbank probeert.
- **Geen relais.** Een scherm met deze plugin kan geen Guition relays hebben: beide gebruiken GPIO1, GPIO2 en GPIO40,
  en de build weigert een pin die twee keer gebruikt wordt.

## Instellen

1. Open in Tessera Plugins, kies **Add with a link** en plak
   `https://github.com/bwente/tessera-plugin-guition-speaker`.
2. Vink het Guition 4-inch-scherm aan en pas toe. Het scherm bouwt één keer.
3. Kijk naar het log van het scherm zodra het start: `I2S bus running in silence at 16000 Hz` zegt dat de versterker
   zijn klok krijgt. `I2S bus did not start` betekent: haal de stroom eraf en koppel de speaker los, voor al het andere.
4. Open de details van de plugin op het tabblad Plugins van het scherm, **Settings**, en druk op **Run** naast
   **Speaker testen**: je hoort een kort belletje. Zet **Speakervolume** naar smaak.
5. Voeg een plugin met geluid toe, zoals de **Wekker**: zijn geluidsonderdeel wordt nu op dit scherm aangeboden.

## Instellingen

Dezelfde twee staan op de eigen instellingenpagina van het scherm (houd de bovenbalk vast, Settings, Plugins,
Guition-speaker) en zijn entiteiten van het scherm in Home Assistant.

- **Speakervolume**: 0 tot 100 %, eerst 50. Het loopt gelijkmatig in decibel, zoals oren het horen; 0 is stil. Elk
  geluid op deze speaker volgt het.
- **Speaker testen**: speelt een kort belletje.

## Goed om te weten

- De pinnen, zoals het schema van het bord en de Home Assistant-community ze vonden: BCLK op GPIO1, LRCLK op GPIO2 en
  de data op GPIO40.
- De plugin brengt de feature `speaker` (`ts_speaker`) voor andere plugins. Hij brengt geen mediaspeler: aankondigingen
  en muziek van Home Assistant spelen niet op dit scherm.
- Het paneel en de speaker delen de PSRAM-bandbreedte van de chip. De stille bus laat het beeld niet scheuren; langer
  geluid zoals aankondigingen van Home Assistant kan het beeld licht laten scheuren zolang het speelt. Een lagere
  pixelklok in de override-YAML van het scherm helpt (`display: - id: !extend my_display`, `pclk_frequency: 12MHz`).
- De versterker heeft geen eigen volume, dus het geluid wordt in software zachter gezet; op 100 % speelt hij op vol
  bereik.
- De bus loopt vanaf de start in stilte op 16 kHz, zoals op Tessera's eigen borden met een speaker, zodat de plop van
  de versterker bij het starten één keer komt, bij de start, en niet voor elk geluid. Zo staat de versterker ook nooit
  op een stille bus, waar hij kan brommen en de speaker warm kan maken. Niets in de firmware beschermt de speaker
  tijdens een reset, een start die blijft hangen of een mislukte update, voordat de bus start. Blijf bij de eerste
  starts bij het scherm en voel aan de speaker; haal de stroom eraf als hij bromt, steeds weer plopt of warm wordt.
- Het geluid dat de app bij een melding speelt, het belletje van een deurbel waar het scherm er een heeft, en een
  alarm dat luider speelt dan het volume van het scherm gebruiken Tessera's eigen audiofuncties, die een bord met een
  speaker bij het starten koppelt en deze plugin op dezelfde manier. Ze horen niet bij de plugin-API en kunnen
  veranderen met een release van Tessera.
- Gecontroleerd met `check.py` van de plugins-repository, en ESPHome 2026.11.1 accepteert de config naast Tessera
  0.4.124 en Tap sound, en hij bouwt. Gedraaid op een aangepast scherm: de bus start in stilte, geluiden en
  aankondigingen spelen.

## Met dank aan

Gemaakt door [Anton Woldhek](https://github.com/woldhek), die de eerste versie schreef en de plugin heeft overgedragen.
Sinds 0.2.0 onderhouden door [bwente](https://github.com/bwente). Problemen en vragen zijn welkom bij de issues van
deze repository.
