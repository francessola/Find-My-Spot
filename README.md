# Find My Spot

**Smart University Parking Availability System**

## Project Overview

Find My Spot is a university parking availability system developed by six students at the University of Puerto Rico at Mayagüez (UPRM) as part of the Algorithms and Programming course.

Our goal is to simplify the process of finding available parking spaces by providing a clear, accessible representation of parking occupancy.

The project begins with a C-based simulation that manages individual parking spaces using two-dimensional arrays and file operations.

Following the completion of the core simulation, the team plans to develop an interactive graphical user interface (GUI) using **raylib**, a C-compatible graphics library.

Future developments may include sensor-based occupancy detection, automated updates, and additional parking management capabilities.

## Project Objectives

- Develop a functional parking availability simulation using C.
- Represent parking spaces using two-dimensional arrays.
- Track individual parking spaces as available or occupied.
- Implement functions to occupy and release parking spaces.
- Display parking occupancy and availability summaries.
- Load and save parking information using files.
- Develop an interactive graphical interface using raylib.
- Explore future sensor-based occupancy detection.
- Practice collaborative software development using Git and GitHub.

## Core Features — Phase 1

### Parking Map

Display individual parking spaces using a two-dimensional matrix.

- `[ ]` Available
- `[X]` Occupied

### Occupy and Release Parking Spaces

Update the status of individual parking spaces through a menu-driven interface.

### Parking Availability Summary

Display the total number of available and occupied parking spaces, including the occupancy percentage.

### File Management

Load the parking map from a file and save changes when exiting the application.

## System Design

The system uses a two-dimensional integer array to represent individual parking spaces.

- `0` represents an available space.
- `1` represents an occupied space.

During the first development phase, users interact with the simulation through a console menu to view the parking map, update individual spaces, and review parking availability.

During the second development phase, the team plans to introduce a graphical interface using raylib.

The GUI will provide a visual representation of parking spaces and allow users to interact with the simulation through graphical controls.

The initial implementation uses simulated or manually updated occupancy information rather than automatic vehicle detection.

## Technologies

**Core Development — Phase 1**

- C
- Two-Dimensional Arrays
- File I/O
- Command Line Interface
- Git & GitHub

**Graphical Interface — Phase 2 (Planned)**

- C
- raylib
- Interactive Parking Visualization
- Graphical Controls and Dashboard Components

**Future Exploration**

- Ultrasonic Sensors
- Sensor Data Processing
- Automated Occupancy Detection
- Web-Based Interface (HTML, CSS, JavaScript)

## Development Roadmap

### Phase 1 — C Programming Foundation

- [ ] Define parking matrix and shared functions
- [ ] Load parking map from file
- [ ] Display parking map in the console
- [ ] Occupy parking spaces
- [ ] Release parking spaces
- [ ] Calculate availability summary
- [ ] Save parking map
- [ ] Integrate and test all functions

### Phase 2 — Graphical User Interface (raylib)

- [ ] Configure raylib for the project
- [ ] Design the main application window
- [ ] Create a graphical parking layout
- [ ] Display individual parking spaces visually
- [ ] Implement mouse interaction with parking spaces
- [ ] Connect graphical controls to the C simulation
- [ ] Display parking availability statistics
- [ ] Integrate and test the GUI

### Phase 3 — Sensor Integration (Future Exploration)

- [ ] Research ultrasonic sensor requirements
- [ ] Develop a basic occupancy detection prototype
- [ ] Process sensor readings
- [ ] Explore communication between sensors and the main system

### Future Development

- Parking occupancy analytics and peak-hour visualization
- Support for multiple parking areas
- Automated occupancy updates
- Web-based access
- Optional premium features, potentially including parking reservations

Future features are exploratory and are not guaranteed deliverables for the initial course project.

## Team Collaboration

Find My Spot is developed by a team of six students.

Development tasks are managed through GitHub Issues and GitHub Projects.

The project follows a collaborative workflow in which team members work on separate branches and submit Pull Requests for review.

### Contribution Workflow

1. Review the project documentation and assigned Issue.
2. Create a separate branch for your task.
3. Implement and test your changes.
4. Commit and push your code.
5. Submit a Pull Request.
6. Wait for review before merging into `main`.

All team members are expected to contribute to the development process.

## Academic Information

**Institution:** University of Puerto Rico at Mayagüez  
**Course:** INGE 3016 — Algorithms and Programming  
**Core Programming Language:** C  
**Graphical Interface:** raylib (Planned)

**Team Members:**
- Sonia D. Torres Jimenez
- Frances L. Sola Lopez
- Juliary Feliciano Caraballo
- Bryan J. Toledo Balaguer
- Diego A. Ramos Rivera
- Idel J. Leon Santiago
