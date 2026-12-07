# Ploppy A+

### Ploppy umgedreht
- https://github.com/bleys43/ploopy_aplus_qmk_firmware/tree/ploopyco/a%2B/keyboards/ploopyco/aplus/keymaps/bleys43-top-knobs
- https://www.reddit.com/r/ploopy/comments/1w4s42l/%C9%90_my_upsidedown_a/

Für Builds der 180-Grad-Keymap kannst du von jedem Verzeichnis aus Folgendes ins Terminal kopieren:

SOURCE_DIR='/Users/g/Library/Mobile Documents/com~apple~CloudDocs/!Docs iCloud/qmk-icloud'
QMK_DIR='/private/tmp/ploopy-qmk-build'
TOOLCHAIN_DIR='/private/tmp/arm-gnu-toolchain-root/bin'

rsync -a "$SOURCE_DIR/ploopy-mac-180/" "$QMK_DIR/keyboards/ploopyco/aplus/keymaps/ploopy-mac-180/" &&
PATH="$TOOLCHAIN_DIR:$PATH" make -C "$QMK_DIR" SKIP_GIT=yes ploopyco/aplus/rev2_001:ploopy-mac-180 &&
cp "$QMK_DIR/ploopyco_aplus_rev2_001_ploopy-mac-180.uf2" "$SOURCE_DIR/"

Der Homebrew-Compiler unter `/opt/homebrew/bin/arm-none-eabi-gcc` enthält keine ARM-C-Standardbibliothek und verursacht den Fehler bei `#include_next <stdint.h>`. Der Befehl verwendet deshalb das vollständige ARM-Toolchain unter `/private/tmp/arm-gnu-toolchain-root/bin`.

Die Build-Umgebung liegt derzeit unter `/private/tmp`. Wenn macOS sie später löscht, muss sie erneut eingerichtet werden.
