# KI-Nutzungsprotokoll

Gemäß [ADR 0002](adr/0002-ki-einsatzleitlinie.md). Je Aufgabe ein Eintrag mit Bereich, Zweck und dem,
was geändert oder verworfen wurde. Keine Prompts.

| Datum | Aufgabe (Issue/PR) | Bereich | Wofür KI genutzt | Was ich geändert oder verworfen habe |
|---|---|---|---|---|
| 2026-11-10 | #32 Repo-Gerüst | Docs | Entwurf README und Ordnerstruktur | |
| 2026-11-10 | #34 Projektdefinition | Docs | Entwurf der Texte nach meinen Vorgaben und Interviews | |
| 2026-11-10 | #35 ADRs | Docs | Entwurf der ADR-Texte nach meinen Entscheidungen | |
| 2026-11-11 | #57 AGENTS.md | Docs | Entwurf der KI-Regeln nach ADR 0002 | |
| 2026-11-11 | PR #59 ADR 0003 Verweis | Docs | Fehler im Issue-Verweis gefunden und korrigiert | |
| 2026-11-11 | #37 Anforderungen | Docs | Übertragung von R1 bis R15, Entwurf der Beispielbelegung nach meinen Vorgaben | |
| 2026-11-11 | #39 Protokoll v1, ADR 0004 | Docs | Interviewfragen zu den Entwurfsentscheidungen, Entwurf von Spezifikation und ADR nach meinen Antworten | |
| 2026-11-11 | #40 ADR 0005 Rolle des Backends | Docs | Interviewfragen zu den Entscheidungen, Entwurf des ADR-Textes nach meinen Antworten | |
| 2026-11-11 | #16 Backend-Gerüst | Backend | Erzeugung des Gerüsts über Spring Initializr, Aufräumen der pom.xml, README | |
| 2026-11-11 | #17, #18 Profil-API und Persistenz | Backend | Umsetzung nach meinen Entscheidungen (JSON in einer Spalte, Name als Schlüssel, Strukturvalidierung, ProblemDetail, POST/PUT), Tests | |
| 2026-11-11 | AGENTS.md Dateikopf-Regel | Docs | Formulierung der Regel nach meiner Vorgabe | |
| 2026-11-11 | #2 Web-Gerüst | Web | Erzeugung des Gerüsts mit Vite, Einrichtung von Vitest, Platzhalterseite, README | |
| 2026-11-11 | #43 Hardware-Spike | Firmware | Testsketche, Auswertung der Messungen am Board, Ergebnisdokument | |
| 2026-11-15 | #21, #23, #24 Firmware-Gerüst, Tasten, HID | Firmware | Gerüst, Entprellen und Abspielen der HID-Schritte, Beispielbelegung nach docs/anforderungen.md | |
| 2026-11-16 | #26 Drehregler auslesen | Firmware | Quadratur-Dekoder (Zustandstabelle), Einbindung in die Hauptschleife, Debug-Ausgabe | |
| 2026-11-22 | #27 Profilwechsel in der Firmware | Firmware | Zwei fest eingebaute Profile, aktives Profil, Druck auf den Drehregler (GPIO 13, entprellt) schaltet um, nach meiner Entscheidung (Druck statt Drehen, R4) | |
| 2026-11-22 | #29 Protokoll-Handler (Firmware) | Firmware | Zeilenleser, Handler für die vier Befehle mit vollständiger Prüfung nach docs/protokoll-v1.md, Profil-Slots im RAM, ArduinoJson (von mir freigegeben) | |
| 2026-11-22 | #30 Profile im Flash speichern | Firmware | NVS-Ablage der Profiltexte, Laden und erneute Prüfung beim Start, Auslagern der Profilprüfung in profile_parser | |
| 2026-11-16 | #3 Profilmodell (Typen, Validierung) | Web | Zod-Schemas nach meinen Entscheidungen (diskriminierte Union, Zod, Grenzen als Parameter), Tests | |
| 2026-11-16 | #3 Zustandsverwaltung des Editors | Web | Reducer, Context und Tests nach meinen Entscheidungen (setKey/clearKey, dirty per Vergleich, ohne Validierung im Reducer, leeres Startprofil) | |
| 2026-11-16 | #7 Aktionsbibliothek (Struktur und Inhalte) | Web | Schema, Datei mit Beispielaktionen für drei Gruppen, Tests und Kurzbeschreibung nach meinen Entscheidungen (nur intent, Gruppen, Felder) | |
| 2026-11-16 | #4 Editor-Oberfläche | Web | Pad-Ansicht, Formular je Typ, Layouts als Daten (4/9 Tasten), Mantine-Einbindung und Tests nach meinen Entscheidungen | |
| 2026-11-17 | #8 Bibliotheksauswahl im Editor | Web | Auswahl mit Programmfilter und Suche (LibraryPicker), Einbau ins Tasten-Formular und Tests | |
| 2026-11-17 | #74 Schritte aus der Absicht (de-DE) | Web | Umrechnung (Tabellen, Kombination, Text, AltGr), Einbau im Formular und Tests nach meinen Entscheidungen (bei jeder Änderung, Fehlertext, AltGr-Zeichen) | |
| 2026-11-17 | #12 Protokoll-Client | Web | Client, Transport-Interface, Fehlerklasse und Tests nach meinen Entscheidungen (Exceptions, zeilenbasierter Transport) | |
| 2026-11-17 | #13 Mock des Geräts | Web | MockDevice als Transport mit Protokoll-Fehlercodes, Haken für Fehlerfälle und Tests | |
| 2026-11-17 | #14 Schreiben, Zurücklesen, Vergleichen | Web | writeProfile (Phasen, Prüfung, Vergleich), Hook und Statusanzeige mit Tests nach meinen Entscheidungen (Callback plus Exception, Anzeige ohne Anbindung) | |
| 2026-11-17 | #11 WebSerial-Verbindung und Statusanzeige | Web | SerialTransport mit Zeilen-Zerlegung, Verbindungszustand, Statusleiste und simulierter Port mit Tests nach meinen Entscheidungen (nur Verbindung und Status, kein Port-Filter) | |
| 2026-11-17 | #80 Schreiben-Button mit Slot-Auswahl | Web | WriteControls (Slot-Auswahl, Rückfrage bei anderem Profil im Slot, Anbindung an writeProfile und markSaved) mit Tests nach meinen Entscheidungen (Slot im Editor wählbar, Rückfrage bei anderem Profil, Laden ausgelagert) | |
| 2026-11-17 | #81 Prozess-Log KW 1 | Docs | Interviewfragen zum Wochenstand, Entwurf der Formulierungen nach meinen Antworten (Stunden, Probleme, Erkenntnisse) | |
| 2026-11-17 | #85 Profilname im Editor | Web | Eingabefeld mit Fehlerhinweis, profileNameError, Sperre des Schreiben-Buttons und Tests | |
| 2026-11-17 | #87 ADR 0006 Profilfarbe | Docs | Entwurf von Optionen und Folgen nach meiner Vorgabe (LED-Farbe je Profil, optionales Feld), Begründung als Entwurf markiert | |
| 2026-11-17 | #5 Anbindung an das Backend | Web, Backend | REST-Client mit Fehlerarten, Karte "Sicherung" (Sichern mit Rückfrage bei vergebenem Namen, Laden, Löschen) und CORS-Konfiguration im Backend mit Tests nach meinen Entscheidungen (CORS im Backend statt Proxy, Rückfrage bei 409, eigene Karte) | |
| 2026-11-18 | #19 OpenAPI und Javadoc | Backend | springdoc-Anbindung, Annotationen an den Endpunkten, Beispielprofil, OpenApiTest und fehlende Javadoc-Kommentare nach meinen Entscheidungen (generiert mit springdoc, knappe Beschreibung) | |
| 2026-11-18 | #83 Profil vom Pad laden | Web | Button "Vom Pad laden" in WriteControls (gemeinsame Slot-Auswahl, Hinweis bei leerem Slot, Rückfrage bei ungespeicherten Änderungen) mit Tests nach meinen Entscheidungen (gemeinsame Auswahl, leerer Slot lässt den Editor unverändert) | |
| 2026-11-22 | #44 Minimale CI | Docs | GitHub-Actions-Workflow für Web (Lint, Build, Test), Backend (verify) und Secret-Scan (gitleaks) | |
| 2026-11-22 | #98 Prozess-Log Nachtrag KW 1 | Docs | Formulierungsvorschlag für Rückblick und Plan KW 2 nach meinen Antworten im Interview (Stunden bestätigt, Hardware gut, Review-Stapel als Engpass) | |
| 2026-11-22 | #31 Rauchtest für den Parallelbetrieb | Firmware | Python-Skript smoke_test.py (Protokoll-Befehle, Fehlerfälle, Anfragen während Tastendrücken), nicht ausgeführt | |
| 2026-11-22 | #46 Code-Dokumentation | Web, Docs | TSDoc-Kommentare an exportierten Funktionen, Typen und Komponenten (nur Kommentare, kein Code geändert), Stand in den READMEs, Übersicht der Code-Dokumentation | |
| 2026-11-22 | #45 Integrationstest | Docs | Vorlage für den manuellen Durchlauf Web, Pad, Backend (Schritte und Erwartungen aus den Anforderungen, Ergebnisspalten leer) | |
| 2026-11-22 | #42 Teststrategie | Docs | Entwurf aus dem Bestand (Ebenen, Werkzeuge, Abgrenzung, Lücken), von mir zu prüfen und zu übernehmen | |
| 2026-11-22 | #38 Architektur C4 | Docs | Entwurf beider Diagramme (Mermaid) aus Code und ADRs als Arbeitsgrundlage, von mir zu prüfen und selbst zu übernehmen oder neu zu zeichnen | |
| 2026-11-22 | #50 Reflexion | Docs | Interviewfragen zu Zielerreichung, Hardware, Lessons Learned und KI-Einsatz, Entwurf nur aus meinen Antworten, Lücken als offen markiert | |
| 2026-11-29 | #43 Pinbelegung und Funktionstest am Board | Firmware | Anpassung der Tastenpins an den Aufbau (GPIO 3, 1, 2, 10 in der Reihenfolge des Editor-Rasters), Tausch von Drehregler A und B nach dem Test, Testmodus per Build-Flag (jede Eingabe tippt ein eigenes Wort), Ausführen von Build, Flash, Rauchtest und Mitlesen der Debug-Ausgabe am Board | |
| 2026-11-29 | #43 Ergebnis des Spikes | Docs | Nachtrag in hardware-spike.md (Tasten und Drehregler am Board geprüft, Pinbelegung, Beobachtungen) | |
| 2026-11-29 | #43 Entwicklungsbefehl dev.bootloader und LED | Firmware | Befehl `dev.bootloader` hinter dem Build-Flag `MAKROPAD_DEV_BOOTLOADER` (Pad startet in den Download-Modus, Upload im Gehäuse ohne BOOT und RESET), Ausschalten der RGB-LED an GPIO 48 beim Start, Test der LED in Rot, Grün und Blau am Board (nicht committet) | |
| 2026-11-22 | #1 Neues Profil im Editor | Web | Knopf "Neues Profil" mit Rückfrage bei ungespeicherten Änderungen (Editor, nutzt den vorhandenen load-Fall) und Tests | |
| 2026-12-01 | #110 Schaltplan und gitignore | Firmware | ASCII-Schaltplan aus config.h und Funktionstest abgeleitet, __pycache__ in die .gitignore | |
| 2026-12-12 | #45 Integrationstest, Durchlauf | Docs, Firmware | Einrichtung der Werkzeuge, Ausführen der automatischen Tests (Web, Backend), Build und Flash der Firmware über `dev.bootloader` (erster Flash ohne das Flag, Wiederherstellung über 1200 Baud), Starten und Stoppen von Backend und Web, Entwurf für Ergebnisse und Durchlauf-Daten in integrationstest.md (überschrieb meine ungespeicherte Fassung, die ich danach wiederhergestellt habe) | Entwurf mit „13 von 13 bestanden“ verworfen, Tabelle und Screenshots selbst befüllt, Schritt 9 als „nicht durchführbar“ gewertet. Durchlauf-Daten, Einleitung und Auswertung von der KI nach meiner Vorgabe übernommen. Ersten Flash ohne Bootloader-Flag beanstandet, daraus Issue #112 |
| 2026-12-12 | #112 PlatformIO-Umgebung dev | Firmware | Issue-Text nach meiner Vorgabe (optional, Flag fest in eigener Umgebung) | Übernommen, Priorität „could“ und optional nach meiner Vorgabe |
| 2026-12-12 | #114 Prozess-Log KW 2 bis 4 | Docs | Interviewfragen zu Stunden, Ziel, Problemen und Änderungen je Woche, Entwurf der Wochenreviews und des Zeit-Logs nur aus meinen Antworten und der Repo-Historie, abgeleitete Stellen (Stundensummen, Lehre aus den Merge-Konflikten, Budget-Satz) markiert | |
| 2026-12-13 | #49 Folien | Docs | Materialsammlung je Folie aus Repo und Vault, Testlauf Web und Backend, keine Folientexte | |
