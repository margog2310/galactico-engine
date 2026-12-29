#ifndef MESH_HPP
#define MESH_HPP

#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define MAX_BONE_INFLUENCE 4

class ResourceManager;
class Shader;
class Texture;
class Mesh;

struct MeshTexture
{
    std::shared_ptr<Texture> texture;
    std::string type;
} ;
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
    glm::vec3 tangent;
    glm::vec3 bitangent;
    int mBoneIDs[MAX_BONE_INFLUENCE];
    float mWeights[MAX_BONE_INFLUENCE];
} ;

class Mesh
{
    private:
        unsigned int _VAO {0};
        unsigned int _VBO {0};
        unsigned int _EBO {0};
        
        void setup();
    public:
        std::vector<Vertex> _vertices;
        std::vector<unsigned int>    _indices;
        std::vector<MeshTexture>    _textures;

        Mesh();
        ~Mesh();
        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<MeshTexture> textures);
        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;
        Mesh(Mesh&&) noexcept;
        Mesh& operator=(Mesh&&) noexcept; 
        
        void draw(Shader &shader);
} ;

#endif