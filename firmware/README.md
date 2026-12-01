# firmware

C++-Firmware für den ESP32-S3 (PlatformIO, Arduino-Framework): Tasten einlesen, entprellen und als
USB-Tastatur senden. Später kommen Drehregler, Profile, Protokoll-Handler und Flash dazu.

## Stand

| Issue | Inhalt | Stand |
|---|---|---|
| #21 | Gerüst mit PlatformIO | Build und Upload funktionieren |
| #23 | Tasten einlesen und entprellen | 4 Tasten, interner Pull-up, Entprellen in `src/debouncer.h` |
| #24 | USB-HID: Kombination und Text | Schritte (`mod`, `key`, `delay`) nach Protokoll v1, fest eingebaute Beispielbelegung |
| #26 | Drehregler auslesen | Drehrichtung in `src/encoder.h`, Ausgabe `ENC +1/-1` auf der seriellen Debug-Schnittstelle. Auf Hardware getestet (#43), A und B mussten getauscht werden |
| #27 | Profilwechsel | Druck auf den Drehregler, zwei fest eingebaute Profile (PR offen) |
| #29 | Protokoll-Handler | `device.info`, `profile.get/set/activate` über die serielle Schnittstelle (`src/protocol.cpp`), Profile im RAM (PR offen, nicht am Board getestet). Nie beschriebene Slots spielen die eingebauten Beispielprofile |
| #30 | Flash | Profiltexte im NVS (`src/profile_store.cpp`), beim Start geladen und neu geprüft (PR offen, nicht am Board getestet). Das aktive Profil wird nicht gespeichert (Protokoll v1) |

## Aufbau

| Datei | Inhalt |
|---|---|
| `src/config.h` | Pins der Tasten (GPIO 3, 1, 2, 10), Entprellzeit, Pins und Rastung des Drehreglers, Pin der RGB-LED (GPIO 48, wird ausgeschaltet) |
| `src/encoder.h` | Drehrichtung eines Quadratur-Drehreglers per Zustandstabelle, ohne Arduino-Abhängigkeit |
| `src/debouncer.h` | Entprellen eines Eingangs, ohne Arduino-Abhängigkeit |
| `src/actions.h/.cpp` | Schritte als rohe HID-Codes, Abspielen über die USB-Tastatur, Beispielbelegung "Programmierung" |
| `src/main.cpp` | `setup()` und `loop()` |
| `spike/` | Wegwerf-Sketche des Hardware-Spikes (#43), nicht Teil der Firmware |

Die Firmware rechnet **keinen Text** um. Sie spielt nur rohe HID-Codes ab, die Web-App erzeugt sie für das
Layout `de-DE` (siehe [Protokoll v1](../docs/protokoll-v1.md) und [Hardware-Spike](../docs/hardware-spike.md)).

## Verdrahtung

Jede Taste liegt zwischen GPIO und GND, der interne Pull-up genügt (LOW = gedrückt).

| Taste | GPIO |
|---|---|
| T1 (oben links) | 3 (Strapping-Pin, T1 beim Reset nicht drücken) |
| T2 (oben rechts) | 1 |
| T3 (unten links) | 2 |
| T4 (unten rechts) | 10 |
| Drehregler A / B | 12 / 11 (Taster auf 13 schaltet das Profil um). A und B sind nach dem Hardwaretest vertauscht, damit Rechtsdrehen +1 ergibt |

Schaltplan (alle Kontakte schalten gegen GND, keine externen Widerstände, Stand 2026-11-29):

```
 ESP32-S3 Mini                       Kontakte (jeweils zwischen GPIO und GND)
 +-------------+
 | GPIO 3  ----+----- T1 (oben links)  ---+
 | GPIO 1  ----+----- T2 (oben rechts) ---+
 | GPIO 2  ----+----- T3 (unten links) ---+
 | GPIO 10 ----+----- T4 (unten rechts) --+
 | GPIO 12 ----+----- Drehregler A -------+
 | GPIO 11 ----+----- Drehregler B -------+--- gemeinsame GND-Schiene
 | GPIO 13 ----+----- Drehreglertaster ---+
 |         GND +--------------------------+
 | GPIO 48     |  Onboard-RGB-LED (wird beim Start ausgeschaltet)
 +-------------+
```

Beim Drehregler liegt der Mittelpin der 3er-Seite an GND, A und B sind die beiden äußeren Pins.

## Bauen und flashen

```
python -m platformio run -t upload
```

- Das Board hat 4 MB Flash. Die `platformio.ini` passt das Profil an.
- Die Firmware läuft im USB-OTG-Modus als Verbundgerät (Tastatur und serielle Schnittstelle).
  Neuflashen geht dann nur im Download-Modus: **BOOT halten und RESET drücken**, nach dem Flashen noch
  einmal **RESET**.
- Die Debug-Ausgabe (`T1 pressed` usw.) hängt am Build-Flag `MAKROPAD_DEBUG`. Mit dem Protokoll-Handler (#29)
  muss sie entfallen, weil das Pad nach Protokoll v1 nie von sich aus sendet.
- **Flashen ohne BOOT und RESET (nur Entwicklung):** Mit dem Build-Flag `MAKROPAD_DEV_BOOTLOADER=1` kennt das Pad
  den Befehl `dev.bootloader` (nicht Teil von Protokoll v1). Es antwortet `ok` und startet in den Download-Modus,
  dabei bekommt es einen neuen COM-Port. Danach hochladen, das Pad startet selbst neu:
  `{"v":1,"id":1,"cmd":"dev.bootloader"}` an den Port senden, den neuen Port suchen und
  `python -m platformio run -t upload --upload-port <Port>` ausführen. Das Flag muss in jedem Build stehen, den du
  so weiter flashen willst, sonst braucht der nächste Upload wieder BOOT und RESET. Für die Abgabe weglassen.
- **Testmodus für die Hardware:** Mit dem Build-Flag `MAKROPAD_TEST_TEXT=1` tippt jede Eingabe ein eigenes Wort
  (`taste1` bis `taste4`, `rechts`, `links`, `klick`), die Profile werden dabei nicht abgespielt. So lassen sich
  Tasten und Drehregler in Notepad prüfen:
  `PLATFORMIO_BUILD_FLAGS=-DMAKROPAD_TEST_TEXT=1 python -m platformio run -t upload`. Danach ohne das Flag neu flashen.
- Achtung beim Testen: Eine Taste tippt echt in das Fenster mit Fokus. Vorher Notepad öffnen.

## Rauchtest am Board

`python firmware/tools/smoke_test.py COM4` (Port anpassen, ohne `python -I`, braucht `pyserial`) schickt die
Befehle aus Protokoll v1 an das Pad, prüft Antworten und Fehlerfälle und sendet während des Tastendrucks
weitere Anfragen. Damit lässt sich prüfen, dass HID und serieller Kanal gleichzeitig laufen (#31). Das
Skript überschreibt Profil-Slot 1. Für #30 danach das Pad abziehen, wieder anstecken und `profile.get`
für Index 1 abfragen.
