# To-do für Codex: Piantor – macOS und Windows in einer QMK-Firmware

Stand: 2026-12-17

## 1. Ziel

- [ ] Die vorhandenen macOS- und Windows-Keymaps der **kabelgebundenen QMK-Piantor** in einer neuen gemeinsamen Keymap zusammenführen, z. B. `piantor-dual-os`.
- [ ] Beim Anschließen an einen Computer bzw. beim Umschalten am UGREEN-KVM automatisch das Betriebssystem erkennen und das entsprechende Profil aktivieren.
- [ ] Manueller Wechsel MAC ↔ WIN durch gleichzeitiges kurzes Drücken der beiden physischen Tasten **Hyper/Tab + Enter/Cmd**. Die Kombination muss mit einer Hand bedienbar sein und in beiden Profilen identisch funktionieren.
- [ ] Die einzelnen Tap- und Hold-Funktionen beider Tasten unverändert erhalten. Auch die beiden bisherigen Layer-Tasten bleiben unverändert.
- [ ] Die alternative Kombination aus beiden Layer-Tasten ist vorerst nicht aktiv. Die gewählte Umschaltkombination soll später einfach geändert werden können.
- [ ] Analog zur `To-Do-Ploopy-Beides.md` automatische Erkennung und manuellen Override implementieren. Beide Geräte müssen unabhängig voneinander funktionieren; keine Kommunikation zwischen Piantor und Ploopy voraussetzen.
- [ ] Keine Host-Software, zusätzlichen Treiber oder Administratorrechte für den regulären Betrieb voraussetzen.
- [ ] Die Bluetooth-Piantor mit ZMK ausdrücklich nicht verändern.

## 2. Bestehende Keymaps und Build-Umgebung prüfen

- [ ] Repository `qmk-piantor-ploopy`, Arbeitsverzeichnis, `git status`, QMK-Version, Board-Revision und Build-Workflow prüfen. Tatsächliche Board- und Keymap-Pfade aus dem lokalen Repository ermitteln, nicht raten.
- [ ] Die vorhandene macOS-Keymap und die entsprechende Windows-Keymap (ggf. `piantor_win`) identifizieren. `keymap.c`, `config.h`, `rules.mk`, Header, Layout-Makros und board-spezifische Dateien einbeziehen.
- [ ] Falls eine Original-Keymap fehlt, lokale Git-Historie und vorhandene Referenzen prüfen. Keine Windows-Belegungen aus einer Mac-Keymap ableiten und als Original ausgeben. Fehlende Quellen ausdrücklich dokumentieren; keine Historie umschreiben und nichts ungefragt auschecken oder überschreiben.
- [ ] Unterschiede beider Profile erfassen: Base-Layer, Lower/Upper/Function/Hyper-Layer, Colemak-Layout, Mod-Taps, Layer-Taps, Modifier, Umlaute, Makros, Key Overrides, Combos, Tapping-/Hold-Parameter, One-Shot-Funktionen und Split-Konfiguration. Die tatsächlichen Originaldateien sind maßgeblich; die hier verwendeten Namen sind nur Beispiele.
- [ ] Die beiden physischen Tasten Hyper/Tab und Enter/Cmd anhand der vorhandenen Layouts identifizieren. In Windows kann dieselbe Position einen anderen Hold-Modifier oder Keycode besitzen. Nicht voraussetzen, dass Hyper/Tab tatsächlich `HYPR_T(KC_TAB)` oder Enter/Cmd tatsächlich `LGUI_T(KC_ENT)` ist.
- [ ] Prüfen, ob die beiden Tasten tatsächlich auf derselben Hälfte liegen und ob bestehende Combos, Modifier-Kombinationen oder Layer-Wechsel kollidieren.
- [ ] Prüfen, ob die lokale QMK-Version OS Detection, Combo-Optionen und die benötigten Split-Funktionen unterstützt. Bei fehlender OS Detection zunächst den manuellen Wechsel implementieren; keine ungefragte QMK-Migration durchführen.

## 3. Gemeinsame Keymap und Profilarchitektur

- [ ] Original-Keymaps als Rückfalloption unverändert erhalten. Neue Keymap als separates Build-Target anlegen. Keine Änderungen an Ploopy, ZMK, anderen Keymaps oder globalen Board-Dateien ohne dokumentierte Notwendigkeit und Freigabe.
- [ ] Zwei Profile, z. B. `PROFILE_MAC` und `PROFILE_WIN`, mit einer einzigen Quelle für den aktiven Profilzustand definieren.
- [ ] Zwei Default-Layer verwenden, sofern dies zur vorhandenen Architektur passt; gemeinsame Layer nur einmal implementieren, OS-spezifische Layer getrennt halten. Beispiel (nur Struktur, keine Vorgabe zum Duplizieren):

```text
_MAC_BASE      _WIN_BASE
_MAC_LOWER     _WIN_LOWER
_MAC_UPPER     _WIN_UPPER
_MAC_FUNCTION  _WIN_FUNCTION
_MAC_HYPR      _WIN_HYPR
```

- [ ] Prüfen, dass `LT()`, `LM()`, `MO()`, `TG()`, `OSL()`, Layer-Locks und gegebenenfalls Tri-Layer-Logik auf die richtigen Layer verweisen. `LT()` kann nur Layer 0–15 adressieren; Grenzen der lokalen QMK-Version beachten. Keine Layer-IDs hart übernehmen, wenn sich die Enum-Reihenfolge ändert.
- [ ] Besonders auf transparente Tasten (`KC_TRNS`) achten: Kein Windows-Layer darf unbeabsichtigt auf einen MAC-Base-Layer oder umgekehrt zurückfallen. Jeweils genau einen Base-Layer aktivieren.
- [ ] Bestehende Key Overrides, Combos und Makros profilabhängig integrieren; keine Änderungen an den eigentlichen Belegungen, sofern sie nicht für die Zusammenführung notwendig sind.
- [ ] Unterschiede bei globalen Compile-Time-Parametern (z. B. TAPPING_TERM, HOLD_ON_OTHER_KEY_PRESS) prüfen. Falls sie sich unterscheiden, nach Möglichkeit vorhandene per-key/per-profile Hooks verwenden. Wenn beide Originalverhaltensweisen nicht gleichzeitig reproduzierbar sind, Abweichungen dokumentieren statt stillschweigend einen Wert auszuwählen.
- [ ] Eine zentrale Funktion, z. B. `apply_os_profile(profile)`, für alle automatischen und manuellen Wechsel vorsehen. Keine konkurrierenden Profilzustände in separaten Hooks.
- [ ] Profilwechsel sicher durchführen: nach Möglichkeit erst bei vollständig freigegebenen Tasten und abgearbeiteten Tap-Hold-Ereignissen. Bei Umschaltung aktive temporäre Layer, One-Shots, Layer-Locks und gehaltene Modifier korrekt auflösen. Ausstehende Key-Releases dürfen nicht nach der Umschaltung als falsche Keycodes verarbeitet werden. Keine hängenbleibenden Modifier oder unerwarteten Eingaben.
- [ ] Bei Split-Tastatur die vorhandene Master-/Slave-Konfiguration, Handedness, Transport und Matrix unverändert lassen. Profilentscheidung auf der USB-Host-seitigen Master-Hälfte ausführen. Nur falls die andere Hälfte den Zustand z. B. für eine vorhandene Anzeige benötigt, die zur lokalen Version passende Split-State-Synchronisierung ergänzen.

## 4. Automatische Betriebssystemerkennung

- [ ] Falls unterstützt, in `rules.mk` aktivieren:

```makefile
OS_DETECTION_ENABLE = yes
```

- [ ] `process_detected_host_os_user(os_variant_t detected_os)` oder die entsprechende API der lokalen Version verwenden. Bestehende User-/Keyboard-Hooks integrieren, nicht überschreiben. `OS_MACOS` → MAC, `OS_WINDOWS` → WIN.
- [ ] Nicht zu früh beim Boot auf `detected_host_os()` vertrauen. Auf den stabilen Erkennungs-Callback reagieren.
- [ ] `OS_UNSURE`, `OS_LINUX` und `OS_IOS`: bisheriges Profil beibehalten; beim ersten Start ohne bekannte Auswahl macOS als Standard. Dies ist ein vorgeschlagener Fallback analog zur Ploopy-Anleitung, kein drittes Linux-Profil.
- [ ] Manueller Wechsel hat Vorrang während der laufenden USB-Sitzung. Späte oder wiederholte OS-Callbacks dürfen das manuell gewählte Profil nicht zurücksetzen (insbesondere bei Apple Silicon).
- [ ] Bei einer erkennbar neuen USB-Sitzung den manuellen Override aufheben und automatisch neu erkennen. Nicht jeden OS-Callback als neue Sitzung interpretieren. Die dafür verfügbaren USB-State-Hooks und deren Verhalten anhand der lokalen QMK-Version prüfen.
- [ ] Wenn der KVM keinen erkennbaren USB-Neuaufbau verursacht, muss die manuelle Umschaltung trotzdem funktionieren. Keine Garantie einer automatischen Erkennung ohne tatsächliche KVM-Tests.
- [ ] `OS_DETECTION_KEYBOARD_RESET` nur bei Bedarf nach Prüfung des lokalen QMK-Codes einsetzen. Auf Reset-Schleifen, Wake-up und Split-Wiederverbindung achten. `OS_DETECTION_SINGLE_REPORT` nur einsetzen, wenn verspätete Callbacks tatsächlich ein Problem darstellen und die erneute Erkennung nicht dadurch unterbunden wird.
- [ ] Keine EEPROM-Schreibvorgänge bei jedem automatischen Profilwechsel. Zunächst RAM-basiert; optionale persistente Fallback-Auswahl nur bewusst und unter Beachtung der vorhandenen EEPROM-Konfiguration.
- [ ] Dieselbe Zuordnung und Override-Semantik wie beim Ploopy verwenden. Es ist möglich, dass eines der beiden Geräte beim KVM-Wechsel das OS korrekt erkennt und das andere nicht; manuelle Umschaltung der Piantor ändert das Ploopy-Profil nicht.

## 5. Manueller Wechsel: Hyper/Tab + Enter/Cmd

### Gewünschtes Verhalten

| Eingabe | Ergebnis |
| --- | --- |
| Hyper/Tab einzeln tippen | Bisherige Tap-Funktion (Tab) |
| Hyper/Tab einzeln halten | Bisherige Hyper-/Layer-Funktion |
| Enter/Cmd einzeln tippen | Bisherige Tap-Funktion (Enter) |
| Enter/Cmd einzeln halten | Bisheriger Modifier (OS-spezifisch) |
| Beide nahezu gleichzeitig kurz drücken und loslassen | Einmalig MAC ↔ WIN |
| Normale sequenzielle Verwendung der Tasten | Kein Profilwechsel |
| Beide lange halten | Bei der bevorzugten Tap-only-Combo kein Profilwechsel |

- [ ] Die QMK-Combo-Funktion bevorzugen (`COMBO_ENABLE = yes`), wenn sie zur bestehenden Konfiguration passt.
- [ ] Einen Custom Keycode, z. B. `OS_TOGGLE`, vorsehen. Den Wechsel einmal pro erfolgreicher Combo auslösen; möglichst nach dem Freigeben beider physischen Tasten und sicherem Abschluss der Combo-Verarbeitung.
- [ ] Da es sich um dual-role Tasten handelt, die vollständigen tatsächlichen Keycodes der vorhandenen Keymaps für die Combo nutzen, nicht nur `KC_TAB` und `KC_ENT`. Wenn sich die Keycodes je nach Profil unterscheiden, profilabhängige Combo-Definitionen oder passende Combo-Referenzlayer nutzen. Eventuell zwei Definitionen auf dieselbe Aktion abbilden, aber nur eine pro physischem Chord auslösen.
- [ ] Die Combo muss mindestens von beiden Base-Layern aus zuverlässig erreichbar sein. Auch auf vorhandenen temporären Layern ermöglichen, wenn dies ohne Konflikte möglich ist. Gegebenenfalls `combo_ref_from_layer()` oder `COMBO_ONLY_FROM_LAYER` prüfen, aber nicht pauschal das Verhalten aller vorhandenen Combos ändern.
- [ ] Bevorzugt eine **Tap-only-Combo** für die Umschaltkombination verwenden. QMK bietet dafür `COMBO_MUST_TAP_PER_COMBO` und `get_combo_must_tap()`, sofern in der lokalen Version vorhanden. Bestehende Hooks zusammenführen. Keine globalen Tap-only-Regeln für andere Combos erzwingen.
- [ ] Als vorläufiges Combo-Fenster ca. 50 ms verwenden (z. B. 40–60 ms je nach Tests); nur für diese Combo konfigurieren, z. B. `COMBO_TERM_PER_COMBO` und `get_combo_term()`. Bestehende `TAPPING_TERM`- und Hold-Tap-Konfiguration nicht pauschal ändern. Die Tap-only-Haltefrist der lokalen QMK-Version prüfen.
- [ ] Die Combo darf keine Tab-, Enter-, Hyper-, Cmd-, Ctrl- oder sonstigen Modifier-Ereignisse an den Host weitergeben. Bei nicht erkannter Combo müssen die ursprünglichen Tastenfunktionen korrekt erhalten bleiben. Insbesondere versehentliche Fensterwechsel oder AeroSpace-Shortcuts vermeiden.
- [ ] Wenn gewöhnliche Eingaben merklich verzögert werden oder die Combo versehentlich ausgelöst wird, Timing bzw. QMK-Integration optimieren und dokumentieren. Eine Hold-Combo mit z. B. 300–500 ms wäre eine alternative Schutzmaßnahme, aber nicht ohne Rückmeldung als Standard setzen. Beide Layer-Tasten sind ebenfalls nur eine spätere Alternative, nicht zusätzlich aktivieren.
- [ ] Umschaltkombination zentral und leicht auffindbar definieren, damit später ohne Umbau der Profilarchitektur eine andere Combo gewählt werden kann. Code-Kommentar mit den physischen Tastenpositionen ergänzen.

### Beispielstruktur (Pseudocode, nicht direkt übernehmen)

```c
// Die echten Keycodes aus beiden Original-Keymaps ermitteln.
// Die folgenden symbolischen Platzhalter sind keine QMK-Keycodes.
const uint16_t PROGMEM os_toggle_mac[] = {
    MAC_HYPR_TAB, MAC_ENTER_CMD, COMBO_END
};
const uint16_t PROGMEM os_toggle_win[] = {
    WIN_HYPR_TAB, WIN_ENTER_MOD, COMBO_END
};
// Beide Definitionen auf dieselbe Umschaltaktion abbilden.
// Bei identischen Keycodes nur eine Definition anlegen.
// Bestehende combo_t-Tabelle und process_record_user()-Logik erweitern.
// Profilwechsel nach Abschluss der Combo und sicheren Key-Releases anwenden.
```

## 6. Profilanzeige (optional, nicht beauftragt)

- [ ] Vorhandene LED-/RGB-/Display-Funktionen der Piantor unverändert erhalten. Keine RGB-Hardware voraussetzen.
- [ ] Anders als beim Ploopy ist hier keine neue Farbanzeige vorgegeben. Falls eine Anzeige vorhanden ist, im Abschlussbericht kurz erläutern, wie sich optional MAC = aus und WIN = rot oder eine andere Profilanzeige ergänzen ließe. Keine zusätzliche LED- oder RGB-Funktion ohne Freigabe implementieren.

## 7. Build und Tests

- [ ] Beide Original-Keymaps nach Möglichkeit als Referenz kompilieren, danach neue gemeinsame Keymap bauen. Vorhandenen QMK-Stand und Toolchain beibehalten.
- [ ] Konkreten Build-Befehl dokumentieren, z. B. `qmk compile -kb <board/revision> -km piantor-dual-os`, mit dem tatsächlichen Board und Keymap-Namen.
- [ ] Flash-Anleitung für beide Hälften gemäß dem vorhandenen Board- und Split-Workflow angeben. Nicht voraussetzen, dass nur eine Hälfte geflasht werden muss; konkrete Notwendigkeit ermitteln. Kein automatisches Flashen.
- [ ] Keine `.uf2`/`.hex`-Artefakte versehentlich versionieren. Keine automatischen Commits oder Pushes. Vorhandene `.gitignore` beachten.

### Hardware-Abnahmetests (durch den Nutzer)

| Test | Erwartetes Ergebnis |
| --- | --- |
| Direkt an macOS anschließen | Mac-Profil automatisch aktiv |
| Direkt an Windows anschließen | Windows-Profil automatisch aktiv |
| KVM MAC → WIN und zurück | Passendes Profil, sofern USB-Neuerkennung möglich |
| Hyper/Tab + Enter/Cmd im MAC-Profil | Wechsel zu WIN, kein Tab/Enter/Modifier an Host |
| Dieselbe physische Combo im WIN-Profil | Wechsel zu MAC, genau einmal |
| Beide Tasten in umgekehrter Reihenfolge nahezu gleichzeitig drücken | Gleicher Wechsel |
| Beide Tasten länger halten | Kein Wechsel bei Tap-only-Implementierung |
| Einzelne Tap- und Hold-Funktionen beider Tasten | Verhalten wie im jeweiligen Original |
| Tab und Enter rasch nacheinander, normale Modifier-Kombinationen | Keine unbeabsichtigten Wechsel; ursprüngliche Funktionen bleiben nutzbar |
| Lower/Upper/Function/Hyper, Layer-Taps, Mod-Taps, Umlaute, Makros, Overrides | Keine Regression gegenüber den Originalprofilen |
| Profilwechsel bei aktiven Layern oder gehaltenen Tasten | Sichere Umschaltung, keine hängenden Modifier, kein falscher Key-Release |
| Manueller Wechsel und später OS-Callback | Manueller Override bleibt für laufende USB-Sitzung erhalten |
| Echte USB-Neuverbindung nach manuellem Wechsel | Automatische Erkennung wieder aktiv |
| KVM-Wechsel ohne USB-Neuerkennung | Manueller Wechsel funktioniert zuverlässig |
| Wiederholte Wechsel, Standby/Resume | Keine Reset-Schleife oder verlorene Split-Verbindung |
| Unbekanntes OS | Nutzbarer Fallback; manueller Wechsel verfügbar |
| Beide Tastaturhälften verwenden | Unveränderte Split-Funktion und Handedness |
| Piantor zusammen mit Ploopy am KVM | Beide funktionieren unabhängig; OS-Profile ggf. einzeln korrigierbar |

- [ ] Nur tatsächlich ausgeführte Tests als bestanden melden. Hardware-Tests, die Codex nicht durchführen kann, explizit offen lassen.

## 8. Abschlussbericht von Codex

- [ ] Tatsächliches Board, Original-Keymaps, neue Keymap und geänderte Dateien nennen.
- [ ] Unterschiede der Profile und deren technische Integration dokumentieren.
- [ ] Physische Umschalttasten, tatsächliche Keycodes, Combo-Fenster, Tap-only-Verhalten und Änderungspunkt für eine spätere alternative Combo nennen.
- [ ] Automatische Erkennung, manuellen Override, Fallback und USB-Sitzungsgrenzen erläutern.
- [ ] Build-Ergebnis, Warnungen, Firmware-Artefakt und Flash-Anleitung nennen.
- [ ] Fehlende Quellen, unvermeidbare Verhaltensänderungen, offene KVM-/Hardware-Tests und sonstige Blocker angeben.
- [ ] Keine Änderungen an Ploopy oder ZMK vornehmen.

## Referenzen

- QMK OS Detection (einschließlich KVM-Hinweisen): https://docs.qmk.fm/features/os_detection
- QMK Combos (Mod-/Layer-Tap, Tap-only, Referenzlayer): https://docs.qmk.fm/features/combo
- QMK Layers: https://docs.qmk.fm/feature_layers
- QMK Mod-Tap: https://docs.qmk.fm/mod_tap
- QMK Tap-Hold: https://docs.qmk.fm/tap_hold
- QMK Key Overrides: https://docs.qmk.fm/features/key_overrides
- QMK Split Keyboard: https://docs.qmk.fm/features/split_keyboard
- QMK EEPROM: https://docs.qmk.fm/feature_eeprom
- Schwesteraufgabe im Repository: `To-Do-Ploopy-Beides.md`

Die lokale QMK-Version und die vorhandenen Original-Keymaps sind für die konkrete Implementierung maßgeblich. Die aktuelle Online-Dokumentation kann von der lokalen Version abweichen.
