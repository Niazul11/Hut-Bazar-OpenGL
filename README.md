\# 🛖 Hut Bazar: 2D Rural Market Simulation



!\[Project Preview](screenshots/preview.gif)



A dynamic 2D computer graphics simulation of a traditional Bangladeshi rural market (Hut Bazar), built from scratch using \*\*C++\*\* and \*\*OpenGL/GLUT\*\*. 



\## ✨ Key Features \& Algorithms

\* \*\*Algorithmic Rendering:\*\* 

&#x20; \* Midpoint Circle Algorithm utilized for accurate wheel rim drawing without trigonometric overhead\[cite: 1].

&#x20; \* Bresenham's Line Algorithm implemented for rendering environmental assets like bamboo fences\[cite: 1].

\* \*\*Matrix Transformations:\*\* Includes Translation, Rotation, Scaling, Reflection (water effect), and Shearing (waving flag)\[cite: 1].

\* \*\*Dynamic Environment:\*\* Interactive Day/Night cycles and a randomized rain/lightning weather system\[cite: 1].

\* \*\*Kinematic Animations:\*\* Time-based functions drive cloud movement, bird flapping, animal walking, and vehicle wheel rotation\[cite: 1].



\## 🎮 Controls

\* `\[D]` - Switch to Day mode\[cite: 1]

\* `\[N]` - Switch to Night mode\[cite: 1]

\* `\[R]` - Toggle Rain system\[cite: 1]

\* `\[L]` - Trigger Lightning strike\[cite: 1]

\* `\[Q] / \[ESC]` - Quit simulation\[cite: 1]



\## 🛠️ Tech Stack

\* C++

\* OpenGL

\* FreeGLUT



\## 🚀 How to Run (Windows / MinGW)

Compile using the following command:

```bash

g++ src/main.cpp -o hut\_bazar.exe -lfreeglut -lglu32 -lopengl32

