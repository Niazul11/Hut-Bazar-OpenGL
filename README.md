# 🛖 Hut Bazar: 2D Rural Market Simulation

<img src="screenshots/preview1.png" width="100%">
<br><br>
<img src="screenshots/preview2.png" width="100%">

A dynamic 2D computer graphics simulation of a traditional Bangladeshi rural market (Hut Bazar), built from scratch using **C++** and **OpenGL/GLUT**. 

## ✨ Key Features & Algorithms
* **Algorithmic Rendering:** * Midpoint Circle Algorithm utilized for accurate wheel rim drawing without trigonometric overhead.
  * Bresenham's Line Algorithm implemented for rendering environmental assets like bamboo fences.
* **Matrix Transformations:** Includes Translation, Rotation, Scaling, Reflection (water effect), and Shearing (waving flag).
* **Dynamic Environment:** Interactive Day/Night cycles and a randomized rain/lightning weather system.
* **Kinematic Animations:** Time-based functions drive cloud movement, bird flapping, animal walking, and vehicle wheel rotation.

## 🎮 Controls
* `[D]` - Switch to Day mode
* `[N]` - Switch to Night mode
* `[R]` - Toggle Rain system
* `[L]` - Trigger Lightning strike
* `[Q] / [ESC]` - Quit simulation

## 🛠️ Tech Stack
* C++
* OpenGL
* FreeGLUT

## 🚀 How to Run (Windows / MinGW)
Compile using the following command:
```bash
g++ src/main.cpp -o hut_bazar.exe -lfreeglut -lglu32 -lopengl32
