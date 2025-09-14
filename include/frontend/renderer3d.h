#pragma once
#include <GL/glew.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>

namespace DarkFantasy {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
    glm::vec3 color;
    
    Vertex(glm::vec3 pos = glm::vec3(0.0f), glm::vec3 norm = glm::vec3(0.0f, 1.0f, 0.0f), 
           glm::vec2 tex = glm::vec2(0.0f), glm::vec3 col = glm::vec3(1.0f))
        : position(pos), normal(norm), texCoords(tex), color(col) {}
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    GLuint VAO, VBO, EBO;
    
    Mesh(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds)
        : vertices(verts), indices(inds) {
        SetupMesh();
    }
    
    ~Mesh() {
        if (VAO) glDeleteVertexArrays(1, &VAO);
        if (VBO) glDeleteBuffers(1, &VBO);
        if (EBO) glDeleteBuffers(1, &EBO);
    }
    
private:
    void SetupMesh();
public:
    void Draw();
};

class Shader {
private:
    GLuint program;
    
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();
    
    void Use();
    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetMat4(const std::string& name, const glm::mat4& mat) const;
    
private:
    GLuint CompileShader(const std::string& source, GLenum type);
    std::string LoadShaderSource(const std::string& filepath);
};

class Camera3D {
private:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;
    
    float yaw;
    float pitch;
    float fov;
    float nearPlane;
    float farPlane;
    
    bool firstMouse;
    float lastX, lastY;
    
public:
    Camera3D(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 3.0f), 
             glm::vec3 worldUpVec = glm::vec3(0.0f, 1.0f, 0.0f),
             float yawAngle = -90.0f, float pitchAngle = 0.0f);
    
    glm::mat4 GetViewMatrix();
    glm::mat4 GetProjectionMatrix(float screenWidth, float screenHeight);
    
    void ProcessKeyboard(int direction, float deltaTime);
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);
    void ProcessMouseScroll(float yoffset);
    
    glm::vec3 GetPosition() const { return position; }
    glm::vec3 GetFront() const { return front; }
    float GetFOV() const { return fov; }
    
private:
    void UpdateCameraVectors();
};

class Renderer3D {
private:
    SDL_Window* window;
    SDL_GLContext glContext;
    int screenWidth, screenHeight;
    
    // Core shaders
    std::unique_ptr<Shader> basicShader;
    std::unique_ptr<Shader> characterShader;
    std::unique_ptr<Shader> terrainShader;
    
    // Camera
    std::unique_ptr<Camera3D> camera;
    
    // Lighting
    glm::vec3 lightPosition;
    glm::vec3 lightColor;
    glm::vec3 ambientColor;
    
    // Meshes cache
    std::unordered_map<std::string, std::unique_ptr<Mesh>> meshes;
    
public:
    Renderer3D();
    ~Renderer3D();
    
    // Initialization
    bool Initialize(SDL_Window* win, int width, int height);
    void Shutdown();
    
    // Frame management
    void BeginFrame();
    void EndFrame();
    void Clear(glm::vec3 clearColor = glm::vec3(0.1f, 0.1f, 0.15f));
    
    // Camera access
    Camera3D* GetCamera() { return camera.get(); }
    
    // Rendering functions
    void DrawMesh(const std::string& meshName, const glm::mat4& modelMatrix, const glm::vec3& color = glm::vec3(1.0f));
    void DrawPlayerArm(const glm::vec3& armPosition, float armAngle, bool hasWeapon = true);
    void DrawNPC(const glm::vec3& position, const glm::vec3& color, bool isAlive = true);
    void DrawTerrain(const glm::vec3& position, float size = 1.0f);
    
    // Mesh management
    void CreatePlayerArmMesh();
    void CreateNPCMesh();
    void CreateTerrainTileMesh();
    void CreateSwordMesh();
    
    // Utility
    glm::vec3 ScreenToWorldRay(float mouseX, float mouseY);
    int GetScreenWidth() const { return screenWidth; }
    int GetScreenHeight() const { return screenHeight; }
    
private:
    bool LoadShaders();
    void SetupLighting();
    void CreateBasicMeshes();
    
    // Mesh creation helpers
    std::unique_ptr<Mesh> CreateCubeMesh(float size = 1.0f);
    std::unique_ptr<Mesh> CreateSphereMesh(float radius = 1.0f, int segments = 16);
    std::unique_ptr<Mesh> CreatePlaneMesh(float width = 1.0f, float height = 1.0f);
};

} // namespace DarkFantasy
