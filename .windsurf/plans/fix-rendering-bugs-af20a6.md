# Fix Rendering Bugs

This plan systematically fixes the critical bugs preventing the Black Hole Simulator from rendering any objects.

## Critical Bug Found

**Vertex Buffer Size Bug (Renderer.cpp line 399)**: The vertex buffer ByteWidth is calculated as `vertices.size() * sizeof(XMFLOAT3)`, but the vertices vector contains BOTH position AND normal (2 XMFLOAT3 per vertex = 24 bytes total per vertex). This causes the vertex buffer to be half the required size, resulting in only half the vertex data being uploaded to the GPU. The vertex shader then reads garbage data for half the vertices, producing invalid positions and causing nothing to render.

## Fix Steps

1. **Fix vertex buffer ByteWidth calculation** - Change line 399 from `vertices.size() * sizeof(XMFLOAT3)` to `vertices.size() * sizeof(XMFLOAT3) * 2` to account for both position and normal data.

2. **Verify constant buffer alignment** - After fixing the vertex buffer, verify that the constant buffer layout matches between C++ code and shaders (already fixed in previous changes).

3. **Test rendering** - Rebuild and run to verify objects are now visible.

4. **Restore menu functionality** - Once rendering works, verify the Insert key menu toggle and H key toggle work correctly.

5. **Clean up debug logging** - Remove excessive debug logging once rendering is confirmed working.
