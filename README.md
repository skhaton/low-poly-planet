# 🌍 Low Poly Planet

A low-poly 3D world built with C++, OpenGL, GLSL, and Eigen. It features famous landmarks and an airplane flying around the planet.

## 🖼️ Project Preview

<!-- Add your main project screenshot here -->
![Low Poly Planet](images/planet-preview.png)

## 🎥 Project Demo

<!-- Add your demo GIF or video link here -->

![Low Poly Planet Demo](images/planet-demo.gif)

<img width="800" height="599" alt="low-poly-planet-demo" src="https://github.com/user-attachments/assets/d5333732-a332-4e97-a30c-c2ff5d759975" />

## 💡 About the Project

For my Computer Graphics final project, I was inspired by low-poly planet designs I found on Pinterest and wanted to create my own version of Earth. I built it using techniques from three class assignments:

- **Assignment 5 (Shaders):** Rendered the planet, including its lighting, colors, shadows, and starry background.
- **Assignment 6 (Meshes):** Reused mesh functions to build objects such as the moon, trees, clouds, asteroids, and famous landmarks.
- **Assignment 7 (Kinematics):** Used forward kinematics to fly the airplane around Earth while its propeller spins.

## ✨ Features

- **Planet:** A subdivided icosahedron with a faceted ocean, raised continents, and cliff edges.
- **Landmarks:** The Eiffel Tower, Statue of Liberty, and Taj Mahal, built from basic 3D shapes.
- **Scenery:** Snow-capped mountains, trees, houses, buildings, a sailboat, clouds, and a moon.
- **Animation:** An airplane that circles the planet with a spinning propeller.
- **Space:** A procedural starry background and irregular asteroids that come into view when zooming out.

## 🛠️ How It Works

- **Geometry:** Cube, sphere, cone, and icosahedron meshes are scaled, rotated, and positioned on the planet. Landmarks snap to the nearest land face and point outward from the surface.
- **Lighting:** Per-face normals create the flat low-poly look, with a main directional light and a soft fill light.
- **Shadows:** A 2048 × 2048 shadow map with 3 × 3 filtering softens shadow edges. Asteroids are left out of the shadow pass.
- **Motion:** Forward kinematics drives the airplane's orbit and propeller.

## 🎓 Credits

This project builds on my Computer Graphics course assignments. The course textbook is *Fundamentals of Computer Graphics* (4th Edition).
