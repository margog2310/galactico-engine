#ifndef MODEL_HPP
#define MODEL_HPP

#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class ResourceManager;
class Shader;
class Texture;
class Mesh;
struct MeshTexture;

class Model
{
    private:
        ResourceManager* _resources;
        std::string _directory;
        bool gammaCorrection;
        std::vector<Mesh> _meshes;

        void loadModel(std::string path);
        void processNode(aiNode *node, const aiScene *scene);
        Mesh processMesh(aiMesh *mesh, const aiScene *scene);
        std::vector<MeshTexture> loadMaterialTextures(aiMaterial *material, aiTextureType type, const std::string& typeName);

    public:
        Model() {};
        Model(ResourceManager& resources, const char *path, bool gamma = false): _resources(&resources), gammaCorrection(gamma) { loadModel(path); };
        ~Model() {};
        Model(const Model&) = delete;
        Model& operator=(const Model&) = delete;
        Model(Model&&) noexcept;
        Model& operator=(Model&&) noexcept; 
        
        void draw(Shader &shader);
        unsigned int meshCount() const
        {
            return static_cast<unsigned int>(_meshes.size());
        }
} ;

#endif