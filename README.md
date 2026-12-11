
# Rural Road Racer

Rural Road Racer is a 2D car driving game developed using C++ and OpenGL. The game features a rural and urban driving environment with houses, buildings, village centers, roadside shops, bridges, rivers, lakes, forests, grasslands, and mountains.

The player drives along the road, avoids obstacles and other vehicles, collects items, and tries to travel as far as possible while surviving.

## Features

### Gameplay & Controls

- Continuous car driving with a regular starting speed.
- Hold **Up** to move forward and temporarily increase speed.
- Hold **Down** to move backward and reduce speed.
- Use **Left/Right** to steer.
- Press **Space** to pause or resume.
- Press **R** after Game Over to restart.
- Press **Esc** to exit.

### Environment & Scenery

- Rural villages and city building clusters.
- Houses, buildings, shops, and roadside stalls.
- Forests, trees, grasslands, and mountains.
- Rivers, lakes, and bridges.
- Moving boats along the river.
- Different roadside scenery throughout the journey.

### Traffic & Survival System

- Other vehicles and road barriers as obstacles.
- Collision detection with obstacles and other cars.
- Player starts with **3 lives**, with a maximum capacity of **5 lives**.
- Collect heart items to gain extra lives.
- Game Over when all lives are lost.

### Score & Game Statistics

- Point-based scoring system.
- Total travel distance tracking.
- Real-time speedometer.
- Remaining lives displayed during gameplay.

### Additional Features

- **Day & Night Mode:** Press **N** to toggle night mode. Streetlights and headlights illuminate the road at night.
- **Weather System:** Occasional rain showers during gameplay.
- **Nitro Boost:** Collect blue lightning nitro pickups for a temporary speed boost.
- **Pause & Resume:** Pause and continue the game using Space.
- **Dynamic Environment:** The route alternates between small-town and city building clusters, forests, mountain grasslands, lakes, and river crossings.

## Build & Run

Open `Car Racing game.cbp` in Code::Blocks and build the project with a MinGW compiler configured with freeglut, OpenGL and GLU.

The project links `freeglut`, `opengl32` and `glu32`. The matching freeglut runtime DLL must be on PATH or beside the executable. If your compiler stores headers or libraries elsewhere, configure its search paths in Code::Blocks.

For example, from a MinGW shell with freeglut installed:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o RuralRoadRacer.exe -lfreeglut -lopengl32 -lglu32
```

## Testing

`NEW_SYNTAX.txt` explains reused and new code.

`game_logic_test.cpp` exercises the gameplay state without opening a window; compile it with the same libraries and run the resulting executable.

## Technical Note

The timer uses a nominal 16 ms step rather than measuring elapsed wall-clock time, so speed and distance can run slowly on a machine that cannot keep up.
