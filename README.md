# 📚 Library Records Manager (C++ Project)

A **console-based Library Records Manager** written in **C++17**.  
It demonstrates object-oriented design, operator overloading/streaming, input validation, and file-based persistence for a small library system.

> This repository intentionally contains **no references to any institution**. It is prepared for public portfolio use.

---

## ✨ What it Does

- Manage **publications** (books, magazines, etc.) with common behaviors via a `Streamable` interface
- Add and remove items, **check-out** and **return** items
- **Search and select** publications with a selector utility
- Persist and reload records from plain text files (e.g., `LibRecs.txt`)
- Menu-driven UI with robust input validation and clear error handling

---

## 🧩 Key Components (OOP Design)

- `Streamable` (abstract): stream operators & polymorphic IO
- `Publication`: base type for library items (title, ref#, on-loan, etc.)
- `Book`: specialized `Publication` holding author, etc.
- `Date`: safe date type with validation
- `Menu`: console menu helper (prompting, selection)
- `PublicationSelector`: interactive selection list helper
- `LibApp`: the application controller (menus + actions)
- `Utils`: input helpers and utilities

---

## 📂 Project Structure

```
ops244/
├── Book.cpp / Book.h
├── Date.cpp / Date.h
├── Lib.h
├── LibApp.cpp / LibApp.h
├── LibAppMain.cpp            # main() for the full app
├── LibAppMain_prof.cpp       # optional/alternative main
├── Menu.cpp / Menu.h
├── Publication.cpp / Publication.h
├── PublicationSelector.cpp / PublicationSelector.h
├── Streamable.cpp / Streamable.h
├── Utils.cpp / Utils.h
├── pubSel_Tester.cpp         # tester for PublicationSelector
├── LibRecs.txt               # sample data (full)
├── LibRecsSmall.txt          # sample data (small)
├── origLibRecs*.txt          # originals / backups
```

---

## 🛠 Requirements

- **C++17** compiler (e.g., GCC 9+, Clang 10+, MSVC 2019+)
- A terminal/console environment

Check your compiler:
```bash
g++ --version
```

Install (examples):
- **Ubuntu/Debian**
  ```bash
  sudo apt update && sudo apt install build-essential
  ```
- **macOS (Homebrew)**
  ```bash
  brew install gcc
  ```
- **Windows (MSYS2/MinGW)**
  - Install MSYS2, then:
    ```bash
    pacman -S mingw-w64-ucrt-x86_64-gcc
    ```

---

## ⚙️ Build

From the `ops244/` folder, compile with C++17:

**Build the full Library App**
```bash
g++ -std=cpp17 -Wall -Wextra -O2   LibAppMain.cpp LibApp.cpp   Book.cpp Publication.cpp Streamable.cpp   PublicationSelector.cpp Menu.cpp Date.cpp Utils.cpp   -o libApp
```

**Build the PublicationSelector tester (optional)**
```bash
g++ -std=cpp17 -Wall -Wextra -O2   pubSel_Tester.cpp   PublicationSelector.cpp Publication.cpp Streamable.cpp   Menu.cpp Date.cpp Utils.cpp Book.cpp   -o pubsel_test
```

> You may also compile with a wildcard (platform-dependent):  
> `g++ -std=cpp17 -Wall -Wextra -O2 *.cpp -o libApp`  
> If both `LibAppMain.cpp` and `LibAppMain_prof.cpp` exist, pick one `main` source to avoid duplicate symbols.

---

## ▶️ Run

Ensure a records file (e.g., `LibRecs.txt`) is present in the working directory.

```bash
./libApp
```

You should see a **menu-driven** interface, with options to manage publications, check items out/in, and save changes.

---

## 💾 Data Files

- `LibRecs.txt` / `LibRecsSmall.txt`: current records
- `origLibRecs*.txt`: sample originals to reset from
- Text format enables easy diffing and version control

Tip: Keep a clean copy of your original data in case you want to **reset state** during testing.

---

## 🧪 Sample Outputs

- `correct_output.txt`: example of an expected run
- `student_output.txt`: captured output for comparison
- `diff.txt` / `errors.txt`: diagnostics when comparing outputs

---

## 🚀 Future Improvements

- Migrate to **JSON or SQLite** for stronger persistence
- Add **search by title/author** filters and pagination
- Introduce **unit tests** (e.g., Catch2) for core classes
- Add **colorized UI** and keyboard shortcuts
- Provide a **CMake** build for portability

---

## 🧑‍💻 Author

Developed by **Avinav**.  
This repository is prepared for public portfolio display (no institutional references).

---

## 📄 License

Released under the **MIT License**. See [`LICENSE`](./LICENSE) for details.
