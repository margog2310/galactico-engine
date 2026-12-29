#ifndef MODEL_HPP
#define MODEL_HPP

#include <string>
#include <vector>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class Shader;
class Texture;
class Mesh;

class Model
{
    private:
        std::vector<Mesh> _meshes;
        std::vector<Texture> _textures_loaded;
        std::string _directory;
        bool gammaCorrection;

        void loadModel(std::string path);
        void processNode(aiNode *node, const aiScene *scene);
        Mesh processMesh(aiMesh *mesh, const aiScene *scene);
        std::vector<Texture> loadMaterialTextures(aiMaterial *material, aiTextureType type, std::string typeName);

    public:
        Model() {};
        Model(const char *path, bool gamma = false): gammaCorrection(gamma) { loadModel(path); };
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