# Rural Road Racer

Open `Car Racing game.cbp` in Code::Blocks and build the project with a MinGW
compiler configured with freeglut, OpenGL and GLU. The project links `freeglut`,
`opengl32` and `glu32`. The matching freeglut runtime DLL must be on PATH or
beside the executable. If your compiler stores headers or libraries elsewhere,
configure its search paths in Code::Blocks.

The game starts directly at a constant speed. Hold **Up** to move forward and
temporarily increase speed, or hold **Down** to move backward and reduce speed.
The car returns to regular speed and keeps its position when released.
Use **Left/Right** to steer.
Collect hearts, avoid cars and
barriers, and press **R** after game over to restart. **Esc** exits.
Press **N** to toggle night mode; streetlight poles remain visible by day, and
their lamps and the car's headlights illuminate the road at night.
Rain showers occur occasionally. Collect the blue lightning nitro pickup for a
temporary speed boost. Press **Space** to pause or resume.
The route frequently alternates between small-town and city building clusters,
forests, mountain grassland with lakes, and river crossings.

For example, from a MinGW shell with freeglut installed:

```
g++ -std=c++11 -Wall -Wextra main.cpp -o RuralRoadRacer.exe -lfreeglut -lopengl32 -lglu32
```

`NEW_SYNTAX.txt` explains reused and new code. `game_logic_test.cpp` exercises
the gameplay state without opening a window; compile it with the same libraries
and run the resulting executable. The timer uses a nominal 16 ms step rather
than measuring elapsed wall-clock time, so speed and distance can run slowly
on a machine that cannot keep up.
