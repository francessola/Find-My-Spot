# Find My Spot

**Smart University Parking Availability System**

C | raylib | UPRM | INGE 3016

## Project Overview

Find My Spot is a university parking availability simulation developed by six students at the University of Puerto Rico at Mayagüez (UPRM) as part of the Algorithms and Programming course.

Our goal is to simplify the process of finding available parking spaces by providing a clear, accessible representation of parking occupancy.

The project consists of a C-based simulation that manages individual parking spaces using two-dimensional arrays, modular functions, and file operations.

Two application versions are available:

- **Console Version:** A menu-driven interface for managing parking spaces and viewing occupancy statistics.
- **Graphical Version:** An interactive graphical user interface developed using raylib.

Both versions share the same parking management functions and data file.

## Application Preview

![Find My Spot Graphical Interface](assets/screenshots/dashboard.png)

## Project Objectives

- Develop a functional parking availability simulation using C.
- Represent parking spaces using two-dimensional arrays.
- Track individual parking spaces as available or occupied.
- Implement functions to occupy and release parking spaces.
- Display parking occupancy and availability summaries.
- Load and save parking information using files.
- Develop an interactive graphical interface using raylib.
- Practice collaborative software development using Git and GitHub.
- Explore future sensor-based occupancy detection.

## Core Features — Phase 1

### Parking Map

The simulation represents 40 parking spaces using a 5 × 8 two-dimensional matrix.

- `[ ]` Available
- `[X]` Occupied

### Occupy and Release Parking Spaces

Users can update the status of individual parking spaces through a menu-driven interface.

Input validation prevents invalid parking coordinates and duplicate operations.

### Parking Availability Summary

The application displays:

- Total parking spaces.
- Available parking spaces.
- Occupied parking spaces.
- Occupancy percentage.

### File Management

Parking information is loaded from `mapa.txt` and saved when exiting the application.

If valid parking data cannot be loaded, the simulation initializes an empty parking map.

## Graphical Interface — Phase 2

The graphical version extends the original C simulation using raylib without replacing the core parking management functions.

### Interactive Parking Map

- Graphical representation of 40 parking spaces.
- Green spaces indicate availability.
- Red spaces indicate occupancy.
- Individual parking space selection using the mouse.
- Visual highlighting of the selected space.

### Parking Dashboard

- Total parking spaces.
- Available and occupied space counters.
- Dynamic occupancy percentage.
- Visual occupancy progress bar.
- Statistics updated immediately after parking operations.

### Graphical Controls

| Control | Description |
|---|---|
| Occupy Space | Marks the selected space as occupied. |
| Release Space | Marks the selected space as available. |
| Save Map | Saves the current parking information. |
| Exit | Saves the parking information and closes the application. |

The interface also provides operation feedback, color-coded status messages, custom typography, and a resizable application window.

## System Design

The system uses a two-dimensional integer array to represent individual parking spaces.

- `0` represents an available space.
- `1` represents an occupied space.

The parking management logic is separated from the user interface. Both application versions reuse the functions implemented in `operaciones.c`.

The console version uses text-based interaction, while the graphical version uses raylib to display and interact with the same simulation.

Both versions use `mapa.txt` for persistent parking information, allowing changes saved in one version to be loaded by the other.

## Project Structure

```text
Find-My-Spot/
├── assets/
│   └── fonts/
│       ├── Inter-Regular.otf
│       ├── Inter-Bold.otf
│       └── LICENSE.txt
├── documentation/
│   ├── Fase 1_ Find My Spot.pdf
│   └── README.md
├── src/
│   ├── main.c
│   ├── operaciones.c
│   ├── parqueo.h
│   ├── visualizacion.c
│   └── gui.c
├── .gitignore
├── Makefile
└── README.md
```

### Source Files

| File | Responsibility |
|---|---|
| `main.c` | Console menu, input validation, and program control. |
| `operaciones.c` | Parking operations, statistics, and file management. |
| `parqueo.h` | Shared constants and function declarations. |
| `visualizacion.c` | Console parking map and statistics visualization. |
| `gui.c` | Graphical interface, mouse interaction, and visual components. |
| `Makefile` | Compilation and execution commands. |

## Technologies

**Core Development — Phase 1**

- C
- Two-Dimensional Arrays
- Functions and Modular Programming
- Pointers
- File I/O
- Command Line Interface
- Git & GitHub

**Graphical Interface — Phase 2**

- C
- raylib 5.5
- Interactive Parking Visualization
- Mouse Event Handling
- Graphical Controls and Dashboard Components
- Inter Typography

**Development Environment**

- GCC
- GNU Make
- Linux / WSL
- Visual Studio Code

## Installation and Usage

### Requirements

- GCC
- GNU Make
- Git
- Linux or Windows Subsystem for Linux (WSL)

The graphical version additionally requires:

- raylib 5.5
- pkg-config
- A graphical environment, such as WSLg when using WSL.

### Clone the Repository

```bash
git clone https://github.com/francessola/Find-My-Spot.git
cd Find-My-Spot
```

### Install Development Tools

For Ubuntu or Debian-based environments:

```bash
sudo apt update
sudo apt install -y build-essential git pkg-config cmake
```

### Install raylib

The graphical version was developed using raylib 5.5.

Install raylib by following the official installation instructions:

https://github.com/raysan5/raylib/wiki

Verify the installation:

```bash
pkg-config --modversion raylib
```

The console version does not require raylib.

### Build and Run the Console Version

```bash
make console
make run
```

### Build and Run the Graphical Version

```bash
make gui
make run-gui
```

Run the application from the repository root to ensure that the graphical assets and parking data file can be located