# Ploopy A+ rev2_001: macOS und Windows

Diese Keymap kombiniert `ploopy-mac-180` und `ploopy-win-180` für `ploopyco/aplus/rev2_001` im lokalen Ploopy-QMK-Fork (`ed6bc423`). Die Original-Keymaps bleiben unverändert. VIA und die bestehende EEPROM-Belegung bleiben erhalten; die Profilauswahl wird nur im RAM gespeichert.

## Bedienung

- Beim Start ist macOS aktiv: RGB aus. Nach stabiler USB-Erkennung schaltet Windows automatisch auf das Windows-Profil: beide RGBLight-LEDs leuchten statisch rot.
- Ein Druck auf das **horizontale** Scrollrad (Matrix `0,6` nach der 180°-Drehung) wechselt sofort das Profil. Loslassen löst nichts aus. Auch eine gespeicherte VIA-Belegung kann diesen physischen Klick nicht umbelegen.
- Der manuelle Wechsel hat bis zu einer erkennbaren neuen USB-Initialisierung Vorrang vor späteren Erkennungs-Callbacks. Bei einer neuen Initialisierung wird die Erkennung zurückgesetzt. Standby/Resume allein löscht den manuellen Wechsel nicht.
- Bei `OS_UNSURE`, Linux und iOS bleibt das aktuelle Profil aktiv. Nach einem Kaltstart ohne Erkennung ist das macOS-Profil aktiv.

## Unterschiede zu den Originalen

| Bereich | macOS-Original | Windows-Original | Neue Keymap |
| --- | --- | --- | --- |
| Grundtasten, Modifier, Layer | Identisch | Identisch | Identisch außer Klick auf Matrix `0,6` |
| Horizontaler Rad-Klick | Drag-Scroll | Drag-Scroll | Profilwechsel ohne Mausklick |
| Gesten: Desktopwechsel, Redo | Von OS-Erkennung abhängig | Von OS-Erkennung abhängig | Vom aktiven Profil abhängig; Copy/Paste/Cut/Undo und Mediensteuerung wie bisher |
| Drag-Scroll-Teilung H/V | 24/24 | 6/6 | 24/24 bzw. 6/6 zur Laufzeit |
| Drag-Scroll-Beschleunigung | Im Keymap-Hook vorhanden | Nicht vorhanden | Nur im Mac-Profil vorhanden |
| Wheel-Scroll-Reports | macOS: Low-Res | Windows: Hi-Res | Wie bisher, nach aktivem Profil |
| DPI/CPI, Scrollschwellen, Richtung, Drag-Lock | Gleiche Werte und Logik | Gleiche Werte und Logik | Übernommen; Zwischenspeicher beim Profilwechsel geleert |
| RGB | Aus, kurze Statusblitze | Aus, kurze Statusblitze | Mac aus, Windows dauerhaft rot; Statusblitze entfallen |

Der bisherige horizontale Rad-Klick als Drag-Scroll-Taste entfällt. Im linkshändigen Layer war Matrix `0,6` zuvor `MS_BTN5`, im Control-Layer die Umschaltung auf vertikale Pfeiltasten; auch dort übernimmt dieser physische Klick den Profilwechsel. Die Rad-Drehfunktion selbst bleibt gleich. Die oberen rechten Tasten für Scroll-Lock/Bootloader und Rechtsklick sowie der vertikale Rad-Klick für Enter bleiben erhalten. Es gibt keine zusätzlichen Key Overrides.

Das High-Res-Scroll-Multiplier des QMK-Pointing-Device wird beim Initialisieren festgelegt. Die gemeinsame Firmware verwendet deshalb den Windows-Wert `10`; macOS verwendet weiterhin Low-Res-Rad-Ticks und nutzt diesen Wert nicht. Die Ploopy-Drag-Scroll-Teilung wird dagegen im Board-Hook bei jedem Report dynamisch aus dem aktiven Profil gelesen.

## Bauen und Flashen

Mit dem lokalen Ploopy-Fork und einer vollständigen ARM-Toolchain:

```sh
QMK_DIR=/Users/g/.local/share/ploopy-qmk-build
SOURCE_DIR='/Users/g/Library/Mobile Documents/com~apple~CloudDocs/!Docs iCloud/qmk-icloud'
rsync -a "$SOURCE_DIR/ploopy-dual-os-180/" "$QMK_DIR/keyboards/ploopyco/aplus/keymaps/ploopy-dual-os-180/"
PATH='/Users/g/Library/Application Support/qmk/bin':$PATH make -C "$QMK_DIR" SKIP_GIT=yes ploopyco/aplus/rev2_001:ploopy-dual-os-180
```

Der Build erzeugt `$QMK_DIR/ploopyco_aplus_rev2_001_ploopy-dual-os-180.uf2`. Die hier gebaute Datei liegt außerdem im Root dieses Repositories. Zum Flashen den Ploopy in den RP2040-Bootloader versetzen (laut Board-Info: untere linke Taste beim Einstecken halten) und die UF2-Datei auf das angezeigte `RPI-RP2`-Laufwerk kopieren. **Es wurde nicht geflasht.** Die Datei ist durch `.gitignore` vom Git-Commit ausgeschlossen.

## Auf echter Hardware noch zu prüfen

- Direkt an macOS/Windows: Profil, Gesten, Scrollrichtung, Drag-Lock und RGB.
- UGREEN-KVM in beide Richtungen: Ob der Switch eine neue USB-Initialisierung auslöst. Wenn er die USB-Sitzung unverändert emuliert, bleibt das manuell gewählte Profil aktiv.
- Manueller Wechsel vor einem verspäteten OS-Callback, wiederholte Wechsel, Standby/Resume und gehaltene Tasten/Mausbuttons.

`OS_DETECTION_KEYBOARD_RESET` und `OS_DETECTION_SINGLE_REPORT` sind bewusst nicht aktiviert. Der lokale Fork unterstützt beide Optionen; ob ein Reset beim konkreten KVM nötig und zuverlässig ist, lässt sich erst mit Hardware prüfen.
