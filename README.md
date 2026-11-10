# 🚗 Find My Spot

**Smart University Parking Availability System**

##  Project Overview

Find My Spot is a university parking availability system developed by six students at the University of Puerto Rico at Mayagüez (UPRM) as part of the Algorithms and Programming course.

Our goal is to simplify the process of finding available parking spaces by providing a clear, accessible representation of parking occupancy.

The project begins with a C-based simulation that manages individual parking spaces and serves as the foundation for future developments, including a web interface and sensor-based occupancy detection.

##  Project Objectives

- Develop a functional parking availability simulation using C.
- Represent parking spaces using two-dimensional arrays.
- Track individual parking spaces as available or occupied.
- Display parking occupancy and availability summaries.
- Load and save parking information using files.
- Explore sensor-based detection and a user-friendly visual interface.
- Practice collaborative software development using Git and GitHub.

##  Core Features — Initial Version

### Parking Map

Display individual parking spaces using a two-dimensional matrix.

- `[ ]` Available
- `[X]` Occupied

### Occupy and Release Parking Spaces

Update the status of individual spaces through a menu-driven interface.

### Parking Availability Summary

Display the total number of available and occupied parking spaces.

### File Management

Load the parking map from a file and save changes when exiting the application.

##  System Design

The initial system uses a two-dimensional integer array to represent parking spaces.

- `0` represents an available space.
- `1` represents an occupied space.

Users interact with the program through a console menu to view the map, update individual spaces, and review parking availability.

The initial implementation uses simulated or manually updated occupancy information rather than automatic vehicle detection.

##  Technologies

**Initial development**
- C
- Git & GitHub
- File I/O
- Command Line Interface

**Planned exploration**
- HTML, CSS, JavaScript
- Ultrasonic sensors
- Sensor data processing
- Parking occupancy visualization

##  Development Roadmap

### Phase 1 — C Programming Foundation

- [ ] Load parking map from file
- [ ] Display parking map
- [ ] Occupy parking spaces
- [ ] Release parking spaces
- [ ] Calculate availability summary
- [ ] Save parking map
- [ ] Integrate and test all functions

### Phase 2 — Web Interface

- [ ] Design parking availability dashboard
- [ ] Display individual parking spaces visually
- [ ] Show parking occupancy percentage
- [ ] Explore integration with the C-based system

### Phase 3 — Sensor Integration

- [ ] Research ultrasonic sensor requirements
- [ ] Develop a basic occupancy detection prototype
- [ ] Process sensor readings
- [ ] Explore communication between sensors and the main system

### Future Development

- Parking occupancy analytics and peak-hour visualization
- Support for multiple parking areas
- Automated occupancy updates
- Optional premium features, potentially including parking reservations

Future features are exploratory and are not guaranteed deliverables for the initial course project.

##  Team Collaboration

Find My Spot is developed by a team of six students.

Development tasks will be managed through GitHub Issues and GitHub Projects.

### Contribution Workflow

1. Review the project documentation and assigned Issue.
2. Create a separate branch for your task.
3. Implement and test your changes.
4. Commit and push your code.
5. Submit a Pull Request.
6. Wait for review before merging into `main`.

All team members are expected to contribute to the development process.

##  Academic Information

**Institution:** University of Puerto Rico at Mayagüez  
**Course:** INGE 3016 — Algorithms and Programming  
**Core Programming Language:** C  
**Team Members:** Sonia D. Torres Jimenez, Frances L. Sola Lopez, Juliary Feliciano Caraballo, Bryan J. Toledo Balaguer, Diego A. Ramos Rivera, Idel J. Leon Santiago


