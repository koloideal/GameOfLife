# Conway's Game of Life

A production-quality desktop implementation of Conway's Game of Life cellular automaton simulator built with C++20 and SFML 3.0.

## Features

- Interactive grid with pan and zoom controls
- Adjustable simulation speed (1-60 generations/second)
- Toroidal and bounded grid modes
- Pattern save/load functionality (.cells format)
- Real-time statistics (generation count, alive cells, FPS)
- Custom UI controls built from scratch with SFML
- Randomization with adjustable density
- Keyboard shortcuts for quick access

## Build Instructions

### Prerequisites

- CMake 3.28 or higher
- C++20 compatible compiler (MSVC or MinGW-w64)
- Git (for fetching SFML)

### Building

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

The executable will be located in the build directory.

### Font Setup

Place `Roboto-Regular.ttf` in the `assets/fonts/` directory before running. You can download it from Google Fonts.

## Controls

### Mouse
- Left Click: Set cell alive (when paused)
- Right Click: Set cell dead (when paused)
- Middle Mouse Drag: Pan camera
- Scroll Wheel: Zoom in/out

### Keyboard
- Space: Start/Pause simulation
- Right Arrow: Step one generation (when paused)
- R: Reset to initial state
- C: Clear grid
- Escape: Exit application

### UI Panel
- Start/Pause: Toggle simulation
- Step: Advance one generation
- Reset: Return to initial random state
- Clear: Empty the grid
- Randomize: Fill grid with random pattern
- Save Pattern: Export current grid to .cells file
- Load Pattern: Import grid from .cells file
- Speed Slider: Adjust generations per second
- Density Slider: Set randomization density
- Toroidal Toggle: Enable/disable edge wrapping

## Project Structure

```
GameOfLife/
├── CMakeLists.txt
├── assets/fonts/
├── src/
│   ├── main.cpp
│   ├── app/          (Application main loop)
│   ├── core/         (Grid and cell logic)
│   ├── simulation/   (Game of Life engine)
│   ├── renderer/     (SFML rendering)
│   ├── ui/           (Custom UI widgets)
│   ├── io/           (Pattern serialization)
│   └── config/       (Constants and themes)
```

## Architecture

The project follows strict separation of concerns:
- Core logic is independent of rendering
- UI widgets are reusable components
- Simulation engine manages game state
- Modular CMake structure with per-directory libraries

## License

University coursework project.
