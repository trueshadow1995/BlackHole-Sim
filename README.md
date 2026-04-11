# Black Hole Simulator

A DirectX 11-based black hole simulator with realistic gravitational physics, featuring planets, a sun, and interactive camera controls.

## Features

- **Realistic Physics**: Newton's law of gravitation (F = G * m1 * m2 / r²)
- **Interactive Camera**: Free-fly mode (WASD + Arrow keys) and Orbit mode
- **Black Hole**: Central massive object with configurable mass and size
- **Planets**: Orbiting bodies with mass, size, and velocity properties
- **Sun**: Light source for scene illumination
- **Starfield**: Background stars for space atmosphere

## Controls

### Camera Mode 1: Free-fly
- **W/S**: Move forward/backward
- **A/D**: Move left/right
- **Q/E**: Move up/down
- **Arrow Keys**: Rotate camera
- **Tab**: Toggle between Free-fly and Orbit mode

### Camera Mode 2: Orbit
- Camera automatically orbits around the black hole
- Press **Tab** to switch back to Free-fly mode

## Building

### Prerequisites
- Visual Studio 2022 (or 2019)
- Windows 10 SDK
- DirectX 11 SDK (included in Windows SDK)

### Steps
1. Open `BlackHole_Simulator.sln` in Visual Studio
2. Set configuration to Release or Debug (x64)
3. Build and run

## Project Structure

```
BlackHole_Simulator/
├── src/
│   ├── main.cpp              # Entry point and main loop
│   ├── Renderer.h/cpp        # DirectX 11 rendering
│   ├── Camera.h/cpp          # Camera controls
│   ├── Physics.h/cpp         # Gravitational physics
│   ├── BlackHole.h/cpp       # Black hole class
│   ├── Planet.h/cpp          # Planet class
│   ├── Sun.h/cpp             # Sun class
│   └── Starfield.h/cpp       # Starfield background
├── shaders/
│   ├── vertex_shader.hlsl
│   └── pixel_shader.hlsl
└── BlackHole_Simulator.sln
```

## Adding ImGui Controls (Optional)

To add ImGui for real-time property adjustment:

1. Download ImGui from https://github.com/ocornut/imgui
2. Copy the following files to an `imgui/` folder:
   - imgui.h, imgui.cpp
   - imgui_draw.cpp, imgui_widgets.cpp
   - imgui_impl_dx11.h, imgui_impl_dx11.cpp
   - imgui_impl_win32.h, imgui_impl_win32.cpp
3. Add the imgui folder to include directories in project settings
4. Add imgui_impl_dx11.cpp and imgui_impl_win32.cpp to the project
5. Initialize ImGui in main.cpp and create control windows

## Customization

### Adjusting Black Hole Properties
```cpp
g_blackHole->SetMass(2000000.0f);  // Increase mass
g_blackHole->SetRadius(10.0f);     // Increase size
```

### Adding More Planets
```cpp
Planet* planet2 = new Planet();
planet2->SetPosition(XMFLOAT3(80.0f, 0.0f, 0.0f));
planet2->SetVelocity(XMFLOAT3(0.0f, 0.0f, 12.0f));
g_physics->AddPlanet(planet2);
```

### Adjusting Physics
```cpp
g_physics->SetGravitationalConstant(150.0f);  // Stronger gravity
g_physics->SetTimeScale(2.0f);               // Faster simulation
```

## License

This is a personal project for educational purposes.
