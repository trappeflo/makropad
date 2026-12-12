# Prozess-Log

Laufendes Log mit Wochenreviews, Entscheidungen und Abweichungen. Grundlage für Fortschrittsbericht
und Reflexion. Soll-Werte stehen im [Plan](plan.md).

## Zeit-Log (Soll/Ist)

| KW | Soll (h) | Ist (h) | Ziel erreicht? | Abweichung / Grund |
|---|---|---|---|---|
| 1 | 5 | ca. 15 (geschätzt) | ja, übererfüllt | Software und Doku ca. 7–8 h, Prototyp ca. 3–4 h, Gehäuse ca. 4 h (außerhalb des Plans). Setup schneller als geplant, Web und Firmware-Gerüst vorgezogen, Hardware vorgezogen (Plan: KW 4) |
| 2 | 6 | ca. 9 | teilweise | Löten, Einbau, Gehäuse ca. 6 h (Gehäuse außerhalb des Plans), Software ca. 3 h. Review der PRs auf KW 3 verschoben |
| 3 | 6 | ca. 3–4 | ja | Krankheit, Arbeit gebündelt. PR-Stapel am 01.12. gemergt, Merge-Konflikte durch viele offene PRs |
| 4 | 6 | ca. 3 | ja | Berufliche Fortbildung, Arbeit aufs Wochenende gelegt (geplant). PC neu aufgesetzt, Umgebung neu eingerichtet |
| 5 | 5 | | | |
| 6 | 6 | | | |

## Vorlage Wochenreview

```
### KW __ (Datum)
- Wochenziel:
- Erreicht? ja / teilweise / nein
- Stunden (Soll / Ist):
- Erledigte Issues:
- Probleme, Überraschungen:
- Was lief gut:
- Was ändere ich nächste Woche:
- Auswirkung auf Meilenstein / Plan:
```

## Wochenreviews

(neueste oben)

### KW 4 (07.12.2026)
- Wochenziel: Integration von Web, Pad und Backend testen (#45), Abnahme der Firmware-Stories am Board
- Erreicht? ja, besonders der Integrationstest
- Stunden (Soll / Ist): 6 / ca. 3. Unter der Woche berufliche Fortbildung, Arbeit wie geplant aufs Wochenende gelegt
- Erledigte Issues: #45 (Integrationstest, 12 von 13 Schritten bestanden, Schritt 9 manuell nicht durchführbar), #20, #25. Neu angelegt: #112 (optional)
- Probleme, Überraschungen: Der PC wurde zwischendurch neu aufgesetzt, deshalb musste die Entwicklungsumgebung neu eingerichtet werden (Git, Node, JDK, Python, PlatformIO). Schritt 9 des Integrationstests (Schreiben unterbrechen) ließ sich nicht prüfen, weil das Schreiben zu schnell vorbei ist
- Was lief gut: Der Integrationstest lief am echten Pad fast vollständig durch, keine Fehlschläge. M3 ist abgeschlossen
- Was ändere ich nächste Woche: Doku abschließen und die Präsentation (Folien) beginnen
- Auswirkung auf Meilenstein / Plan: M3 erreicht. Durch die Fortbildung lag die Arbeit gebündelt am Wochenende, das war eingeplant. Nach KW 1 bis 4 sind ca. 30–31 h von ca. 36 h verbraucht. Entscheidung: #112 (dev-Umgebung) bis nach Projektende zurückgestellt, der restliche Umfang (#38, #42, #47, Folien, Reflexion, Video) bleibt, das Budget wird dafür bei Bedarf überschritten

### KW 3 (30.11.2026)
- Wochenziel: Review der offenen PRs nachholen (Firmware-Stapel, Spike, Entwürfe zu #38, #42, #50)
- Erreicht? ja. Trotz Krankheit gut vorangekommen, alle offenen PRs am 01.12. reviewt und gemergt
- Stunden (Soll / Ist): 6 / ca. 3–4. Weniger wegen Krankheit
- Erledigte Issues: #1, #22, #28, #31, #43, #110. Entwürfe zu Architektur (#38), Teststrategie (#42) und Reflexion (#50) gemergt, die Issues bleiben offen
- Probleme, Überraschungen: Krankheit, deshalb Arbeit gebündelt. Weil viele PRs gleichzeitig offen waren, gab es beim Mergen mehrere Merge-Konflikte
- Was lief gut: Der ganze PR-Stapel war an einem Tag durch
- Was ändere ich nächste Woche: PRs zeitnah reviewen und mergen statt sammeln, damit keine Konflikte entstehen
- Auswirkung auf Meilenstein / Plan: M3-Stories bis auf die Abnahme am Board erledigt. Nach KW 1 bis 3 sind ca. 27–28 h von ca. 36 h verbraucht

### KW 2 (23.11.2026)
- Wochenziel: Hardware fertigstellen (Tasten 3 und 4, Drehregler), Firmware-Stapel reviewen und am Board testen, danach Architektur (#38) und Teststrategie (#42)
- Erreicht? teilweise. Hardware fertig, das Review des Firmware-Stapels ist auf den 01.12. (KW 3) gerutscht
- Stunden (Soll / Ist): 6 / ca. 9. Aufteilung: Löten, Einbau und Gehäuse ca. 6 h, Software ca. 3 h. Gehäuse und Tastendruck liegen außerhalb des Plans (Ausblick)
- Erledigte Issues: keine geschlossen. Arbeit an #43: Pinbelegung am Prototyp, Funktionstest von Tasten und Drehregler am Board, Entwicklungsbefehl `dev.bootloader`
- Probleme, Überraschungen: Der Lötkolben von geringer Qualität hat das Löten erschwert. Beim Einbau zeigte sich, dass die Platzierung des ESP im Gehäuse besser geht, die Verbesserung ist direkt ins Modell für künftige Versionen eingeflossen
- Was lief gut: Das Pad lief nach dem Einbau direkt. Flashen über `dev.bootloader` ohne BOOT und RESET spart das Öffnen des Gehäuses
- Was ändere ich nächste Woche: Review der offenen PRs nachholen
- Auswirkung auf Meilenstein / Plan: Wieder über Soll, vor allem durch Arbeit außerhalb des Plans (Gehäuse). Nach KW 1 und 2 sind ca. 24 h von ca. 36 h verbraucht, für KW 3 bis 6 bleiben ca. 12 h

### KW 1 (16.11.2026)
- Wochenziel: Projektdefinition, Vorgehensmodell, KI-Leitlinie, Repo mit Templates, Labels, Board
- Erreicht? ja, übererfüllt
- Stunden (Soll / Ist): 5 / ca. 15 (Stand 22.11., Schätzung bestätigt). Aufteilung: Software und Doku ca. 7–8 h, Prototyp (Löten) ca. 3–4 h, Gehäuse (3D-Modell, Druck) ca. 4 h. Das Gehäuse liegt außerhalb des Plans (Ausblick) und wird getrennt ausgewiesen
- Erledigte Issues: Setup und Definition (M1), dazu vorgezogen: Hardware-Spike (#43), Firmware-Gerüst mit Tasten und HID (#21, #23, #24), Web-Editor mit Profilmodell, Bibliothek, Protokoll-Client und Mock (#3, #4, #7, #8, #12, #13, #74)
- Probleme, Überraschungen: Das Setup ging schneller als geschätzt, deshalb wurden Web, Firmware und Hardware vorgezogen. Beim 3D-Modell waren mehrere Anpassungen nötig, ein Zyklus aus Anpassen und Drucken dauert über 2 h. Löten ist für den Autor neu, der Aufwand dafür ist schwer einzuschätzen. Hardware-Stolpersteine (Flash-Größe, OTG-Modus, Bindestrich) stehen im Vault. Der Spike zur Onboard-LED hat den Scope leicht erweitert (Status-LED, bisher nur Could)
- Was lief gut: Git-Workflow mit Issue, Branch und PR je Änderung. Jeder PR und jede Codeänderung wurde gelesen. Der Hardware-Fortschritt (Löten, Pin-Tests, Board läuft) verlief wie geplant
- Was nicht gut lief: In PRs wurden die Checkboxen der Zusammenfassung teils nicht aktualisiert. Viel Code zu verstehen und zu behalten ist schwer (Material für die Reflexion). Der Stapel KI-erzeugter PRs, vor allem in der Firmware, ist viel zu reviewen, der Review-Aufwand wird zum Engpass
- Was ändere ich nächste Woche: Hardware fertigstellen (Tasten 3 und 4, Drehregler) und erst den Firmware-Stapel reviewen und am Board testen, bevor neuer Code entsteht. Danach Architektur (#38) und Teststrategie (#42) schreiben. Das Gehäuse soll nicht weiter wachsen
- Auswirkung auf Meilenstein / Plan: Web und Firmware vor Plan, Bau des Pads vorgezogen. Das Gesamtbudget (ca. 36 h) ist durch die Mehrstunden knapp: bei 15 h in KW 1 bleiben ca. 21 h für KW 2 bis 6
- Risiko R1 (Firmware): Einschätzung unverändert, HID und serielle Schnittstelle laufen im Spike zusammen
