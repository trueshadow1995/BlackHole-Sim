# Migrate to OpenGL

This plan migrates the Black Hole Simulator rendering system from DirectX 11 to OpenGL to resolve the persistent 3D rendering issues that could not be debugged in DirectX 11.

## Migration Steps

1. **Add OpenGL Dependencies**
   - Add GLFW (window/input management)
   - Add GLAD (OpenGL loader) or GLEW
   - Update Visual Studio project to link against OpenGL libraries
   - Remove DirectX 11 dependencies (d3d11.lib, dxgi.lib, d3dcompiler.lib)

2. **Convert Shaders from HLSL to GLSL**
   - Convert vertex_shader.hlsl to vertex_shader.glsl
   - Convert pixel_shader.hlsl to fragment_shader.glsl
   - Update constant buffer syntax to uniform blocks
   - Adjust matrix multiplication order (GLSL is column-major, HLSL is row-major)
   - Remove DirectX-specific types (float4, float4x4 → vec4, mat4)

3. **Rewrite Renderer Class**
   - Replace DirectX 11 device/context with OpenGL context
   - Replace swap chain with GLFW window
   - Replace ID3D11Buffer with OpenGL VBOs/VAOs
   - Replace shader compilation with OpenGL shader compilation
   - Update render target setup to OpenGL framebuffer
   - Keep same interface (Initialize, BeginFrame, Render, EndFrame)

4. **Update Camera Matrices**
   - Convert XMFLOAT4X4 to glm::mat4 (or keep DirectX Math library)
   - Adjust projection matrix for OpenGL (gluPerspective or glm::perspective)
   - Fix coordinate system differences (OpenGL: Y-up, Z-negative; DirectX: Y-up, Z-positive)

5. **Update Main Loop**
   - Replace Win32 message loop with GLFW event loop
   - Replace Win32 window creation with GLFW window creation
   - Keep input handling (WASD, arrows, Insert, H) but adapt to GLFW input

6. **Test Rendering**
   - Test with simple colored sphere (no lighting initially)
   - Verify window appears with correct clear color
   - Test camera movement
   - Add lighting back once basic rendering works
