# Project Index

A navigable directory of the software, embedded systems, and engineering work in this portfolio.

## Software projects

| Project | Description | Main technologies |
|---|---|---|
| [Railway Reservation System](projects/railway-reservation/) | Desktop reservation-system prototype with a GUI, MySQL persistence, authentication, and booking workflows | Python, Tkinter, ttkbootstrap, MySQL |
| [Desert Rider: Extreme](projects/desert-rider/) | 2D motorcycle dodging game with traffic, obstacles, scoring, and persistent best score | Python, Pygame |
| [Munich Interactive Map](projects/munich-interactive-map/) | Interactive map with landmark markers, clustering, basemap switching, and distance measurement | Python, Folium |

## AI and assistant systems

| Project | Status |
|---|---|
| [ULTRON AI Desktop Assistant](projects/ultron-ai/) | Initial security/engineering review published; source release is blocked pending redistribution rights and remediation of release-blocking findings |

## Embedded systems

| Collection | Description |
|---|---|
| [Arduino and ESP32 projects](projects/arduino/) | Microcontroller experiments, displays, sensors, robotics, and desktop integration |
| [Advanced Arduino projects](projects/arduino/advanced/) | Ten larger embedded-system builds with wiring references and staged test checklists |

## Project quality and verification

Project documentation should state, where applicable:

- Supported operating systems, boards, sensors, and hardware revisions
- Exact dependency installation and run commands
- Configuration and environment-variable requirements
- Pin maps, voltage levels, current requirements, and common-ground requirements
- Automated test results and manual verification steps
- Known limitations and features that are demonstrations rather than production-ready systems

**Verification policy:** source review, syntax checks, automated tests, simulation, and physical hardware testing are different levels of evidence. A project should never be described as hardware-tested unless it has actually been tested on the stated hardware.

## Planned portfolio structure

Larger, independently useful applications should eventually live in their own repositories. This portfolio repository remains the profile hub and directory. Small experiments and closely related microcontroller sketches can remain grouped into collections.

Candidate standalone repositories:
- ULTRON AI Desktop Assistant — after its source audit, security cleanup, refactor, and test pass
- Railway Reservation System
- Desert Rider: Extreme
- Munich Interactive Map

The original source and existing project history should be preserved during any repository split.
