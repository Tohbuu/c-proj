# C Beginner Project Picker

This single C program combines the beginner projects into one menu-driven app with a styled ncurses terminal interface.

## What this teaches

- Functions and code reuse
- Input validation with `fgets` and `sscanf`
- `switch`-based menus
- Loops, arrays, and simple game logic
- Random numbers and time functions
- A cleaner terminal UI with colors and boxed menu output
- Arrow-key navigation for the main menu
- A graphical ASCII landing screen

## Build

This program uses `ncurses` for the menu UI. Build with:

```bash
gcc main.c -o c-project-picker -lncurses
```

## Run

```bash
./c-project-picker
```

## Controls

- Use the up and down arrow keys to move through the menu.
- Press Enter to launch the selected project.
- Press `q` to quit from the main menu.

## Visual enhancements

- The main menu now shows an ASCII banner, a boxed menu area, and a footer status bar.
- Each project still pauses after completion so you can read output before returning to the menu.

## Menu options

- Simple Calculator
- Tic-Tac-Toe
- Number Guessing Game
- Digital Clock

## Note about the clock

The digital clock runs for 10 seconds inside the menu so you can return to the picker afterward.

## UI behavior

- The screen clears between views for a cleaner experience.
- Each project pauses briefly at the end so you can read the result before returning to the menu.