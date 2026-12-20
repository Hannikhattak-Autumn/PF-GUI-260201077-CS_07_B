# Pixel Art Gallery Card — Lighthouse at Night

Programming Fundamentals C++ GUI Assignment rendering an original **24×24** pixel artwork (**10 distinct colors**) with a 5-box gallery card layout, dynamic pixel counting, color legend, and summary statistics.

## Student Details
- **Name:** Hania Khalid
- **Roll / Registration No:** 260201077
- **Section:** CS_07(B)
- **Card Label:** Card #01
- **Repository:** `PF-GUI-260201077-CS_07_B`

## Artwork & Advanced Tier Details
- **Title:** Lighthouse at Night
- **Theme:** Coastal Night Gallery (`24x24` Color-by-Number)
- **Grid Size:** `24 × 24` (`576` total cells)
- **Palette Size:** `10` distinct colors (codes `0`–`9`, including background code `0`)

| Code | Color Name | RGB |
| :---: | :--- | :--- |
| `0` | Midnight Sky (Background) | `(11, 19, 43)` |
| `1` | Starlight Yellow | `(253, 230, 138)` |
| `2` | Beam Gold | `(245, 158, 11)` |
| `3` | Tower White | `(241, 245, 249)` |
| `4` | Signal Red | `(220, 38, 38)` |
| `5` | Slate Stone | `(100, 116, 139)` |
| `6` | Basalt Cliff | `(51, 65, 85)` |
| `7` | Deep Ocean | `(29, 78, 216)` |
| `8` | Wave Cyan | `(56, 189, 248)` |
| `9` | Warm Ember | `(234, 88, 12)` |

## GUI Library & Build Tools
- **GUI Library:** [raylib](https://www.raylib.com/) `6.2` (statically linked — no extra DLLs required)
- **Compiler:** `w64devkit 2.10.1` (`g++ 16.2.0`, 64-bit) located at `C:\raylib\w64devkit\bin\g++.exe`

## Build & Run Command (Windows)
From the repository folder:

```powershell
C:\raylib\w64devkit\bin\g++.exe main.cpp -o lighthouse.exe -std=c++17 -O2 -Wall -Wextra -IC:\raylib\raylib\src -LC:\raylib\raylib\src -lraylib -lopengl32 -lgdi32 -lwinmm -static -mwindows
.\lighthouse.exe
```

*(Press `S` while the window is open to re-save a screenshot as `output.png`.)*

## Files Included
- `main.cpp` — Complete C++ source code (uses only PF concepts: variables, `std::string`, 1D & 2D arrays, loops, `if`/`else`, `switch`, and simple functions; no OOP, custom structs, pointers, recursion, or STL containers).
- `lighthouse.exe` — Compiled, statically linked standalone executable.
- `output.png` — Screenshot of the rendered Pixel Art Gallery Card window.
- `README.md` — Project documentation, build command, and student details.

## Output Preview
![Lighthouse at Night Pixel Art Gallery Card](output.png)
