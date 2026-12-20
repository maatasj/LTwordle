# Žodinėlis

A Lithuanian 5-letter Wordle web game (`https://maatasj.github.io/LTwordle/web/`).

## Folder Structure
- `web/` — Static web page (`index.html`, `styles.css`, `app.js`)
- `src/` — Modular C11 console implementation (`main.c`, `wordle.h`, `wordle.c`, `utfConversion.h`, `utfConversion.c`)
- `assets/` — Lithuanian word lists, filtering script (`filterNwords.py`), and license (`COPYING.txt`)
- `reports/` — Cumulative team report (`report.md`)

## Running Locally

### Web Prototype (Stage 1)
Open `web/index.html` directly in any web browser (or serve the `web/` folder with a local HTTP server).

### Regenerating the Word List
To regenerate the 5-letter word list from `assets/lithuanian-words-list.txt`:
```bash
python3 assets/filterNwords.py
```

### Building & Running the C Module (Stage 2)
Compile from inside `src/` so the relative path `../assets/5-letter-lithuanian-words-list.txt` resolves correctly:

- **macOS / Linux:**
  ```bash
  cd src
  gcc -Wall -Wextra -std=c11 main.c utfConversion.c wordle.c -o wordle
  ./wordle
  ```
- **Windows (MinGW-w64):**
  ```bash
  cd src
  gcc -Wall -Wextra -std=c11 main.c utfConversion.c wordle.c -o wordle.exe
  .\wordle.exe
  ```
- **Windows (MSVC Developer Command Prompt):**
  ```bat
  cd src
  cl /W4 /std:c11 main.c utfConversion.c wordle.c /Fe:wordle.exe
  wordle.exe
  ```

## Modules Overview (`src/`)
- **`utfConversion.h` / `utfConversion.c`** — UTF-8 decoding/encoding, Windows console UTF-8 initialization (`initUtf8Console`), and Lithuanian/Latin/Cyrillic lowercasing helpers.
- **`wordle.h` / `wordle.c`** — Dictionary file sizing, word counting, dynamic word-list loading, guess evaluation (`compareWords`), and word membership validation (`isWord`).
- **`main.c`** — Entry point linking both modules to run the 6-attempt Wordle console game loop.

## Reports & Deployment
- **Cumulative Report:** `reports/report.md` (Stage 1 & Stage 2)
- **Live Web Page:** https://maatasj.github.io/LTwordle/web/
- **Repository:** https://github.com/maatasj/LTwordle