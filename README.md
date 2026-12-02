# TEHOS

A TEHOS egy saját fejlesztésű, 64 bites, x86-64 architektúrára készülő operációs rendszer-kísérlet. A projekt célja egy saját kernel, szöveges konzol és parancsértelmező fokozatos felépítése.

A projekt fejlesztés alatt áll. A funkciók, a hardvertámogatás és a futtathatóság változhat; jelenleg elsősorban kísérleti, oktatási és OSDev célokat szolgál.

## Funkciók és komponensek

- 64 bites x86-64 kernelindítás
- Saját szöveges konzol és terminál
- Saját parancsértelmező (TShell)
- Alkalmazáskezelési alapok
- Billentyűzet- és hangkezelési komponensek

A funkciók teljessége és stabilitása nem garantált.

## Projektstruktúra

```text
TEHOS/
├── boot/       # Indítókód, GRUB-konfiguráció és linker script
├── system/     # Kernel, konzol, terminál, parancsértelmező és alkalmazások
├── tehlibs/    # Alacsony szintű rendszerkönyvtárak
└── Makefile    # Fordítási és futtatási célok
```

## Fordítási környezet

A jelenlegi `Makefile` az alábbi eszközökre és környezetre épít:

- **Linux** – a Makefile parancsai POSIX/Linux környezetet feltételeznek.
- **GNU Make** – a buildcélok futtatásához.
- **NASM** – az assembly bootkód ELF64 objektummá fordításához.
- **G++ (GNU Compiler Collection)** – C++17 kód fordításához, 64 bites freestanding beállításokkal.
- **GNU Binutils / `ld`** – a kernel linkeléséhez.
- **GRUB és `grub-mkrescue`** – a Multiboot indítható ISO összeállításához.
- **xorriso** – a `grub-mkrescue` által használt ISO-készítő eszköz.
- **QEMU x86-64** (`qemu-system-x86_64`) – emulált futtatáshoz.

A fordító jelenleg a rendszer `g++` parancsa, nem külön megadott cross-compiler. A projekt ezért a helyi fordító és binutils kompatibilitásától is függ.

### Ubuntu / Debian alapú rendszeren

A szükséges csomagok telepítésének kiindulópontja:

```bash
sudo apt update
sudo apt install build-essential nasm grub-pc-bin grub-common xorriso qemu-system-x86
```

A QEMU `run` és `log` célja ALSA hang-backendet kér. Ha a rendszereden nincs ALSA-támogatás, a QEMU indítási parancsát vagy a hang-backendet a saját környezetedhez kell igazítani.

## Fordítás és futtatás

A projekt gyökérkönyvtárában:

```bash
make
```

Ez a `myos.iso` lemezképet készíti el.

QEMU-ban történő indítás:

```bash
make run
```

Részletesebb QEMU hibakeresési napló készítése:

```bash
make log
```

A generált objektumok és ISO-fájlok törlése:

```bash
make clean
```

A `make log` a QEMU naplóját `qemu.log` néven írja a projekt könyvtárába.

## Licenc

A TEHOS a **GNU General Public License v3.0 (GPL-3.0)** feltételei szerint kerül közzétételre. A licenc teljes szövegét a repository gyökerében található `LICENSE` fájl tartalmazza.

## Közreműködés

A projekt aktív fejlesztés alatt áll. Hibajelentések, ötletek és fejlesztési javaslatok GitHub Issue formájában küldhetők.
