# Hut Bazar

[![CI](https://github.com/Niazul11/Hut-Bazar-OpenGL/actions/workflows/ci.yml/badge.svg)](https://github.com/Niazul11/Hut-Bazar-OpenGL/actions/workflows/ci.yml)

**A 2D rural Bangladeshi market in C++ and OpenGL**

An animated village market (*hut bazar*) drawn entirely with OpenGL primitives, without image files or a game engine. It was built to practise the core algorithms of a computer graphics course in one scene.

<p align="center">
  <img src="screenshots/preview1.png" alt="The market by day, with shops, customers, a rickshaw van and the cattle market" width="100%">
</p>
<p align="center">
  <img src="screenshots/preview2.png" alt="The same market at night, with lamps lit and a crescent moon" width="100%">
</p>

## Features

- **The market:** ten shops (grocery, sweets, tea, fish, meat, vegetables, pharmacy and more), a cattle market, shopkeepers, customers, a rickshaw van and a hand cart.
- **Day and night:** the sky, sun, moon, stars and lamps change with the time of day.
- **Weather:** rain, plus lightning bolts with a random shape.
- **Animation:** clouds, birds, people, vehicles and boats on the river.

## Graphics techniques

| Technique | Where it is used |
|---|---|
| Midpoint circle algorithm | Wheel rims of the van and the hand cart |
| Bresenham's line algorithm | Rails of the bamboo fence |
| Translation and rotation | Moving vehicles and turning wheels |
| Scaling | Signboards and the smaller trees in the background |
| Reflection | Background houses mirrored in the river |
| Shearing | The waving Bangladesh flag |
| Alpha blending | Lamp glow and the night overlay |

## Controls

| Key | Action |
|---|---|
| `D` | Day |
| `N` | Night |
| `R` | Rain on or off |
| `L` | Lightning |
| `Q` or `Esc` | Quit |

## Build and run

You need a C++ compiler and FreeGLUT.

**Windows (MinGW)**

```bash
g++ src/*.cpp -o hut_bazar.exe -lfreeglut -lglu32 -lopengl32
./hut_bazar.exe
```

**Linux (Debian or Ubuntu)**

```bash
sudo apt install g++ freeglut3-dev
g++ src/*.cpp -o hut_bazar -lglut -lGLU -lGL
./hut_bazar
```

## Project structure

```text
Hut-Bazar-OpenGL/
├── src/
│   ├── main.cpp        # window, drawing order, animation loop and keyboard controls
│   ├── scene.*         # positions, speeds and colours of everything that moves
│   ├── primitives.*    # basic shapes, midpoint circle and Bresenham's line
│   ├── landscape.*     # sky, clouds, birds, river, houses, trees and the fence
│   ├── market.*        # shops, cattle market and decorations
│   ├── people.*        # customers, shopkeepers and walking people
│   ├── animals.*       # cow, goat and dog
│   ├── vehicles.*      # rickshaw van and hand cart
│   └── effects.*       # street lamps, night glow, rain and lightning
└── screenshots/        # images used in this README
```

## Author

**Md. Niazul Islam Naim** · [Portfolio](https://niazulnaimportfolio.vercel.app) · [GitHub](https://github.com/Niazul11)

## License

[MIT](LICENSE)
