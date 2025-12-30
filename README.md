# OpenGL 3D Cube with Camera

Simple OpenGL example with a 3D cube and a free camera. 
This project is made for learning, not for visuals

You can take the code, read it, and understand how a basic camera works

## Features

- OpenGL core profile
- GLFW for window and input
- GLM for math
- Noclip-style camera
- WASD movement
- Mouse look (yaw / pitch)

Everything is explicit

## Camera logic (very short)

### Keyboard

- W / S — move forward and backward using `front`
- A / D — move left and right using `right`
- `right` is calculated with `cross(front, up)`
- Movement is multiplied by `deltaTime` for stable speed

### Mouse

- Mouse movement updates `yaw` and `pitch`
- `pitch` is clamped to `[-90°, 90°]` to avoid flipping
- `front` vector is recalculated from yaw and pitch using `sin` / `cos`

## RAII and object ownership

This project follows RAII principles:

- Resources are owned by objects
- Initialization happens in constructors
- Cleanup happens in destructors

Objects are **not copyable**:

- Copy constructor and copy assignment are disabled
- You cannot assign one object to another

Objects are **move-only**:

- Ownership can be transferred using `std::move`
- This prevents double ownership and resource duplication

This makes resource lifetime clear and safe

## Purpose

The goal is to understand:

- How camera direction is calculated
- How keyboard and mouse input affect movement
- How basic RAII-based design works in graphics code

If you understand this, you understand the foundation