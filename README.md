# wrathLands
This is my personal project. Learning some new concepts through a rudimentary game.
It's probably of no interest to you, but whatevs.

## Building

### Linux / macOS

```sh
cmake -S . -B build
cmake --build build
./build/wrathlands
```

### Windows

Open `Wrath Lands.sln` in Visual Studio and build. The game also builds
with CMake on Windows (`cmake -S . -B build`, then open the generated
solution or run `cmake --build build`).