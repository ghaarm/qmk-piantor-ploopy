# Piantor Pro: macOS und Windows in einer QMK-Keymap

Diese Keymap kombiniert die kabelgebundene macOS-Keymap `piantor_colemak` mit `piantor_win` für das lokale Board `beekeeb/piantor_pro` (QMK-Stand `08c662f286`). Die Originale bleiben unverändert. Die Bluetooth-Piantor mit ZMK ist nicht betroffen.

## Bedienung und Erkennung

- Startprofil ist macOS. Der stabile QMK-OS-Callback wählt macOS oder Windows; bei Linux, iOS und unklarer Erkennung bleibt das aktuelle Profil aktiv.
- **Hyper/Tab + Enter/Cmd** liegen beide auf der linken Hälfte: Matrix `(0,0)` und `(3,5)`. Beide innerhalb von **50 ms** drücken und innerhalb der vorhandenen Tap-only-Haltefrist von **150 ms** wieder loslassen. Die Reihenfolge ist egal. Der Profilwechsel erfolgt einmalig, sobald beide Tasten frei sind. Es werden kein Tab, Enter oder Modifier für die Combo an den Host gesendet.
- Die Combo nutzt die tatsächlichen Keycodes der Originale: Mac `MT(MOD_HYPR, KC_TAB)` + `MT(MOD_LGUI, KC_ENT)`; Windows `LT(_WIN_HYPR, KC_TAB)` + `CTL_ENT`. Einzelne Tap- und Hold-Funktionen sowie die beiden Layer-Tasten bleiben wie im jeweiligen Original.
- Nach manuellem Wechsel haben spätere OS-Callbacks bis zu einer erkennbaren USB-Neuinitialisierung keinen Einfluss. Nach einer neuen USB-Sitzung wird wieder automatisch erkannt. Reines Standby/Resume hebt den manuellen Wechsel nicht auf. Falls der UGREEN-KVM die USB-Verbindung unverändert emuliert, bleibt die manuelle Umschaltung nötig.
- Die Kombination ist in `keymap.c` über `os_toggle_mac[]` und `os_toggle_win[]` zentral definiert. Die Alternative aus den beiden Layer-Tasten ist nicht aktiviert.

## Technische Zusammenführung

| Bereich | macOS-Original | Windows-Original | Gemeinsame Keymap |
| --- | --- | --- | --- |
| Base | Colemak; Hyper als Mod-Tap, Enter als GUI-Mod-Tap | Colemak; Hyper als Layer-Tap, Enter/Ctrl als eigener Keycode | Getrennte Base-Layer, Belegungen übernommen |
| Weitere Layer | Lower, Upper | Lower, Upper, Hyper | Getrennte OS-Layer; keine Rückfallbelegung aus dem anderen Profil |
| Tapping | 125/200/250 ms je nach Taste, eigene Quick-Tap-Werte | global 150 ms, eigener Hold-Hook | Hooks richten sich nach aktivem Profil |
| Makros/Combos | Keine bestehende Combo; Mac-spezifische Mod-Taps und Overrides | Q+W-E-Mail, X+C-Leader, Windows-Makros und Overrides | Vorhandene Aktionen nur im jeweiligen Profil aktiv |
| Unicode | macOS Hex Input | WinCompose | RAM-Modus folgt dem Profil, ohne EEPROM-Schreiben beim Wechsel |
| Split | GP17-Handedness, Serial Full Duplex, Master Left | gleich | unverändert; eine UF2 für beide Hälften |

Key Overrides sind auf die Layer ihres Ursprungsprofils begrenzt. Die Windows-Strings aus `private.h` werden wie bisher geladen, falls die Datei im neuen Keymap-Ordner oder im benachbarten `piantor_win`-Ordner liegt. Die Datei wird nicht versioniert.

Zwei QMK-Optionen sind nur global verfügbar: Die gemeinsame Firmware übernimmt `MK_KINETIC_SPEED` und die Modifier-Neutralisierung aus `piantor_win`. Dadurch kann sich das Mousekey-Scrollgefühl im Mac-Profil gegenüber `piantor_colemak` ändern. Das ist am Gerät zu prüfen; die vorhandenen Tastenbelegungen und Makros wurden nicht daraufhin geändert. Es wurde keine LED-Anzeige ergänzt, da die Piantor hier keine aktive RGB- oder OLED-Konfiguration hat.

## Build und Flash

Mit dem vorhandenen QMK-Checkout und der vollständigen ARM-Toolchain:

```sh
SOURCE_DIR='/Users/g/Library/Mobile Documents/com~apple~CloudDocs/!Docs iCloud/qmk-icloud'
QMK_DIR=/Users/g/qmk_firmware
rsync -a "$SOURCE_DIR/piantor-dual-os/" "$QMK_DIR/keyboards/beekeeb/piantor_pro/keymaps/piantor-dual-os/"
PATH='/Users/g/Library/Application Support/qmk/bin':$PATH make -C "$QMK_DIR" SKIP_GIT=yes beekeeb/piantor_pro:piantor-dual-os
```

Der Build erzeugt `$QMK_DIR/beekeeb_piantor_pro_piantor-dual-os.uf2`; die hier gebaute UF2 liegt zusätzlich im Root dieses Repositories und ist durch `.gitignore` ausgeschlossen. **Es wurde nicht geflasht.** Für beide RP2040-Hälften dieselbe UF2 verwenden: jeweils stromlos machen, die BOOT-Taste der Hälfte beim Anschließen per USB halten und die UF2 auf das angezeigte `RPI-RP2`-Laufwerk kopieren. Danach beide Hälften wieder verbinden und den Host an die linke Master-Hälfte anschließen. `SPLIT_HAND_PIN` bestimmt weiterhin links/rechts; getrennte Links-/Rechts-Binaries sind nicht nötig.

`OS_DETECTION_KEYBOARD_RESET` und `OS_DETECTION_SINGLE_REPORT` bleiben aus. Erst Hardwaretests können zeigen, ob der KVM einen USB-Neuaufbau auslöst oder eine der Optionen sinnvoll wäre.

## Offene Hardwaretests

- Direkt an macOS/Windows anschließen; KVM in beide Richtungen; unbekanntes OS.
- Combo in beiden Profilen und beiden Druckreihenfolgen, kurze und lange Chords, normale schnelle Tab-/Enter-Folge, alle einzelnen Tap-/Hold-Funktionen.
- Lower/Upper/Hyper, Umlaute, Makros, Overrides, One-Shots und beide Tastaturhälften auf hängenbleibende oder falsche Eingaben prüfen.
- Verspäteter OS-Callback nach manuellem Wechsel, echte USB-Neuverbindung, Standby/Resume und gleichzeitiger Betrieb mit dem Ploopy.
