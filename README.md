# Road Master

Road Master is a 2D car driving game developed using C++ and OpenGL. The game features a rural and urban driving environment with houses, buildings, village centers, roadside shops, bridges, rivers, lakes, forests, grasslands, and mountains.

The player drives along the road, avoids obstacles and other vehicles, collects items, manages fuel, and tries to travel as far as possible while surviving.

## Features

### Gameplay & Controls

- Continuous car driving with a regular starting speed.
- Hold **Up** to move forward and temporarily increase speed.
- Hold **Down** to move backward and reduce speed.
- Use **Left/Right** to steer.
- Press **Space** to pause or resume.
- Press **N** to toggle day/night mode.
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
- Brief invulnerability after each hit.
- Game Over when all lives are lost or the fuel runs out.
- The Game Over screen shows the reason: no lives left or out of fuel.

### Fuel System

- The car starts with a full tank of 100 fuel units, which lasts about 60 seconds at regular speed.
- Fuel is consumed continuously while driving.
- Consumption rises when accelerating (**Up**) and while Nitro is active.
- Consumption drops when braking (**Down**).
- Collect red fuel canisters on the road to refill the tank (+30 fuel and +50 bonus score each).
- A fuel gauge in the HUD shows the remaining fuel and changes from green to yellow to red as the tank empties.
- A "LOW FUEL" warning appears when the tank drops to 25% or below.
- When the tank is empty the game ends immediately.

### Score & Game Statistics

- Point-based scoring system.
- Total travel distance tracking.
- Real-time speedometer.
- Fuel gauge.
- Remaining lives displayed during gameplay.

### Additional Features

- **Day & Night Mode:** Press **N** to toggle night mode. Streetlights and headlights illuminate the road at night.
- **Weather System:** Occasional rain showers during gameplay.
- **Nitro Boost:** Collect blue lightning nitro pickups for a temporary speed boost.
- **Pause & Resume:** Pause and continue the game using Space.
- **Dynamic Environment:** The route alternates between small-town and city building clusters, forests, mountain grasslands, lakes, and river crossings.

## Pickups

| Pickup | Effect |
| --- | --- |
| Heart | +1 life (max 5) and +250 bonus score |
| Nitro | Temporary speed boost (about 6 seconds) |
| Fuel canister | Refills 30 fuel units and gives +50 bonus score |

## Build & Run

Open `Car Racing game.cbp` in Code::Blocks and build the project with a MinGW compiler configured with freeglut, OpenGL and GLU.

The project links `freeglut`, `opengl32` and `glu32`. The matching freeglut runtime DLL must be on PATH or beside the executable. If your compiler stores headers or libraries elsewhere, configure its search paths in Code::Blocks.

For example, from a MinGW shell with freeglut installed:

```bash
g++ -std=c++11 -Wall -Wextra main.cpp -o RoadMaster.exe -lfreeglut -lopengl32 -lglu32
```

## Testing

`NEW_SYNTAX.txt` explains reused and new code.

`game_logic_test.cpp` exercises the gameplay state without opening a window; compile it with the same libraries and run the resulting executable.

## Technical Note

The timer uses a nominal 16 ms step rather than measuring elapsed wall-clock time, so speed, distance and fuel consumption can run slowly on a machine that cannot keep up.
