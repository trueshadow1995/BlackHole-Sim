#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <vector>
#include "Camera/Camera.h"
#include <BlackHole/BlackHole.h>
#include "Planets/Planet.h"
#include "Sun/Sun.h"
#include "Starfield/Starfield.h"

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool Initialize(GLFWwindow* window, int width, int height);
    void Shutdown();
    
    void BeginFrame();
    void EndFrame();
    
    void Render(const Camera& camera, const BlackHole& blackHole, 
                const std::vector<Planet*>& planets, const Sun& sun, 
                const Starfield& starfield);
    
    void Resize(int width, int height);
    
    GLFWwindow* GetWindow() const { return m_window; }

private:
    bool CreateShaders();
    bool CreateBuffers();
    bool LoadTextures();
    
    void RenderStarfield(const Camera& camera, const Starfield& starfield);
    void RenderAccretionDisk(const Camera& camera, const BlackHole& blackHole, const glm::mat4& projection, float time);
    void RenderTrails(const Camera& camera, const std::vector<Planet*>& planets, const glm::mat4& projection);
    void RenderBlackHole(const Camera& camera, const BlackHole& blackHole, const glm::mat4& projection);
    void RenderPlanet(const Camera& camera, const Planet& planet, const glm::mat4& projection);
    void RenderSun(const Camera& camera, const Sun& sun, const glm::mat4& projection);
    void RenderLensing(const Camera& camera, const BlackHole& blackHole, float time);

    GLFWwindow* m_window;
    
    GLuint m_vertexShader;
    GLuint m_fragmentShader;
    GLuint m_shaderProgram;
    
    GLuint m_starVertexShader;
    GLuint m_starFragmentShader;
    GLuint m_starShaderProgram;
    
    GLuint m_accretionVertexShader;
    GLuint m_accretionFragmentShader;
    GLuint m_accretionShaderProgram;
    
    GLuint m_trailVertexShader;
    GLuint m_trailFragmentShader;
    GLuint m_trailShaderProgram;
    
    GLuint m_lensingVertexShader;
    GLuint m_lensingFragmentShader;
    GLuint m_lensingShaderProgram;
    
    GLuint m_VAO;
    GLuint m_VBO;
    GLuint m_EBO;
    
    GLuint m_starVAO;
    GLuint m_starVBO;
    
    GLuint m_accretionVAO;
    GLuint m_accretionVBO;
    GLuint m_accretionEBO;
    
    GLuint m_trailVAO;
    GLuint m_trailVBO;
    
    GLuint m_lensingVAO;
    GLuint m_lensingVBO;
    
    GLuint m_uniformWorld;
    GLuint m_uniformView;
    GLuint m_uniformProjection;
    GLuint m_uniformColor;
    GLuint m_uniformLightPos;
    GLuint m_uniformLightIntensity;
    GLuint m_uniformViewPos;
    GLuint m_uniformShininess;
    GLuint m_uniformSpecularStrength;
    
    GLuint m_starUniformView;
    GLuint m_starUniformProjection;
    
    GLuint m_accretionUniformWorld;
    GLuint m_accretionUniformView;
    GLuint m_accretionUniformProjection;
    GLuint m_accretionUniformTime;
    GLuint m_accretionUniformColor;
    
    GLuint m_trailUniformWorld;
    GLuint m_trailUniformView;
    GLuint m_trailUniformProjection;
    GLuint m_trailUniformColor;
    GLuint m_trailUniformTrailIndex;
    GLuint m_trailUniformTrailLength;
    
    GLuint m_lensingUniformCameraPos;
    GLuint m_lensingUniformCameraDir;
    GLuint m_lensingUniformCameraUp;
    GLuint m_lensingUniformCameraRight;
    GLuint m_lensingUniformBlackHolePos;
    GLuint m_lensingUniformBlackHoleRadius;
    GLuint m_lensingUniformBlackHoleMass;
    GLuint m_lensingUniformTime;
    GLuint m_lensingUniformResolution;
    
    // Blackhole main shader (from rossning92)
    GLuint m_blackholeMainShader;
    GLuint m_blackholeMainUniformResolution;
    GLuint m_blackholeMainUniformTime;
    GLuint m_blackholeMainUniformCamPos;
    GLuint m_blackholeMainUniformCamTarget;
    GLuint m_blackholeMainUniformRadius;
    GLuint m_blackholeMainUniformMass;
    GLuint m_blackholeMainUniformGalaxy;
    GLuint m_blackholeMainUniformColorMap;
    
    // Textures
    GLuint m_galaxyTexture;
    GLuint m_colorMapTexture;
    
    int m_width;
    int m_height;
};
