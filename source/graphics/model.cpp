#include "galactico.hpp"
#include <cctype>

std::vector<Texture> Model::loadMaterialTextures(aiMaterial *material, aiTextureType type, std::string typeName)
{
    std::vector<Texture> textures;
    for (unsigned int idx {0}; idx < material->GetTextureCount(type); ++idx)
    {
        aiString str;
        material->GetTexture(type, idx, &str);
        const auto texturePath = (std::filesystem::path(_directory) / str.C_Str()).lexically_normal();
        bool skip = false;
        for (unsigned int i {0}; i < _textures_loaded.size(); ++i)
        {
            if (std::filesystem::path(_textures_loaded[i]._path).lexically_normal() == texturePath)
            {
                Texture loaded = _textures_loaded[i];
                loaded._type = typeName;
                textures.push_back(loaded);
                skip = true;
                break ;
            }
        }
        if (!skip)
        {
            const std::string resolvedPath = texturePath.string();
            Texture texture(resolvedPath.c_str(), typeName);
            textures.push_back(texture);
            _textures_loaded.push_back(texture);
        }
    }
    return textures;
}

Mesh Model::processMesh(aiMesh *mesh, const aiScene *scene)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;
    for (unsigned int idx {0}; idx < mesh->mNumVertices; ++idx)
    {
        Vertex vertex {};
        glm::vec3 vector;
        vector.x = mesh->mVertices[idx].x;
        vector.y = mesh->mVertices[idx].y;
        vector.z = mesh->mVertices[idx].z;
        vertex.position = vector;
        if (mesh->HasNormals())
        {
            vector.x = mesh->mNormals[idx].x;
            vector.y = mesh->mNormals[idx].y;
            vector.z = mesh->mNormals[idx].z;
            vertex.normal = vector;
        }
        if (mesh->mTextureCoords[0])
        {
            glm::vec3 vec;
            vec.x = mesh->mTextureCoords[0][idx].x;
            vec.y = mesh->mTextureCoords[0][idx].y;
            vertex.texCoord = vec;
        }
        else
            vertex.texCoord = glm::vec2(0.0f, 0.0f);
        if (mesh->HasTangentsAndBitangents())
        {
            vector.x = mesh->mTangents[idx].x;
            vector.y = mesh->mTangents[idx].y;
            vector.z = mesh->mTangents[idx].z;
            vertex.tangent = vector;
            vector.x = mesh->mBitangents[idx].x;
            vector.y = mesh->mBitangents[idx].y;
            vector.z = mesh->mBitangents[idx].z;
            vertex.bitangent = vector;
        }        
        vertices.push_back(vertex);
    }
    for (unsigned int idx {0}; idx < mesh->mNumFaces; ++idx)
    {
        aiFace face = mesh->mFaces[idx];
        for (unsigned int i {0}; i < face.mNumIndices; ++i)
            indices.push_back(face.mIndices[i]);
    }
    aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];
    auto albedo = loadMaterialTextures(material, aiTextureType_BASE_COLOR, "texture_albedo");
    if (albedo.empty())
        albedo = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_albedo");
    auto loadExternalMap = [this](const std::vector<std::string> &suffixes, const std::string &typeName)
    {
        const auto textureDirectory = std::filesystem::path(_directory) / "textures";
        std::vector<std::filesystem::path> candidates;
        if (std::filesystem::is_directory(textureDirectory))
        {
            for (const auto &entry : std::filesystem::directory_iterator(textureDirectory))
            {
                if (!entry.is_regular_file())
                    continue;
                std::string stem = entry.path().stem().string();
                std::transform(stem.begin(), stem.end(), stem.begin(),
                    [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
                if (std::any_of(suffixes.begin(), suffixes.end(),
                    [&stem](const std::string &suffix) { return stem.ends_with(suffix); }))
                    candidates.push_back(entry.path().lexically_normal());
            }
        }
        if (candidates.size() == 1)
        {
            const auto &texturePath = candidates.front();
            const auto loaded = std::find_if(_textures_loaded.begin(), _textures_loaded.end(),
                [&texturePath](const Texture &texture)
                {
                    return std::filesystem::path(texture._path).lexically_normal() == texturePath;
                });
            if (loaded != _textures_loaded.end())
            {
                Texture texture = *loaded;
                texture._type = typeName;
                return std::vector<Texture>{texture};
            }
            const std::string resolvedPath = texturePath.string();
            Texture texture(resolvedPath.c_str(), typeName);
            _textures_loaded.push_back(texture);
            std::cout << "Using external " << typeName << " map: " << texturePath << '\n';
            return std::vector<Texture>{texture};
        }
        else if (candidates.size() > 1)
            std::cerr << "Multiple external " << typeName << " maps found in "
                      << textureDirectory << '\n';
        return std::vector<Texture>{};
    };
    if (albedo.empty())
        albedo = loadExternalMap({"_albedo", "_basecolor", "_base_color", "_diffuse"}, "texture_albedo");
    auto metallic = loadMaterialTextures(material, aiTextureType_METALNESS, "texture_metallic");
    if (metallic.empty())
        metallic = loadExternalMap({"_metallic", "_metalness", "_metal"}, "texture_metallic");
    auto roughness = loadMaterialTextures(material, aiTextureType_DIFFUSE_ROUGHNESS, "texture_roughness");
    if (roughness.empty())
        roughness = loadExternalMap({"_roughness", "_rough"}, "texture_roughness");
    auto ao = loadMaterialTextures(material, aiTextureType_AMBIENT_OCCLUSION, "texture_ao");
    if (ao.empty())
        ao = loadExternalMap({"_ao", "_occlusion", "_ambientocclusion", "_ambient_occlusion"}, "texture_ao");
    auto normal = loadMaterialTextures(material, aiTextureType_NORMALS, "texture_normal");
    if (normal.empty())
        normal = loadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
    if (normal.empty())
        normal = loadExternalMap({"_normal", "_normal_gl", "_normal_dx"}, "texture_normal");
    for (auto *maps : {&albedo, &metallic, &roughness, &ao, &normal})
        textures.insert(textures.end(), maps->begin(), maps->end());
    return Mesh(vertices, indices, textures);
}

void Model::processNode(aiNode *node, const aiScene *scene)
{
    for (unsigned int idx {0}; idx < node->mNumMeshes; ++idx)
    {
        aiMesh *mesh = scene->mMeshes[node->mMeshes[idx]];
        _meshes.push_back(processMesh(mesh, scene));
    }
    for (unsigned int idx {0}; idx < node->mNumChildren; ++idx)
        processNode(node->mChildren[idx], scene);
}

void Model::loadModel(std::string path)
{
    Assimp::Importer import;
    const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace | aiProcess_PreTransformVertices);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return ;
    }
    _directory = std::filesystem::path(path).parent_path().string();
    processNode(scene->mRootNode, scene);
    std::cout << "Model loaded successfully!\n";
    std::cout << "Meshes: " << _meshes.size() << '\n';
}

void Model::draw(Shader &shader)
{
    for (unsigned int idx {0}; idx < _meshes.size(); ++idx)
        _meshes[idx].draw(shader);
}