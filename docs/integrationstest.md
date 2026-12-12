# Integrationstest: Web, Pad und Backend

Manueller Durchlauf über die ganze Kette (Issue #45): Web-Anwendung im Browser, Pad per USB, Backend lokal.
Die automatischen Tests decken die Teile einzeln ab (Mock des Geräts, JUnit). Hier wird geprüft, ob sie auf
der echten Hardware zusammenspielen. Der erste Durchlauf fand am 12.12.2026 statt, die Ergebnisse stehen in
der Tabelle und in der Auswertung unten.

Bezug: [Anforderungen](anforderungen.md) (R1 bis R10), [Protokoll v1](protokoll-v1.md),
[ADR 0005](adr/0005-rolle-des-backends.md).

## Vorbereitung

| Schritt | Befehl oder Handlung |
|---|---|
| Firmware aufspielen | `python -m platformio run -t upload` im Ordner `firmware/` (siehe [Firmware-README](../firmware/README.md)) |
| Backend starten | im Ordner `backend/`: `.\mvnw.cmd spring-boot:run` (Port 8080) |
| Web-Anwendung starten | im Ordner `web/`: `npm run dev`, dann `http://localhost:5173` in Edge oder Chrome |
| Zieltext vorbereiten | Notepad öffnen und fokussieren, damit Tastendrücke dort landen |

Durchlauf-Daten:

| Angabe | Wert |
|---|---|
| Datum | 12.12.2026 |
| Firmware-Stand | `main` (a81bc6d), gebaut mit `MAKROPAD_DEV_BOOTLOADER=1` (Pad steckt im Gehäuse, Flashen über `dev.bootloader`) |
| Web und Backend | `main` (a81bc6d), Web per `npm run dev`, Backend per `spring-boot:run` |
| Browser und Version | Chrome 158.0.8127.108 |
| Board | ESP32-S3 (QFN56, Revision v0.2), 4 MB Flash, im Gehäuse |
| System | Windows 11 |

## Durchlauf

| Nr. | Schritt | Erwartung | Anforderung | Ergebnis | Bemerkung |
|---|---|---|---|---|---|
| 1 | Pad per USB anstecken | Windows erkennt Tastatur und seriellen Anschluss | R13 |passed | |
| 2 | In der Web-Anwendung "Verbinden", Port wählen | Status "verbunden", Pad meldet Protokoll v1 und Grenzen | R6 | passed | ![alt text](image.png)|
| 3 | Profil im Editor belegen: T1 Kombination, T2 Text, T3 Tastenfolge, T4 Kombination | Eingaben ohne Fehlermeldung, Schreiben-Button aktiv | R1, R2, R3, R10 | passed| |
| 4 | Profil in Slot 1 schreiben | Phasen laufen durch, am Ende "geschrieben und geprüft" | R7 | passed| ![alt text](image-1.png)|
| 5 | Tasten T1 bis T4 am Pad drücken | Jede Taste löst die geschriebene Aktion in Notepad aus | R1, R2, R3 |passed | |
| 6 | Zweites Profil in Slot 2 schreiben, Drehregler drücken, Tasten drücken | Profilwechsel, Tasten tun das Verhalten von Profil 2 | R4 | passed | |
| 7 | Browser schließen, Pad abziehen und wieder anstecken, Tasten drücken | Belegung ist noch da, kein Programm im Hintergrund nötig | R5 | passed | |
| 8 | Browser öffnen, verbinden, "Vom Pad laden" | Editor zeigt das Profil aus dem Pad | R6, R7 | passed | |
| 9 | Profil im Editor ändern, Schreiben unterbrechen (Pad abziehen während des Schreibens) | Fehler ist sichtbar, kein stiller Erfolg | R7 | nicht durchführbar | das schreiben geht zu schnell, kaum möglich im richtigen moment das kabel zu trennen |
| 10 | "Sichern" im Backend | Profil gesichert, bei vergebenem Namen Rückfrage | R9 | passed | |
| 11 | Backend beenden, Editor und Schreiben weiter benutzen | Alles außer Sichern und Laden geht weiter, Hinweis "Backend nicht erreichbar" | R9, ADR 0005 | hat geklappt | ![alt text](image-2.png)|
| 12 | Backend neu starten, Profil aus der Sicherung laden und aufs Pad schreiben | Profil kommt zurück und lässt sich schreiben | R9 | passed| |
| 13 | Tasten drücken und gleichzeitig Profil schreiben | Beides läuft, keine Zeichen gehen verloren | #31 | passed| |

## Auswertung

Durchlauf vom 12.12.2026: **12 von 13 Schritten bestanden, keiner fehlgeschlagen, einer nicht durchführbar.**

- Schritt 9 (Schreiben unterbrechen) ließ sich manuell nicht prüfen: Das Schreiben ist so schnell vorbei, dass
  das Kabel kaum im richtigen Moment gezogen werden kann. Kein Bug-Issue, weil kein Fehlverhalten beobachtet
  wurde.

Bei weiteren Durchläufen gilt: Anzahl bestanden und fehlgeschlagen eintragen, je Fehlschlag ein Issue mit
Verweis auf die Nummer. Offene Punkte, die den Plan betreffen, gehören ins [Prozess-Log](prozess-log.md).
