#include "renderer3d.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

namespace DarkFantasy {

// Mesh implementation
void Mesh::SetupMesh() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    glBindVertexArray(VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    
    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    
    // Texture coordinates
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
    glEnableVertexAttribArray(2);
    
    // Color
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(3);
    
    glBindVertexArray(0);
}

void Mesh::Draw() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// Shader implementation
Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexCode = LoadShaderSource(vertexPath);
    std::string fragmentCode = LoadShaderSource(fragmentPath);
    
    GLuint vertex = CompileShader(vertexCode, GL_VERTEX_SHADER);
    GLuint fragment = CompileShader(fragmentCode, GL_FRAGMENT_SHADER);
    
    program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    
    GLint success;
    GLchar infoLog[1024];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 1024, NULL, infoLog);
        std::cerr << "Shader program linking failed: " << infoLog << std::endl;
    }
    
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

Shader::~Shader() {
    if (program) {
        glDeleteProgram(program);
    }
}

void Shader::Use() {
    glUseProgram(program);
}

void Shader::SetBool(const std::string& name, bool value) const {
    glUniform1i(glGetUniformLocation(program, name.c_str()), (int)value);
}

void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(program, name.c_str()), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(program, name.c_str()), value);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(program, name.c_str()), 1, &value[0]);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& mat) const {
    glUniformMatrix4fv(glGetUniformLocation(program, name.c_str()), 1, GL_FALSE, &mat[0][0]);
}

GLuint Shader::CompileShader(const std::string& source, GLenum type) {
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    
    GLint success;
    GLchar infoLog[1024];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 1024, NULL, infoLog);
        std::cerr << "Shader compilation failed: " << infoLog << std::endl;
    }
    
    return shader;
}

std::string Shader::LoadShaderSource(const std::string& filepath) {
    std::ifstream shaderFile;
    std::stringstream shaderStream;
    
    shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        shaderFile.open(filepath);
        shaderStream << shaderFile.rdbuf();
        shaderFile.close();
        return shaderStream.str();
    } catch (std::ifstream::failure& e) {
        // If file doesn't exist, return embedded shader code
        if (filepath.find("vertex") != std::string::npos) {
            return R"(
                #version 330 core
                layout (location = 0) in vec3 aPos;
                layout (location = 1) in vec3 aNormal;
                layout (location = 2) in vec2 aTexCoords;
                layout (location = 3) in vec3 aColor;
                
                out vec3 FragPos;
                out vec3 Normal;
                out vec2 TexCoords;
                out vec3 Color;
                
                uniform mat4 model;
                uniform mat4 view;
                uniform mat4 projection;
                
                void main() {
                    FragPos = vec3(model * vec4(aPos, 1.0));
                    Normal = mat3(transpose(inverse(model))) * aNormal;
                    TexCoords = aTexCoords;
                    Color = aColor;
                    
                    gl_Position = projection * view * vec4(FragPos, 1.0);
                }
            )";
        } else {
            return R"(
                #version 330 core
                out vec4 FragColor;
                
                in vec3 FragPos;
                in vec3 Normal;
                in vec2 TexCoords;
                in vec3 Color;
                
                uniform vec3 lightPos;
                uniform vec3 lightColor;
                uniform vec3 viewPos;
                uniform vec3 objectColor;
                
                void main() {
                    // Ambient
                    float ambientStrength = 0.3;
                    vec3 ambient = ambientStrength * lightColor;
                    
                    // Diffuse
                    vec3 norm = normalize(Normal);
                    vec3 lightDir = normalize(lightPos - FragPos);
                    float diff = max(dot(norm, lightDir), 0.0);
                    vec3 diffuse = diff * lightColor;
                    
                    // Specular
                    float specularStrength = 0.5;
                    vec3 viewDir = normalize(viewPos - FragPos);
                    vec3 reflectDir = reflect(-lightDir, norm);
                    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
                    vec3 specular = specularStrength * spec * lightColor;
                    
                    vec3 result = (ambient + diffuse + specular) * objectColor * Color;
                    FragColor = vec4(result, 1.0);
                }
            )";
        }
    }
}

// Camera3D implementation
Camera3D::Camera3D(glm::vec3 pos, glm::vec3 worldUpVec, float yawAngle, float pitchAngle)
    : front(glm::vec3(0.0f, 0.0f, -1.0f)), fov(45.0f), nearPlane(0.1f), farPlane(100.0f),
      firstMouse(true), lastX(400.0f), lastY(300.0f) {
    position = pos;
    worldUp = worldUpVec;
    yaw = yawAngle;
    pitch = pitchAngle;
    UpdateCameraVectors();
}

glm::mat4 Camera3D::GetViewMatrix() {
    return glm::lookAt(position, position + front, up);
}

glm::mat4 Camera3D::GetProjectionMatrix(float screenWidth, float screenHeight) {
    return glm::perspective(glm::radians(fov), screenWidth / screenHeight, nearPlane, farPlane);
}

void Camera3D::ProcessKeyboard(int direction, float deltaTime) {
    float velocity = 5.0f * deltaTime;
    if (direction == 0) // Forward
        position += front * velocity;
    if (direction == 1) // Backward
        position -= front * velocity;
    if (direction == 2) // Left
        position -= right * velocity;
    if (direction == 3) // Right
        position += right * velocity;
}

void Camera3D::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    
    yaw += xoffset;
    pitch += yoffset;
    
    if (constrainPitch) {
        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;
    }
    
    UpdateCameraVectors();
}

void Camera3D::ProcessMouseScroll(float yoffset) {
    fov -= (float)yoffset;
    if (fov < 1.0f) fov = 1.0f;
    if (fov > 45.0f) fov = 45.0f;
}

void Camera3D::UpdateCameraVectors() {
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);
    
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

// Renderer3D implementation
Renderer3D::Renderer3D() : window(nullptr), glContext(nullptr), screenWidth(1280), screenHeight(720),
                          lightPosition(5.0f, 10.0f, 5.0f), lightColor(1.0f, 0.9f, 0.8f), ambientColor(0.2f, 0.2f, 0.3f) {
}

Renderer3D::~Renderer3D() {
    Shutdown();
}

bool Renderer3D::Initialize(SDL_Window* win, int width, int height) {
    window = win;
    screenWidth = width;
    screenHeight = height;
    
    // Set OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    
    // Create OpenGL context
    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
        std::cerr << "Failed to create OpenGL context: " << SDL_GetError() << std::endl;
        return false;
    }
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return false;
    }
    
    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    // Set viewport
    glViewport(0, 0, screenWidth, screenHeight);
    
    // Initialize camera at first-person position
    camera = std::make_unique<Camera3D>(glm::vec3(0.0f, 1.7f, 0.0f)); // Eye level height
    
    // Load shaders and create meshes
    if (!LoadShaders()) {
        std::cerr << "Failed to load shaders" << std::endl;
        return false;
    }
    
    CreateBasicMeshes();
    SetupLighting();
    
    std::cout << "3D OpenGL renderer initialized successfully!" << std::endl;
    return true;
}

void Renderer3D::Shutdown() {
    meshes.clear();
    basicShader.reset();
    characterShader.reset();
    terrainShader.reset();
    camera.reset();
    
    if (glContext) {
        SDL_GL_DeleteContext(glContext);
        glContext = nullptr;
    }
}

void Renderer3D::BeginFrame() {
    Clear();
}

void Renderer3D::EndFrame() {
    SDL_GL_SwapWindow(window);
}

void Renderer3D::Clear(glm::vec3 clearColor) {
    glClearColor(clearColor.r, clearColor.g, clearColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

bool Renderer3D::LoadShaders() {
    try {
        basicShader = std::make_unique<Shader>("shaders/basic.vert", "shaders/basic.frag");
        characterShader = std::make_unique<Shader>("shaders/character.vert", "shaders/character.frag");
        terrainShader = std::make_unique<Shader>("shaders/terrain.vert", "shaders/terrain.frag");
        return true;
    } catch (...) {
        std::cerr << "Failed to create shaders" << std::endl;
        return false;
    }
}

void Renderer3D::SetupLighting() {
    // Dark fantasy lighting setup
    lightPosition = glm::vec3(0.0f, 20.0f, 0.0f);  // High overhead light
    lightColor = glm::vec3(0.8f, 0.6f, 0.4f);      // Warm torch-like light
    ambientColor = glm::vec3(0.1f, 0.1f, 0.2f);    // Dark blue ambient
}

void Renderer3D::CreateBasicMeshes() {
    CreatePlayerArmMesh();
    CreateNPCMesh(); 
    CreateTerrainTileMesh();
    CreateSwordMesh();
}

void Renderer3D::DrawMesh(const std::string& meshName, const glm::mat4& modelMatrix, const glm::vec3& color) {
    auto meshIt = meshes.find(meshName);
    if (meshIt == meshes.end()) return;
    
    basicShader->Use();
    
    // Set matrices
    basicShader->SetMat4("model", modelMatrix);
    basicShader->SetMat4("view", camera->GetViewMatrix());
    basicShader->SetMat4("projection", camera->GetProjectionMatrix(screenWidth, screenHeight));
    
    // Set lighting
    basicShader->SetVec3("lightPos", lightPosition);
    basicShader->SetVec3("lightColor", lightColor);
    basicShader->SetVec3("viewPos", camera->GetPosition());
    basicShader->SetVec3("objectColor", color);
    
    meshIt->second->Draw();
}

void Renderer3D::DrawPlayerArm(const glm::vec3& armPosition, float armAngle, bool hasWeapon) {
    // Draw the player's arm in first-person view
    glm::mat4 armModel = glm::mat4(1.0f);
    armModel = glm::translate(armModel, armPosition);
    armModel = glm::rotate(armModel, armAngle, glm::vec3(0.0f, 1.0f, 0.0f));
    
    DrawMesh("playerArm", armModel, glm::vec3(0.8f, 0.6f, 0.4f)); // Skin color
    
    if (hasWeapon) {
        // Draw sword attached to hand
        glm::mat4 swordModel = armModel;
        swordModel = glm::translate(swordModel, glm::vec3(0.0f, 0.0f, -0.8f));
        DrawMesh("sword", swordModel, glm::vec3(0.7f, 0.7f, 0.8f)); // Steel color
    }
}

void Renderer3D::DrawNPC(const glm::vec3& position, const glm::vec3& color, bool isAlive) {
    glm::mat4 npcModel = glm::mat4(1.0f);
    npcModel = glm::translate(npcModel, position);
    
    if (!isAlive) {
        // Fallen over if dead
        npcModel = glm::rotate(npcModel, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    }
    
    DrawMesh("npc", npcModel, color);
}

void Renderer3D::DrawTerrain(const glm::vec3& position, float size) {
    glm::mat4 terrainModel = glm::mat4(1.0f);
    terrainModel = glm::translate(terrainModel, position);
    terrainModel = glm::scale(terrainModel, glm::vec3(size));
    
    DrawMesh("terrain", terrainModel, glm::vec3(0.3f, 0.25f, 0.2f)); // Dark stone color
}

// Mesh creation methods would be implemented here...
void Renderer3D::CreatePlayerArmMesh() {
    // Create a detailed arm mesh for first-person view
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    // Forearm (cylindrical shape)
    float armLength = 0.8f;
    float armRadius = 0.05f;
    int segments = 8;
    
    for (int i = 0; i <= segments; ++i) {
        float angle = 2.0f * M_PI * i / segments;
        float x = armRadius * cos(angle);
        float z = armRadius * sin(angle);
        
        // Bottom of arm (at shoulder)
        vertices.emplace_back(glm::vec3(x, 0.0f, z), glm::vec3(x, 0.0f, z), glm::vec2(0.0f), glm::vec3(1.0f));
        // Top of arm (at hand)
        vertices.emplace_back(glm::vec3(x, -armLength, z), glm::vec3(x, 0.0f, z), glm::vec2(1.0f), glm::vec3(1.0f));
    }
    
    // Hand (sphere-like shape)
    float handSize = 0.08f;
    vertices.emplace_back(glm::vec3(0.0f, -armLength - handSize, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f), 
                         glm::vec2(0.5f), glm::vec3(1.0f));
    
    // Generate indices for arm cylinder
    for (int i = 0; i < segments; ++i) {
        int current = i * 2;
        int next = ((i + 1) % (segments + 1)) * 2;
        
        // Two triangles per segment
        indices.push_back(current);
        indices.push_back(next);
        indices.push_back(current + 1);
        
        indices.push_back(next);
        indices.push_back(next + 1);
        indices.push_back(current + 1);
    }
    
    meshes["playerArm"] = std::make_unique<Mesh>(vertices, indices);
}

void Renderer3D::CreateNPCMesh() {
    // Create a humanoid NPC with a simple face
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    // Body (box shape)
    float bodyWidth = 0.4f, bodyHeight = 1.2f, bodyDepth = 0.2f;
    
    // Front face with simple features
    vertices.emplace_back(glm::vec3(-bodyWidth/2, bodyHeight, bodyDepth/2), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.0f, 1.0f), glm::vec3(1.0f, 0.8f, 0.6f)); // Face color
    vertices.emplace_back(glm::vec3(bodyWidth/2, bodyHeight, bodyDepth/2), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(1.0f, 1.0f), glm::vec3(1.0f, 0.8f, 0.6f));
    vertices.emplace_back(glm::vec3(bodyWidth/2, 0.0f, bodyDepth/2), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(1.0f, 0.0f), glm::vec3(0.6f, 0.4f, 0.3f)); // Body color
    vertices.emplace_back(glm::vec3(-bodyWidth/2, 0.0f, bodyDepth/2), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.0f, 0.0f), glm::vec3(0.6f, 0.4f, 0.3f));
    
    // Eyes (darker spots)
    vertices.emplace_back(glm::vec3(-0.1f, bodyHeight - 0.15f, bodyDepth/2 + 0.01f), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.3f, 0.8f), glm::vec3(0.1f, 0.1f, 0.1f)); // Left eye
    vertices.emplace_back(glm::vec3(0.1f, bodyHeight - 0.15f, bodyDepth/2 + 0.01f), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.7f, 0.8f), glm::vec3(0.1f, 0.1f, 0.1f)); // Right eye
    
    // Simple face quad
    indices.insert(indices.end(), {0, 1, 2, 2, 3, 0});
    
    meshes["npc"] = std::make_unique<Mesh>(vertices, indices);
}

void Renderer3D::CreateTerrainTileMesh() {
    meshes["terrain"] = CreatePlaneMesh(2.0f, 2.0f); // 2x2 meter tiles
}

void Renderer3D::CreateSwordMesh() {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    // Simple sword shape
    float bladeLength = 1.0f;
    float bladeWidth = 0.05f;
    
    // Blade vertices
    vertices.emplace_back(glm::vec3(0.0f, 0.0f, -bladeLength), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.5f, 1.0f), glm::vec3(0.8f, 0.8f, 0.9f)); // Tip
    vertices.emplace_back(glm::vec3(-bladeWidth, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.0f, 0.0f), glm::vec3(0.8f, 0.8f, 0.9f)); // Base left
    vertices.emplace_back(glm::vec3(bladeWidth, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(1.0f, 0.0f), glm::vec3(0.8f, 0.8f, 0.9f)); // Base right
    
    // Handle
    vertices.emplace_back(glm::vec3(0.0f, 0.0f, 0.2f), glm::vec3(0.0f, 0.0f, 1.0f), 
                         glm::vec2(0.5f, 0.0f), glm::vec3(0.4f, 0.2f, 0.1f)); // Handle end
    
    // Blade triangle
    indices.insert(indices.end(), {0, 1, 2});
    // Handle line (simplified)
    indices.insert(indices.end(), {1, 2, 3});
    
    meshes["sword"] = std::make_unique<Mesh>(vertices, indices);
}

std::unique_ptr<Mesh> Renderer3D::CreatePlaneMesh(float width, float height) {
    std::vector<Vertex> vertices = {
        Vertex(glm::vec3(-width/2, 0.0f, -height/2), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f)),
        Vertex(glm::vec3(width/2, 0.0f, -height/2), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
        Vertex(glm::vec3(width/2, 0.0f, height/2), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 1.0f)),
        Vertex(glm::vec3(-width/2, 0.0f, height/2), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(0.0f, 1.0f))
    };
    
    std::vector<unsigned int> indices = {0, 1, 2, 2, 3, 0};
    
    return std::make_unique<Mesh>(vertices, indices);
}

glm::vec3 Renderer3D::ScreenToWorldRay(float mouseX, float mouseY) {
    // Convert screen coordinates to normalized device coordinates
    float x = (2.0f * mouseX) / screenWidth - 1.0f;
    float y = 1.0f - (2.0f * mouseY) / screenHeight;
    
    // Create ray in view space
    glm::vec4 rayClip = glm::vec4(x, y, -1.0f, 1.0f);
    
    // Transform to eye coordinates
    glm::mat4 projInverse = glm::inverse(camera->GetProjectionMatrix(screenWidth, screenHeight));
    glm::vec4 rayEye = projInverse * rayClip;
    rayEye = glm::vec4(rayEye.x, rayEye.y, -1.0f, 0.0f);
    
    // Transform to world coordinates
    glm::mat4 viewInverse = glm::inverse(camera->GetViewMatrix());
    glm::vec4 rayWorld = viewInverse * rayEye;
    
    return glm::normalize(glm::vec3(rayWorld));
}

} // namespace DarkFantasy
