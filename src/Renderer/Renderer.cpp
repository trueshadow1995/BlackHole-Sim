#include "embedded_shaders.h"
#include "Renderer.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>

void Log(const char* message)
{
    printf("%s", message);
    FILE* logFile = nullptr;
    fopen_s(&logFile, "x64\\Release\\debug_log.txt", "a");
    if (logFile)
    {
        fprintf(logFile, "%s", message);
        fclose(logFile);
    }
}

Renderer::Renderer()
    : m_width(1280)
    , m_height(720)
    , m_window(nullptr)
    , m_vertexShader(0)
    , m_fragmentShader(0)
    , m_shaderProgram(0)
    , m_starVertexShader(0)
    , m_starFragmentShader(0)
    , m_starShaderProgram(0)
    , m_accretionVertexShader(0)
    , m_accretionFragmentShader(0)
    , m_accretionShaderProgram(0)
    , m_trailVertexShader(0)
    , m_trailFragmentShader(0)
    , m_trailShaderProgram(0)
    , m_lensingVertexShader(0)
    , m_lensingFragmentShader(0)
    , m_lensingShaderProgram(0)
    , m_VAO(0)
    , m_VBO(0)
    , m_EBO(0)
    , m_starVAO(0)
    , m_starVBO(0)
    , m_accretionVAO(0)
    , m_accretionVBO(0)
    , m_accretionEBO(0)
    , m_trailVAO(0)
    , m_trailVBO(0)
    , m_lensingVAO(0)
    , m_lensingVBO(0)
    , m_uniformWorld(0)
    , m_uniformView(0)
    , m_uniformProjection(0)
    , m_uniformColor(0)
    , m_uniformLightPos(0)
    , m_uniformLightIntensity(0)
    , m_uniformViewPos(0)
    , m_uniformShininess(0)
    , m_uniformSpecularStrength(0)
    , m_starUniformView(0)
    , m_starUniformProjection(0)
    , m_accretionUniformWorld(0)
    , m_accretionUniformView(0)
    , m_accretionUniformProjection(0)
    , m_accretionUniformTime(0)
    , m_accretionUniformColor(0)
    , m_trailUniformWorld(0)
    , m_trailUniformView(0)
    , m_trailUniformProjection(0)
    , m_trailUniformColor(0)
    , m_trailUniformTrailIndex(0)
    , m_trailUniformTrailLength(0)
    , m_lensingUniformCameraPos(0)
    , m_lensingUniformCameraDir(0)
    , m_lensingUniformCameraUp(0)
    , m_lensingUniformCameraRight(0)
    , m_lensingUniformBlackHolePos(0)
    , m_lensingUniformBlackHoleRadius(0)
    , m_lensingUniformBlackHoleMass(0)
    , m_lensingUniformTime(0)
    , m_lensingUniformResolution(0)
    , m_blackholeMainShader(0)
    , m_blackholeMainUniformResolution(0)
    , m_blackholeMainUniformTime(0)
    , m_blackholeMainUniformCamPos(0)
    , m_blackholeMainUniformCamTarget(0)
    , m_blackholeMainUniformRadius(0)
    , m_blackholeMainUniformMass(0)
    , m_blackholeMainUniformGalaxy(0)
    , m_blackholeMainUniformColorMap(0)
    , m_galaxyTexture(0)
    , m_colorMapTexture(0)
{
}

Renderer::~Renderer()
{
    Shutdown();
}

bool Renderer::Initialize(GLFWwindow* window, int width, int height)
{
    Log("Renderer::Initialize - Initializing OpenGL...\n");
    
    char debugMsg[256];
    sprintf_s(debugMsg, "Window: %p, Width: %d, Height: %d\n", window, width, height);
    Log(debugMsg);
    
    m_window = window;
    m_width = width;
    m_height = height;
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK)
    {
        Log("ERROR: Failed to initialize GLEW\n");
        return false;
    }
    Log("GLEW initialized successfully\n");
    
    // Create shaders
    Log("Creating shaders...\n");
    if (!CreateShaders())
    {
        Log("ERROR: Failed to create shaders\n");
        return false;
    }
    Log("Shaders created successfully\n");
    
    // Create buffers
    Log("Creating buffers...\n");
    if (!CreateBuffers())
    {
        Log("ERROR: Failed to create buffers\n");
        glBindVertexArray(0);
        return false;
    }
    
    Log("Buffers created successfully.\n");
    return true;
}

void Renderer::Shutdown()
{
    if (m_shaderProgram)
    {
        glDeleteProgram(m_shaderProgram);
        m_shaderProgram = 0;
    }
    if (m_vertexShader)
    {
        glDeleteShader(m_vertexShader);
        m_vertexShader = 0;
    }
    if (m_fragmentShader)
    {
        glDeleteShader(m_fragmentShader);
        m_fragmentShader = 0;
    }
    if (m_starShaderProgram)
    {
        glDeleteProgram(m_starShaderProgram);
        m_starShaderProgram = 0;
    }
    if (m_starVertexShader)
    {
        glDeleteShader(m_starVertexShader);
        m_starVertexShader = 0;
    }
    if (m_starFragmentShader)
    {
        glDeleteShader(m_starFragmentShader);
        m_starFragmentShader = 0;
    }
    if (m_VAO)
    {
        glDeleteVertexArrays(1, &m_VAO);
        m_VAO = 0;
    }
    if (m_VBO)
    {
        glDeleteBuffers(1, &m_VBO);
        m_VBO = 0;
    }
    if (m_EBO)
    {
        glDeleteBuffers(1, &m_EBO);
        m_EBO = 0;
    }
    if (m_starVAO)
    {
        glDeleteVertexArrays(1, &m_starVAO);
        m_starVAO = 0;
    }
    if (m_starVBO)
    {
        glDeleteBuffers(1, &m_starVBO);
        m_starVBO = 0;
    }
    if (m_accretionShaderProgram)
    {
        glDeleteProgram(m_accretionShaderProgram);
        m_accretionShaderProgram = 0;
    }
    if (m_accretionVertexShader)
    {
        glDeleteShader(m_accretionVertexShader);
        m_accretionVertexShader = 0;
    }
    if (m_accretionFragmentShader)
    {
        glDeleteShader(m_accretionFragmentShader);
        m_accretionFragmentShader = 0;
    }
    if (m_accretionVAO)
    {
        glDeleteVertexArrays(1, &m_accretionVAO);
        m_accretionVAO = 0;
    }
    if (m_accretionVBO)
    {
        glDeleteBuffers(1, &m_accretionVBO);
        m_accretionVBO = 0;
    }
    if (m_accretionEBO)
    {
        glDeleteBuffers(1, &m_accretionEBO);
        m_accretionEBO = 0;
    }
    if (m_trailShaderProgram)
    {
        glDeleteProgram(m_trailShaderProgram);
        m_trailShaderProgram = 0;
    }
    if (m_trailVertexShader)
    {
        glDeleteShader(m_trailVertexShader);
        m_trailVertexShader = 0;
    }
    if (m_trailFragmentShader)
    {
        glDeleteShader(m_trailFragmentShader);
        m_trailFragmentShader = 0;
    }
    if (m_trailVAO)
    {
        glDeleteVertexArrays(1, &m_trailVAO);
        m_trailVAO = 0;
    }
    if (m_trailVBO)
    {
        glDeleteBuffers(1, &m_trailVBO);
        m_trailVBO = 0;
    }
    if (m_lensingShaderProgram)
    {
        glDeleteProgram(m_lensingShaderProgram);
        m_lensingShaderProgram = 0;
    }
    if (m_lensingVertexShader)
    {
        glDeleteShader(m_lensingVertexShader);
        m_lensingVertexShader = 0;
    }
    if (m_lensingFragmentShader)
    {
        glDeleteShader(m_lensingFragmentShader);
        m_lensingFragmentShader = 0;
    }
    
    if (m_lensingVAO)
    {
        glDeleteVertexArrays(1, &m_lensingVAO);
        m_lensingVAO = 0;
    }
    
    if (m_lensingVBO)
    {
        glDeleteBuffers(1, &m_lensingVBO);
        m_lensingVBO = 0;
    }
    
    if (m_blackholeMainShader)
    {
        glDeleteProgram(m_blackholeMainShader);
        m_blackholeMainShader = 0;
    }
    
    printf("Renderer shutdown complete.\n");
}

bool Renderer::CreateShaders()
{
    // Read vertex shader
    const char* vertexSourceCStr = SHADER_vertex_shader_glsl;
    
    // Compile vertex shader
    m_vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_vertexShader, 1, &vertexSourceCStr, nullptr);
    glCompileShader(m_vertexShader);
    
    int success;
    char infoLog[512];
    glGetShaderiv(m_vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_vertexShader, 512, nullptr, infoLog);
        Log("ERROR: Vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Vertex shader compiled successfully\n");
    
    // Read fragment shader
    const char* fragmentSourceCStr = SHADER_fragment_shader_glsl;
    
    // Compile fragment shader
    m_fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_fragmentShader, 1, &fragmentSourceCStr, nullptr);
    glCompileShader(m_fragmentShader);
    
    glGetShaderiv(m_fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_fragmentShader, 512, nullptr, infoLog);
        Log("ERROR: Fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Fragment shader compiled successfully\n");
    
    // Link shader program
    m_shaderProgram = glCreateProgram();
    glAttachShader(m_shaderProgram, m_vertexShader);
    glAttachShader(m_shaderProgram, m_fragmentShader);
    glLinkProgram(m_shaderProgram);
    
    glGetProgramiv(m_shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_shaderProgram, 512, nullptr, infoLog);
        Log("ERROR: Shader program linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("Shader program linked successfully\n");
    
    // Get uniform locations
    m_uniformWorld = glGetUniformLocation(m_shaderProgram, "uWorld");
    m_uniformView = glGetUniformLocation(m_shaderProgram, "uView");
    m_uniformProjection = glGetUniformLocation(m_shaderProgram, "uProjection");
    m_uniformColor = glGetUniformLocation(m_shaderProgram, "uColor");
    m_uniformLightPos = glGetUniformLocation(m_shaderProgram, "uLightPos");
    m_uniformLightIntensity = glGetUniformLocation(m_shaderProgram, "uLightIntensity");
    m_uniformViewPos = glGetUniformLocation(m_shaderProgram, "uViewPos");
    m_uniformShininess = glGetUniformLocation(m_shaderProgram, "uShininess");
    m_uniformSpecularStrength = glGetUniformLocation(m_shaderProgram, "uSpecularStrength");
    
    // Create star shaders
    const char* starVertexSourceCStr = SHADER_star_vertex_glsl;
    
    m_starVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_starVertexShader, 1, &starVertexSourceCStr, nullptr);
    glCompileShader(m_starVertexShader);
    
    glGetShaderiv(m_starVertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_starVertexShader, 512, nullptr, infoLog);
        Log("ERROR: Star vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Star vertex shader compiled successfully\n");
    
    const char* starFragmentSourceCStr = SHADER_star_fragment_glsl;
    
    m_starFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_starFragmentShader, 1, &starFragmentSourceCStr, nullptr);
    glCompileShader(m_starFragmentShader);
    
    glGetShaderiv(m_starFragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_starFragmentShader, 512, nullptr, infoLog);
        Log("ERROR: Star fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Star fragment shader compiled successfully\n");
    
    m_starShaderProgram = glCreateProgram();
    glAttachShader(m_starShaderProgram, m_starVertexShader);
    glAttachShader(m_starShaderProgram, m_starFragmentShader);
    glLinkProgram(m_starShaderProgram);
    
    glGetProgramiv(m_starShaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_starShaderProgram, 512, nullptr, infoLog);
        Log("ERROR: Star shader program linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("Star shader program linked successfully\n");
    
    m_starUniformView = glGetUniformLocation(m_starShaderProgram, "uView");
    m_starUniformProjection = glGetUniformLocation(m_starShaderProgram, "uProjection");
    
    // Create accretion disk shaders
    const char* accretionVertexSourceCStr = SHADER_accretion_disk_vertex_glsl;
    
    m_accretionVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_accretionVertexShader, 1, &accretionVertexSourceCStr, nullptr);
    glCompileShader(m_accretionVertexShader);
    
    glGetShaderiv(m_accretionVertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_accretionVertexShader, 512, nullptr, infoLog);
        Log("ERROR: Accretion disk vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Accretion disk vertex shader compiled successfully\n");
    
    const char* accretionFragmentSourceCStr = SHADER_accretion_disk_fragment_glsl;
    
    m_accretionFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_accretionFragmentShader, 1, &accretionFragmentSourceCStr, nullptr);
    glCompileShader(m_accretionFragmentShader);
    
    glGetShaderiv(m_accretionFragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_accretionFragmentShader, 512, nullptr, infoLog);
        Log("ERROR: Accretion disk fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Accretion disk fragment shader compiled successfully\n");
    
    m_accretionShaderProgram = glCreateProgram();
    glAttachShader(m_accretionShaderProgram, m_accretionVertexShader);
    glAttachShader(m_accretionShaderProgram, m_accretionFragmentShader);
    glLinkProgram(m_accretionShaderProgram);
    
    glGetProgramiv(m_accretionShaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_accretionShaderProgram, 512, nullptr, infoLog);
        Log("ERROR: Accretion disk shader program linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("Accretion disk shader program linked successfully\n");
    
    m_accretionUniformWorld = glGetUniformLocation(m_accretionShaderProgram, "uWorld");
    m_accretionUniformView = glGetUniformLocation(m_accretionShaderProgram, "uView");
    m_accretionUniformProjection = glGetUniformLocation(m_accretionShaderProgram, "uProjection");
    m_accretionUniformTime = glGetUniformLocation(m_accretionShaderProgram, "uTime");
    m_accretionUniformColor = glGetUniformLocation(m_accretionShaderProgram, "uColor");
    
    // Create trail shaders
    const char* trailVertexSourceCStr = SHADER_trail_vertex_glsl;
    
    m_trailVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_trailVertexShader, 1, &trailVertexSourceCStr, nullptr);
    glCompileShader(m_trailVertexShader);
    
    glGetShaderiv(m_trailVertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_trailVertexShader, 512, nullptr, infoLog);
        Log("ERROR: Trail vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Trail vertex shader compiled successfully\n");
    
    const char* trailFragmentSourceCStr = SHADER_trail_fragment_glsl;
    
    m_trailFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_trailFragmentShader, 1, &trailFragmentSourceCStr, nullptr);
    glCompileShader(m_trailFragmentShader);
    
    glGetShaderiv(m_trailFragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_trailFragmentShader, 512, nullptr, infoLog);
        Log("ERROR: Trail fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Trail fragment shader compiled successfully\n");
    
    m_trailShaderProgram = glCreateProgram();
    glAttachShader(m_trailShaderProgram, m_trailVertexShader);
    glAttachShader(m_trailShaderProgram, m_trailFragmentShader);
    glLinkProgram(m_trailShaderProgram);
    
    glGetProgramiv(m_trailShaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_trailShaderProgram, 512, nullptr, infoLog);
        Log("ERROR: Trail shader program linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("Trail shader program linked successfully\n");
    
    m_trailUniformWorld = glGetUniformLocation(m_trailShaderProgram, "uWorld");
    m_trailUniformView = glGetUniformLocation(m_trailShaderProgram, "uView");
    m_trailUniformProjection = glGetUniformLocation(m_trailShaderProgram, "uProjection");
    m_trailUniformColor = glGetUniformLocation(m_trailShaderProgram, "uColor");
    m_trailUniformTrailIndex = glGetUniformLocation(m_trailShaderProgram, "uTrailIndex");
    m_trailUniformTrailLength = glGetUniformLocation(m_trailShaderProgram, "uTrailLength");
    
    // Compile lensing vertex shader
    Log("Compiling lensing vertex shader...\n");
    const char* lensingVertexSource = SHADER_lensing_vertex_glsl;
    
    m_lensingVertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(m_lensingVertexShader, 1, &lensingVertexSource, nullptr);
    glCompileShader(m_lensingVertexShader);
    
    glGetShaderiv(m_lensingVertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_lensingVertexShader, 512, nullptr, infoLog);
        Log("ERROR: Lensing vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Lensing vertex shader compiled successfully\n");
    
    // Compile lensing fragment shader
    Log("Compiling lensing fragment shader...\n");
    const char* lensingFragmentSource = SHADER_lensing_fragment_glsl;
    
    m_lensingFragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(m_lensingFragmentShader, 1, &lensingFragmentSource, nullptr);
    glCompileShader(m_lensingFragmentShader);
    
    glGetShaderiv(m_lensingFragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(m_lensingFragmentShader, 512, nullptr, infoLog);
        Log("ERROR: Lensing fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("Lensing fragment shader compiled successfully\n");
    
    // Link lensing shader program
    Log("Linking lensing shader program...\n");
    m_lensingShaderProgram = glCreateProgram();
    glAttachShader(m_lensingShaderProgram, m_lensingVertexShader);
    glAttachShader(m_lensingShaderProgram, m_lensingFragmentShader);
    glLinkProgram(m_lensingShaderProgram);
    
    glGetProgramiv(m_lensingShaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_lensingShaderProgram, 512, nullptr, infoLog);
        Log("ERROR: Lensing shader program linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("Lensing shader program linked successfully\n");
    
    // Get lensing uniform locations
    m_lensingUniformCameraPos = glGetUniformLocation(m_lensingShaderProgram, "uCameraPos");
    m_lensingUniformCameraDir = glGetUniformLocation(m_lensingShaderProgram, "uCameraDir");
    m_lensingUniformCameraUp = glGetUniformLocation(m_lensingShaderProgram, "uCameraUp");
    m_lensingUniformCameraRight = glGetUniformLocation(m_lensingShaderProgram, "uCameraRight");
    m_lensingUniformBlackHolePos = glGetUniformLocation(m_lensingShaderProgram, "uBlackHolePos");
    m_lensingUniformBlackHoleRadius = glGetUniformLocation(m_lensingShaderProgram, "uBlackHoleRadius");
    m_lensingUniformBlackHoleMass = glGetUniformLocation(m_lensingShaderProgram, "uBlackHoleMass");
    m_lensingUniformTime = glGetUniformLocation(m_lensingShaderProgram, "uTime");
    m_lensingUniformResolution = glGetUniformLocation(m_lensingShaderProgram, "uResolution");
    
    // Compile blackhole_main shader (from rossning92)
    Log("Compiling blackhole_main shader...\n");
    const char* blackholeMainVertSource = SHADER_blackhole_main_vert;
    
    GLuint blackholeMainVert = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(blackholeMainVert, 1, &blackholeMainVertSource, nullptr);
    glCompileShader(blackholeMainVert);
    
    glGetShaderiv(blackholeMainVert, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(blackholeMainVert, 512, nullptr, infoLog);
        Log("ERROR: blackhole_main vertex shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    
    const char* blackholeMainFragSource = SHADER_blackhole_main_frag;
    
    GLuint blackholeMainFrag = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(blackholeMainFrag, 1, &blackholeMainFragSource, nullptr);
    glCompileShader(blackholeMainFrag);
    
    glGetShaderiv(blackholeMainFrag, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(blackholeMainFrag, 512, nullptr, infoLog);
        Log("ERROR: blackhole_main fragment shader compilation failed\n");
        Log(infoLog);
        return false;
    }
    Log("blackhole_main fragment shader compiled successfully\n");
    
    m_blackholeMainShader = glCreateProgram();
    glAttachShader(m_blackholeMainShader, blackholeMainVert);
    glAttachShader(m_blackholeMainShader, blackholeMainFrag);
    glLinkProgram(m_blackholeMainShader);
    
    glGetProgramiv(m_blackholeMainShader, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(m_blackholeMainShader, 512, nullptr, infoLog);
        Log("ERROR: blackhole_main shader linking failed\n");
        Log(infoLog);
        return false;
    }
    Log("blackhole_main shader linked successfully\n");
    
    m_blackholeMainUniformResolution = glGetUniformLocation(m_blackholeMainShader, "resolution");
    m_blackholeMainUniformTime = glGetUniformLocation(m_blackholeMainShader, "time");
    m_blackholeMainUniformCamPos = glGetUniformLocation(m_blackholeMainShader, "camPos");
    m_blackholeMainUniformCamTarget = glGetUniformLocation(m_blackholeMainShader, "camTarget");
    m_blackholeMainUniformRadius = glGetUniformLocation(m_blackholeMainShader, "blackholeRadius");
    m_blackholeMainUniformMass = glGetUniformLocation(m_blackholeMainShader, "blackholeMass");
    m_blackholeMainUniformGalaxy = glGetUniformLocation(m_blackholeMainShader, "galaxy");
    m_blackholeMainUniformColorMap = glGetUniformLocation(m_blackholeMainShader, "colorMap");
    
    // Load textures (will fall back to procedural if files don't exist)
    LoadTextures();
    
    return true;
}

bool Renderer::LoadTextures()
{
    Log("Loading textures...\n");
    
    // Seed random for procedural generation
    srand(12345);
    
    // Create galaxy cube map
    glGenTextures(1, &m_galaxyTexture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_galaxyTexture);
    
    // Create procedural galaxy background - DARK space with stars and subtle dust
    int size = 2048;
    for (int face = 0; face < 6; face++) {
        unsigned char* data = new unsigned char[size * size * 3];
        for (int y = 0; y < size; y++) {
            for (int x = 0; x < size; x++) {
                // Start with very dark space
                float r = 2.0f, g = 3.0f, b = 6.0f; // Dark blue-black base
                
                // Add subtle nebula dust (very faint)
                float fx = x / (float)size;
                float fy = y / (float)size;
                float nebula = sin(fx * 8.0f) * cos(fy * 6.0f) * sin((fx + fy) * 4.0f);
                nebula = (nebula + 1.0f) * 0.5f; // Normalize to 0-1
                nebula = pow(nebula, 3.0f) * 15.0f; // Make very subtle
                
                // Add faint purple/blue dust
                r += nebula * 0.8f;
                g += nebula * 0.5f;
                b += nebula * 1.2f;
                
                // Add stars (sparse)
                float starRand = (rand() % 10000) / 10000.0f;
                if (starRand > 0.997f) {
                    float brightness = 80.0f + (rand() % 120);
                    r += brightness;
                    g += brightness;
                    b += brightness;
                }
                
                // Add some colored stars
                if (starRand > 0.9995f && starRand <= 0.9998f) {
                    float brightness = 100.0f + (rand() % 100);
                    r += brightness * 1.2f; // Reddish
                    g += brightness * 0.8f;
                    b += brightness * 0.6f;
                }
                
                // Clamp
                data[(y * size + x) * 3 + 0] = (unsigned char)std::min(255.0f, r);
                data[(y * size + x) * 3 + 1] = (unsigned char)std::min(255.0f, g);
                data[(y * size + x) * 3 + 2] = (unsigned char)std::min(255.0f, b);
            }
        }
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        delete[] data;
    }
    
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    Log("Galaxy cube map created\n");
    
    // Create color map texture
    glGenTextures(1, &m_colorMapTexture);
    glBindTexture(GL_TEXTURE_2D, m_colorMapTexture);
    
    unsigned char colorMapData[256 * 4];
    for (int i = 0; i < 256; i++) {
        float t = i / 255.0f;
        unsigned char r, g, b;
        if (t < 0.3f) {
            // White center (hot)
            r = 255;
            g = 255;
            b = 240;
        } else if (t < 0.6f) {
            // Gold middle
            r = 255;
            g = 200;
            b = 100;
        } else {
            // Orange/brown outer
            r = 200;
            g = 120;
            b = 50;
        }
        colorMapData[i * 4 + 0] = r;
        colorMapData[i * 4 + 1] = g;
        colorMapData[i * 4 + 2] = b;
        colorMapData[i * 4 + 3] = 255;
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 256, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, colorMapData);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    char logMsg[256];
    sprintf_s(logMsg, "Color map texture created (ID: %u)\n", m_colorMapTexture);
    Log(logMsg);
    sprintf_s(logMsg, "Galaxy texture created (ID: %u)\n", m_galaxyTexture);
    Log(logMsg);
    return true;
}

bool Renderer::CreateBuffers()
{
    // Generate sphere vertices
    std::vector<glm::vec3> vertices;
    std::vector<unsigned int> indices;
    
    int latSegments = 32;
    int lonSegments = 32;
    float radius = 1.0f;
    
    for (int lat = 0; lat <= latSegments; ++lat)
    {
        float theta = lat * 3.14159f / latSegments;
        float sinTheta = sinf(theta);
        float cosTheta = cosf(theta);
        
        for (int lon = 0; lon <= lonSegments; ++lon)
        {
            float phi = lon * 2 * 3.14159f / lonSegments;
            float sinPhi = sinf(phi);
            float cosPhi = cosf(phi);
            
            glm::vec3 pos;
            pos.x = cosPhi * sinTheta * radius;
            pos.y = cosTheta * radius;
            pos.z = sinPhi * sinTheta * radius;
            
            vertices.push_back(pos);
            vertices.push_back(pos); // Normal = position for sphere
        }
    }
    
    for (int lat = 0; lat < latSegments; ++lat)
    {
        for (int lon = 0; lon < lonSegments; ++lon)
        {
            int current = lat * (lonSegments + 1) + lon;
            int next = current + lonSegments + 1;
            
            indices.push_back(current);
            indices.push_back(next);
            indices.push_back(current + 1);
            
            indices.push_back(current + 1);
            indices.push_back(next);
            indices.push_back(next + 1);
        }
    }
    
    char debugMsg[256];
    sprintf_s(debugMsg, "Generated %zu vertices, %zu indices\n", vertices.size(), indices.size());
    Log(debugMsg);
    
    // Create VAO
    glGenVertexArrays(1, &m_VAO);
    glBindVertexArray(m_VAO);
    
    // Create VBO
    glGenBuffers(1, &m_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
    
    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(glm::vec3), (void*)(sizeof(glm::vec3)));
    glEnableVertexAttribArray(1);
    
    // Create EBO
    glGenBuffers(1, &m_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    
    glBindVertexArray(0);
    
    sprintf_s(debugMsg, "Vertex buffer size: %zu bytes\n", vertices.size() * sizeof(glm::vec3));
    Log(debugMsg);
    
    // Create star VAO/VBO (will be populated when rendering starfield)
    glGenVertexArrays(1, &m_starVAO);
    glBindVertexArray(m_starVAO);
    
    glGenBuffers(1, &m_starVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_starVBO);
    
    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Brightness attribute (location 1)
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // Size attribute (location 2)
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(4 * sizeof(float)));
    glEnableVertexAttribArray(2);
    
    glBindVertexArray(0);
    
    // Create accretion disk geometry (ring)
    std::vector<float> accretionVertices;
    std::vector<unsigned int> accretionIndices;
    
    int ringSegments = 128;
    float innerRadius = 1.5f;
    float outerRadius = 4.0f;
    
    for (int i = 0; i <= ringSegments; ++i)
    {
        float angle = (float)i / ringSegments * 3.14159f * 2.0f;
        float cosAngle = cosf(angle);
        float sinAngle = sinf(angle);
        
        // Inner vertex
        accretionVertices.push_back(innerRadius * cosAngle);
        accretionVertices.push_back(0.0f);
        accretionVertices.push_back(innerRadius * sinAngle);
        accretionVertices.push_back(cosAngle);
        accretionVertices.push_back(sinAngle);
        
        // Outer vertex
        accretionVertices.push_back(outerRadius * cosAngle);
        accretionVertices.push_back(0.0f);
        accretionVertices.push_back(outerRadius * sinAngle);
        accretionVertices.push_back(cosAngle);
        accretionVertices.push_back(sinAngle);
    }
    
    for (int i = 0; i < ringSegments; ++i)
    {
        int base = i * 2;
        accretionIndices.push_back(base);
        accretionIndices.push_back(base + 1);
        accretionIndices.push_back(base + 2);
        accretionIndices.push_back(base + 2);
        accretionIndices.push_back(base + 1);
        accretionIndices.push_back(base + 3);
    }
    
    glGenVertexArrays(1, &m_accretionVAO);
    glBindVertexArray(m_accretionVAO);
    
    glGenBuffers(1, &m_accretionVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_accretionVBO);
    glBufferData(GL_ARRAY_BUFFER, accretionVertices.size() * sizeof(float), accretionVertices.data(), GL_STATIC_DRAW);
    
    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // TexCoord attribute (location 1)
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glGenBuffers(1, &m_accretionEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_accretionEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, accretionIndices.size() * sizeof(unsigned int), accretionIndices.data(), GL_STATIC_DRAW);
    
    glBindVertexArray(0);
    
    // Create trail VAO/VBO (will be populated when rendering trails)
    glGenVertexArrays(1, &m_trailVAO);
    glBindVertexArray(m_trailVAO);
    
    glGenBuffers(1, &m_trailVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_trailVBO);
    
    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindVertexArray(0);
    
    // Create full-screen quad for lensing shader
    float quadVertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };
    
    glGenVertexArrays(1, &m_lensingVAO);
    glGenBuffers(1, &m_lensingVBO);
    
    glBindVertexArray(m_lensingVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_lensingVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindVertexArray(0);
    
    return true;
}

void Renderer::BeginFrame()
{
    static bool firstRun = true;
    if (firstRun)
    {
        Log("=== NEW CODE EXECUTING ===\n");
        firstRun = false;
    }
    
    Log("BeginFrame - Clearing render target\n");
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
    // Enable backface culling
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    
    // Set viewport
    glViewport(0, 0, m_width, m_height);
    
    // Use shader program
    glUseProgram(m_shaderProgram);
    
    // Bind VAO
    glBindVertexArray(m_VAO);
    
    Log("BeginFrame complete\n");
}

void Renderer::EndFrame()
{
    glfwSwapBuffers(m_window);
}

void Renderer::Render(const Camera& camera, const BlackHole& blackHole,
                      const std::vector<Planet*>& planets, const Sun& sun,
                      const Starfield& starfield)
{
    Log("=== Starting Render Frame ===\n");
    
    float time = (float)glfwGetTime();
    
    // Clear screen
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Disable depth test for full-screen quad
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    
    // Use blackhole_main shader
    glUseProgram(m_blackholeMainShader);
    
    // Set uniforms
    glUniform2f(m_blackholeMainUniformResolution, (float)m_width, (float)m_height);
    glUniform1f(m_blackholeMainUniformTime, time);
    glUniform3f(m_blackholeMainUniformCamPos, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
    glUniform3f(m_blackholeMainUniformCamTarget, 0.0f, 0.0f, 0.0f);
    glUniform1f(m_blackholeMainUniformRadius, blackHole.GetRadius());
    glUniform1f(m_blackholeMainUniformMass, blackHole.GetMass());
    
    // Bind textures
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_galaxyTexture);
    glUniform1i(m_blackholeMainUniformGalaxy, 0);
    
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_colorMapTexture);
    glUniform1i(m_blackholeMainUniformColorMap, 1);
    
    // Draw full-screen quad
    glBindVertexArray(m_lensingVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);
    
    // Re-enable depth test
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    
    glfwSwapBuffers(m_window);
    Log("=== Render Frame Complete ===\n");
}

void Renderer::RenderStarfield(const Camera& camera, const Starfield& starfield)
{
    const std::vector<Star>& stars = starfield.GetStars();
    if (stars.empty())
        return;
    
    // Prepare star data for GPU
    std::vector<float> starData;
    starData.reserve(stars.size() * 5); // 3 for position, 1 for brightness, 1 for size
    
    for (const Star& star : stars)
    {
        starData.push_back(star.position.x);
        starData.push_back(star.position.y);
        starData.push_back(star.position.z);
        starData.push_back(star.brightness);
        starData.push_back(star.size);
    }
    
    // Update star VBO
    glBindBuffer(GL_ARRAY_BUFFER, m_starVBO);
    glBufferData(GL_ARRAY_BUFFER, starData.size() * sizeof(float), starData.data(), GL_DYNAMIC_DRAW);
    
    // Use star shader
    glUseProgram(m_starShaderProgram);
    
    // Set uniforms
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)m_width / m_height, 0.1f, 10000.0f);
    
    glUniformMatrix4fv(m_starUniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_starUniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
    
    // Disable depth write for stars (they should be behind everything)
    glDepthMask(GL_FALSE);
    
    // Bind star VAO and render
    glBindVertexArray(m_starVAO);
    glDrawArrays(GL_POINTS, 0, stars.size());
    
    // Re-enable depth write
    glDepthMask(GL_TRUE);
    
    glBindVertexArray(0);
}

void Renderer::RenderAccretionDisk(const Camera& camera, const BlackHole& blackHole, const glm::mat4& projection, float time)
{
    glm::mat4 world = glm::translate(glm::mat4(1.0f), blackHole.GetPosition());
    world = glm::scale(world, glm::vec3(blackHole.GetRadius()));
    
    glm::mat4 view = camera.GetViewMatrix();
    
    glUseProgram(m_accretionShaderProgram);
    
    glUniformMatrix4fv(m_accretionUniformWorld, 1, GL_FALSE, glm::value_ptr(world));
    glUniformMatrix4fv(m_accretionUniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_accretionUniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1f(m_accretionUniformTime, time);
    glUniform3f(m_accretionUniformColor, 1.0f, 0.6f, 0.3f);
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Disable backface culling for disk
    glDisable(GL_CULL_FACE);
    
    glBindVertexArray(m_accretionVAO);
    glDrawElements(GL_TRIANGLES, 128 * 6, GL_UNSIGNED_INT, 0);
    
    // Re-enable backface culling
    glEnable(GL_CULL_FACE);
    
    // Disable blending
    glDisable(GL_BLEND);
    
    glBindVertexArray(0);
}

void Renderer::RenderTrails(const Camera& camera, const std::vector<Planet*>& planets, const glm::mat4& projection)
{
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 world = glm::mat4(1.0f);
    
    glUseProgram(m_trailShaderProgram);
    glUniformMatrix4fv(m_trailUniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_trailUniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
    glUniformMatrix4fv(m_trailUniformWorld, 1, GL_FALSE, glm::value_ptr(world));
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    glBindVertexArray(m_trailVAO);
    
    for (Planet* planet : planets)
    {
        const std::vector<glm::vec3>& trail = planet->GetTrail();
        if (trail.size() < 2)
            continue;
        
        // Update trail VBO with planet's trail points
        glBindBuffer(GL_ARRAY_BUFFER, m_trailVBO);
        glBufferData(GL_ARRAY_BUFFER, trail.size() * sizeof(glm::vec3), trail.data(), GL_DYNAMIC_DRAW);
        
        // Set planet color
        glm::vec3 color = planet->GetColor();
        glUniform3f(m_trailUniformColor, color.x, color.y, color.z);
        
        // Draw trail as line strip
        glDrawArrays(GL_LINE_STRIP, 0, trail.size());
    }
    
    // Disable blending
    glDisable(GL_BLEND);
    
    glBindVertexArray(0);
}

void Renderer::RenderLensing(const Camera& camera, const BlackHole& blackHole, float time)
{
    glUseProgram(m_lensingShaderProgram);
    
    // Calculate camera vectors
    glm::vec3 cameraPos = camera.GetPosition();
    glm::vec3 cameraDir = camera.GetForward();
    glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraDir, cameraUp));
    
    // Set uniforms
    glUniform3f(m_lensingUniformCameraPos, cameraPos.x, cameraPos.y, cameraPos.z);
    glUniform3f(m_lensingUniformCameraDir, cameraDir.x, cameraDir.y, cameraDir.z);
    glUniform3f(m_lensingUniformCameraUp, cameraUp.x, cameraUp.y, cameraUp.z);
    glUniform3f(m_lensingUniformCameraRight, cameraRight.x, cameraRight.y, cameraRight.z);
    glUniform3f(m_lensingUniformBlackHolePos, blackHole.GetPosition().x, blackHole.GetPosition().y, blackHole.GetPosition().z);
    glUniform1f(m_lensingUniformBlackHoleRadius, blackHole.GetRadius());
    glUniform1f(m_lensingUniformBlackHoleMass, blackHole.GetMass());
    glUniform1f(m_lensingUniformTime, time);
    glUniform2f(m_lensingUniformResolution, (float)m_width, (float)m_height);
    
    // Disable depth testing for ray marching
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    
    glBindVertexArray(m_lensingVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    
    // Re-enable depth testing
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    
    glBindVertexArray(0);
}

void Renderer::RenderBlackHole(const Camera& camera, const BlackHole& blackHole, const glm::mat4& projection)
{
    char debugMsg[256];
    sprintf_s(debugMsg, "Rendering Black Hole - Radius: %.2f, Color: (%.2f, %.2f, %.2f)\n", 
             blackHole.GetRadius(), blackHole.GetColor().x, blackHole.GetColor().y, blackHole.GetColor().z);
    Log(debugMsg);
    
    glm::mat4 world = glm::translate(glm::mat4(1.0f), blackHole.GetPosition());
    world = glm::scale(world, glm::vec3(blackHole.GetRadius()));
    
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 proj = projection;
    
    glUniformMatrix4fv(m_uniformWorld, 1, GL_FALSE, glm::value_ptr(world));
    glUniformMatrix4fv(m_uniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_uniformProjection, 1, GL_FALSE, glm::value_ptr(proj));
    glUniform4f(m_uniformColor, blackHole.GetColor().x, blackHole.GetColor().y, blackHole.GetColor().z, 1.0f);
    glUniform3f(m_uniformLightPos, 0.0f, 0.0f, 0.0f);
    glUniform1f(m_uniformLightIntensity, 0.0f);
    glUniform3f(m_uniformViewPos, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
    glUniform1f(m_uniformShininess, 32.0f);
    glUniform1f(m_uniformSpecularStrength, 0.0f); // Black hole has no specular reflection
    
    Log("Calling glDrawElements with 6144 indices\n");
    glDrawElements(GL_TRIANGLES, 32 * 32 * 6, GL_UNSIGNED_INT, 0);
    Log("glDrawElements completed\n");
}

void Renderer::RenderPlanet(const Camera& camera, const Planet& planet, const glm::mat4& projection)
{
    glm::mat4 world = glm::translate(glm::mat4(1.0f), planet.GetPosition());
    world = glm::scale(world, glm::vec3(planet.GetRadius()));
    
    glm::mat4 view = camera.GetViewMatrix();
    
    glUniformMatrix4fv(m_uniformWorld, 1, GL_FALSE, glm::value_ptr(world));
    glUniformMatrix4fv(m_uniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform4f(m_uniformColor, planet.GetColor().x, planet.GetColor().y, planet.GetColor().z, 1.0f);
    glUniform3f(m_uniformViewPos, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
    glUniform1f(m_uniformShininess, 64.0f);
    glUniform1f(m_uniformSpecularStrength, 0.5f);
    // Use sun's position for lighting (will be set by RenderSun before this)
    // glUniform3f(m_uniformLightPos, 100.0f, 50.0f, 0.0f);
    // glUniform1f(m_uniformLightIntensity, 1.5f);
    
    glDrawElements(GL_TRIANGLES, 32 * 32 * 6, GL_UNSIGNED_INT, 0);
}

void Renderer::RenderSun(const Camera& camera, const Sun& sun, const glm::mat4& projection)
{
    glm::mat4 world = glm::translate(glm::mat4(1.0f), sun.GetPosition());
    world = glm::scale(world, glm::vec3(sun.GetRadius()));
    
    glm::mat4 view = camera.GetViewMatrix();
    
    glUniformMatrix4fv(m_uniformWorld, 1, GL_FALSE, glm::value_ptr(world));
    glUniformMatrix4fv(m_uniformView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(m_uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform4f(m_uniformColor, sun.GetColor().x, sun.GetColor().y, sun.GetColor().z, 1.0f);
    glUniform3f(m_uniformLightPos, sun.GetPosition().x, sun.GetPosition().y, sun.GetPosition().z);
    glUniform1f(m_uniformLightIntensity, sun.GetIntensity());
    glUniform3f(m_uniformViewPos, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
    glUniform1f(m_uniformShininess, 128.0f);
    glUniform1f(m_uniformSpecularStrength, 1.0f); // Sun is very shiny
    
    glDrawElements(GL_TRIANGLES, 32 * 32 * 6, GL_UNSIGNED_INT, 0);
}

void Renderer::Resize(int width, int height)
{
    m_width = width;
    m_height = height;
    glViewport(0, 0, width, height);
}

