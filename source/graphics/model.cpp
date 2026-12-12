#include "galactico.hpp"

std::vector<Texture> Model::loadMaterialTextures(aiMaterial *material, aiTextureType type, std::string typeName)
{
    std::vector<Texture> textures;
    for (unsigned int idx {0}; idx < material->GetTextureCount(type); ++idx)
    {
        aiString str;
        material->GetTexture(type, idx, &str);
        bool skip = false;
        for (unsigned int i {0}; i < _textures_loaded.size(); ++i)
        {
            if (std::strcmp(_textures_loaded[i]._path.data(), str.C_Str()) == 0)
            {
                textures.push_back(_textures_loaded[i]);
                skip = true;
                break ;
            }
        }
        if (!skip)
        {
            Texture texture = Texture((_directory + '/' + str.C_Str()).c_str(), typeName);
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
    auto metallic = loadMaterialTextures(material, aiTextureType_METALNESS, "texture_metallic");
    auto roughness = loadMaterialTextures(material, aiTextureType_DIFFUSE_ROUGHNESS, "texture_roughness");
    auto ao = loadMaterialTextures(material, aiTextureType_AMBIENT_OCCLUSION, "texture_ao");
    auto normal = loadMaterialTextures(material, aiTextureType_NORMALS, "texture_normal");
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
    const aiScene *scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace | aiProcess_PreTransformVertices);
    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return ;
    }
    _directory = path.substr(0, path.find_last_of('/'));
    processNode(scene->mRootNode, scene);
    std::cout << "Model loaded successfully!\n";
    std::cout << "Meshes: " << _meshes.size() << '\n';
}

void Model::draw(Shader &shader)
{
    for (unsigned int idx {0}; idx < _meshes.size(); ++idx)
        _meshes[idx].draw(shader);
}