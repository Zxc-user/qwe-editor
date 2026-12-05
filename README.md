# qwe-editor

A minimalist console text editor (IDE) for Linux/Arch Linux, written in pure C99.
This project is built from scratch without heavy third-party libraries (like ncurses) to deeply study the system POSIX API, raw terminal interface construction, efficient data structure management, and custom everyday usage.

## Core Features

* **Multi-window Tiling Interface**: 
  * Left panel: Interactive **file tree** for project navigation.
  * Top panel: **Tabs** for fast switching between open files.
  * Full hybrid support: Control via keyboard and **mouse clicks**.
* **3 Control Modes (Modal Editing)**:
  * **Graphical-style mode**: Standard control using familiar shortcuts (similar to VS Code).
  * **Full keyboard mode**: Advanced high-speed code navigation purely from the keyboard.
  * **Editing mode without explicit input**: Interaction with code without direct character entry (protection against accidental edits, macro usage, and structural control).
* **Visual Word-Wrapping**: Smart line wrapping. If a line exceeds the screen width, it drops down **only visually**, keeping its integrity in memory as a single line.
* **Code Folding**: Ability to visually collapse logical blocks (functions, loops, conditions) into a single line for better readability.
* **Syntax Highlighting**: Native syntax coloring for clear code structure.
* **Compiler Integration**: Build and run the current file on the fly with a single hotkey.
* **Customization**: Support for a custom configuration file to tune hotkeys, themes, and editor behavior.

## Low-level Core

* **Raw Mode**: The terminal is reconfigured via `termios` (disabling `ECHO`, `ICANON`, `ISIG`, `IXON`). Byte-by-byte input is processed instantly.
* **SGR Mouse Tracking**: Mouse handling using the `1006h` protocol. Capturing and parsing ESC sequences to determine exact click coordinates in the UI.
* **Text Architecture**: A hybrid **Paged Gap Buffer** on the lower level to ensure instant $O(1)$ insert and delete operations without micro-freezes on large files.

## Build & Run

The project is compiled using a strict `Makefile` with `-Wall -Wextra -pedantic -std=c99` flags.

```bash
# Build and run the project
make run

# Clean build artifacts
make clean
```

## License
GNU GPL v3 (GNU General Public License v3)
