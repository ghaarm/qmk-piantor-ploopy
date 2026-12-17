# To-do für Codex: Ploopy – macOS und Windows in einer QMK-Firmware

Stand: 2026-12-17

## 1. Ziel

- [ ] Die vorhandenen macOS- und Windows-Keymaps des Ploopy A+ in **einer** neuen QMK-Keymap zusammenführen (z. B. `ploopy-dual-os-180`).
- [ ] Automatisch zwischen macOS und Windows anhand der QMK-OS-Erkennung wechseln, insbesondere beim Wechsel über einen USB-/KVM-Switch (UGREEN).
- [ ] Manueller Wechsel zwischen macOS und Windows durch **einmaliges Drücken des Scrollrads, das momentan horizontal scrollt**. Die horizontale Scrollbewegung beim Drehen bleibt unverändert. Kein Long Press für den eigentlichen Wechsel erforderlich.
- [ ] RGB als permanente Anzeige des aktiven Profils: macOS = aus, Windows = statisches Rot.
- [ ] Keine Host-Software, zusätzlichen Treiber oder Administratorrechte für den Betrieb voraussetzen.

## 2. Bestehende Konfiguration analysieren

- [ ] Arbeitsverzeichnis, `git status`, vorhandene Keymaps und verwendeten QMK-Stand prüfen. Repository: `qmk-piantor-ploopy`; Hardware voraussichtlich Ploopy A+ `rev2_001`. Tatsächlichen Board-Pfad aus dem lokalen Repository ermitteln, nicht raten.
- [ ] Die vorhandene macOS-Keymap (180°-Ausrichtung) und Windows-Keymap (`ploopy-win-180`, sofern noch so benannt) identifizieren. Alle relevanten Dateien, einschließlich `keymap.c`, `config.h`, `rules.mk`, Header, Encoder-/Pointing-Device-Hooks und RGB-Funktionen vergleichen.
- [ ] Eine kurze Gegenüberstellung der Unterschiede erstellen: Buttons, Modifier, Makros, Overrides, Layer, Drag-Lock, Scrollrichtungen, Scrollkurven, CPI/DPI und RGB.
- [ ] Die physische Taste des horizontalen Scrollrads anhand des Layouts und der vorhandenen Firmware sicher identifizieren. Nicht mit dem vertikalen Scrollrad verwechseln. Die Encoder-Drehfunktion darf nicht umbelegt werden.
- [ ] Prüfen, ob der lokale QMK-Fork für das Board OS Detection unterstützt (USB-Stack, Version, vorhandene Implementierung). Falls nicht, den Blocker dokumentieren und zunächst die manuelle Umschaltung realisieren, statt ungefragt QMK zu aktualisieren.

## 3. Neue Keymap erstellen

- [ ] Original-Keymaps als Rückfalloption unverändert erhalten. Keine Git-Historie umschreiben, keine unbeteiligten Dateien ändern, keine automatischen Pushes oder Flash-Vorgänge durchführen.
- [ ] Eine neue Keymap mit einem gemeinsamen Build-Target anlegen. Dateistruktur möglichst einfach halten; gemeinsame Logik nur einmal definieren, OS-spezifische Teile klar kennzeichnen.
- [ ] Zwei Profile vorsehen, z. B. `PROFILE_MAC` und `PROFILE_WIN`, mit jeweils den bisherigen Belegungen. Falls sinnvoll zwei Default-Layer (`_MAC_BASE`, `_WIN_BASE`) verwenden und profilabhängige Makros, Overrides sowie Encoder-/Pointing-Device-Funktionen anhand desselben aktiven Profils steuern.
- [ ] Eine zentrale Funktion, z. B. `apply_os_profile(profile)`, für alle Profilwechsel einsetzen. Sie muss Layer, OS-spezifische Funktionen und RGB konsistent aktualisieren. Nicht mehrfach unabhängige Zustände pflegen.
- [ ] Die bisherigen Funktionen unverändert übernehmen, außer der ausdrücklich gewünschten Neubelegung des horizontalen Scrollrad-Klicks und der RGB-Steuerung. Insbesondere 180°-Ausrichtung, vorhandene Scrollbeschleunigung, horizontales und vertikales Scrollen sowie Drag-Lock erhalten. Bestehende Werte aus den Originaldateien übernehmen, keine alten Werte aus anderen Versionen einsetzen.
- [ ] Beim Wechsel zuvor gesendete gehaltene Tasten, Modifier und Mausbuttons ordnungsgemäß freigeben; temporäre Layer, Drag-Lock und gegebenenfalls Scroll-Akkumulatoren so zurücksetzen, dass keine Eingabe hängen bleibt. Keine unerwünschten Klicks oder Tastenkombinationen an den Host senden.

## 4. Automatische OS-Erkennung

- [ ] Wenn unterstützt, in `rules.mk` aktivieren:

```makefile
OS_DETECTION_ENABLE = yes
```

- [ ] Den von der lokalen QMK-Version unterstützten Callback `process_detected_host_os_user(os_variant_t detected_os)` integrieren, ohne vorhandene Hooks zu überschreiben. `OS_MACOS` dem Mac-Profil, `OS_WINDOWS` dem Windows-Profil zuordnen.
- [ ] Nicht zu früh beim Booten auf `detected_host_os()` vertrauen. Auf den stabilen Erkennungs-Callback reagieren.
- [ ] Bei `OS_UNSURE`, `OS_LINUX` oder `OS_IOS` das bisherige Profil beibehalten; beim ersten Start ohne bekannte Auswahl macOS als Standard verwenden. Dies ist ein vorgeschlagener Fallback, kein drittes Profil.
- [ ] Bei jedem erkennbaren neuen USB-Verbindungsaufbau wieder automatisch das erkannte Profil anwenden. Ein manueller Wechsel soll für die aktuelle Verbindung Vorrang vor verspäteten oder wiederholten Erkennungs-Callbacks haben. Eine neue, tatsächlich erkennbare USB-Sitzung hebt den manuellen Override auf. Kann der KVM-Wechsel nicht erkannt werden, bleibt das manuell gewählte Profil aktiv.
- [ ] `OS_DETECTION_KEYBOARD_RESET` nur bei Bedarf nach Prüfung des lokalen QMK-Codes einsetzen, wenn ein KVM-Wechsel nicht zuverlässig erkannt wird. Diese Option kann bei USB-Reinitialisierung einen Firmware-Neustart auslösen; keine Garantie, wenn der KVM die Verbindung unverändert emuliert. Auf Reset-Schleifen, Wake-up und Eingabeverluste achten.
- [ ] `OS_DETECTION_SINGLE_REPORT` nur einsetzen, wenn verspätete Callbacks (insbesondere auf Apple Silicon) ein Problem sind und dadurch die erneute OS-Erkennung nach KVM-Wechsel nicht beeinträchtigt wird. Tatsächliches Verhalten anhand der lokalen QMK-Version prüfen.
- [ ] Kein EEPROM-Schreiben bei jeder automatischen Erkennung. Optionaler persistenter Fallback nur bei bewusstem Benutzerwechsel und nur wenn sinnvoll; vorhandene EEPROM-Belegung nicht überschreiben. Bevorzugt zunächst RAM-basierte Lösung.

## 5. Manueller Wechsel über den horizontalen Scrollrad-Klick

- [ ] Einen Custom Keycode, z. B. `OS_TOGGLE`, definieren und auf dem betreffenden physischen Scrollrad-Klick in beiden Profilen identisch belegen.
- [ ] Ein Druck schaltet MAC → WIN bzw. WIN → MAC; Loslassen löst keinen zweiten Wechsel aus. Die Taste darf keine zusätzliche Mausaktion an den Host senden.
- [ ] Die Umschaltung muss unabhängig von der automatischen OS-Erkennung zuverlässig funktionieren, auch wenn die Erkennung falsch ist oder der KVM die USB-Verbindung aufrechterhält.
- [ ] Prüfen, ob das Board den Scrollrad-Klick in einer speziellen Encoder-/Scroll-Button-Logik abfängt; falls ja, die bestehende Implementierung passend integrieren. Entprellung und Scrollverhalten erhalten.
- [ ] Kein zusätzlicher Umschaltknopf und keine Änderung der bisherigen Drehfunktion. Falls der Klick aktuell noch eine andere Funktion auslöst, deren Wegfall dokumentieren.

## 6. RGB als OS-Profil-Anzeige

| Aktives Profil | RGB |
| --- | --- |
| macOS | vollständig aus |
| Windows | dauerhaft rot, ohne Animation |

- [ ] Prüfen, welche RGB-Implementierung die konkrete A+-Revision und der lokale Firmware-Fork verwenden (`RGB_MATRIX_ENABLE`, `RGBLIGHT_ENABLE` oder Ploopy-spezifische LED-Steuerung). Keine nicht unterstützten APIs voraussetzen.
- [ ] RGB unmittelbar beim automatischen und manuellen Profilwechsel synchronisieren, ebenfalls nach Start und Resume. Anzeige folgt dem **aktiven Profil**, nicht einem möglicherweise falsch erkannten Betriebssystem.
- [ ] Sofern die Hardware RGB Matrix nutzt: `rgb_matrix_disable_noeeprom()` für Mac, für Windows `rgb_matrix_enable_noeeprom()`, `rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR)` und `rgb_matrix_sethsv_noeeprom(HSV_RED)` (Verfügbarkeit des Effekts prüfen).
- [ ] Bei RGBLight entsprechend `rgblight_disable_noeeprom()`, `rgblight_enable_noeeprom()`, `rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT)` und `rgblight_sethsv_noeeprom(HSV_RED)` nutzen, sofern unterstützt. Bei eigener Ploopy-LED-Logik das entsprechende Äquivalent verwenden.
- [ ] Vorhandene RGB-Status- oder Animationseffekte auf Konflikte prüfen; die gewünschte OS-Farbe darf nicht von einem normalen Layer-Wechsel überschrieben werden. Sicherheits-/Bootloaderanzeigen nicht ungeprüft entfernen.
- [ ] RGB nicht in jeder Scan-Schleife neu setzen und nicht fortlaufend im EEPROM speichern. Helligkeit an vorhandene sinnvolle Einstellungen anlehnen.
- [ ] Falls die Hardware kein steuerbares RGB besitzt, dies als Blocker dokumentieren und die übrige Funktionalität trotzdem fertigstellen. Keine Hardwareänderung ohne Rücksprache.

## 7. Build und Tests

- [ ] Beide Original-Keymaps nach Möglichkeit als Referenz kompilieren, dann die neue Keymap bauen. Lokalen Build-Workflow beibehalten.
- [ ] Konkreten Befehl für das ermittelte Board dokumentieren, z. B. `qmk compile -kb <board/revision> -km <neue_keymap>` (Platzhalter durch tatsächliche Werte ersetzen).
- [ ] Den Pfad zum erzeugten Firmware-Artefakt und den passenden Flash-Vorgang angeben; nicht ohne ausdrückliche Freigabe flashen.
- [ ] Keine `.uf2`/`.hex`-Build-Artefakte versehentlich versionieren; vorhandene `.gitignore` beachten.

### Abnahmetests auf der Hardware (durch den Nutzer)

| Test | Erwartetes Ergebnis |
| --- | --- |
| Direkt an macOS anschließen | Mac-Belegung, RGB aus |
| Direkt an Windows anschließen | Windows-Belegung, RGB statisch rot |
| KVM Mac → Windows | Windows-Profil, RGB rot, sofern USB-Erkennung möglich |
| KVM Windows → Mac | Mac-Profil, RGB aus, sofern USB-Erkennung möglich |
| Horizontalen Scrollrad-Klick drücken | Profil und RGB wechseln sofort, kein zusätzlicher Klick |
| Erneut drücken | Ursprüngliches Profil kehrt zurück |
| Horizontal/vertikal scrollen | Bisheriges Verhalten beider Profile unverändert |
| Drag-Lock, Mausbuttons, Modifier, Makros | Keine Regression, nichts bleibt hängen |
| Manuell wechseln, verspäteter OS-Callback | Manueller Override bleibt für die laufende Verbindung erhalten |
| Neu anschließen nach manuellem Wechsel | Automatische Erkennung wieder aktiv |
| Standby/Resume, wiederholt KVM wechseln | Keine Reset-Schleife, kein Hängen, Profil und RGB konsistent |
| OS nicht erkannt | Nutzbarer Fallback; manueller Wechsel bleibt möglich |

- [ ] Tests, die ohne echte Hardware nicht möglich sind, explizit als offen markieren. Keine erfolgreiche Hardwareprüfung behaupten, wenn nur kompiliert wurde.

## 8. Abschlussbericht von Codex

- [ ] Neue Keymap und geänderte Dateien nennen.
- [ ] Unterschiede gegenüber den Original-Keymaps dokumentieren.
- [ ] Build-Ergebnis, Warnungen und Pfad der Firmware nennen.
- [ ] Erläutern, wie automatische Erkennung und manueller Override zusammenarbeiten.
- [ ] Offene Punkte (insbesondere KVM-Erkennung und RGB-Hardware) transparent angeben.
- [ ] Keine Änderungen an Piantor, ZMK oder anderen Keymaps vornehmen.

## Referenzen

- QMK OS Detection (einschließlich KVM-Hinweisen): https://docs.qmk.fm/features/os_detection
- QMK Layers: https://docs.qmk.fm/feature_layers
- QMK RGB Matrix: https://docs.qmk.fm/features/rgb_matrix
- QMK RGB Lighting: https://docs.qmk.fm/features/rgblight
- QMK EEPROM: https://docs.qmk.fm/feature_eeprom
- QMK Pointing Device: https://docs.qmk.fm/features/pointing_device
- Ploopy A+ Hardware/Firmware: https://github.com/ploopyco/aplus-trackball

Die lokale Ploopy-/QMK-Version ist für die konkrete Implementierung maßgeblich; die verlinkte aktuelle Dokumentation kann davon abweichen.
