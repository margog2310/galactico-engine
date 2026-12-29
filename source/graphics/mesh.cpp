#include "galactico.hpp"

void Mesh::setup()
{
    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);
    glGenBuffers(1, &_EBO);
    glBindVertexArray(_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices.size() * sizeof(Vertex), _vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, _indices.size() * sizeof(unsigned int), _indices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0); // positions
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(1); // normals
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2); // tex coords
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(3); // tangent
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
    glEnableVertexAttribArray(4); // bitangent
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, bitangent));
	glEnableVertexAttribArray(5); // ids
	glVertexAttribIPointer(5, 4, GL_INT, sizeof(Vertex), (void*)offsetof(Vertex, mBoneIDs));
	glEnableVertexAttribArray(6); // weights
	glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, mWeights));
    glBindVertexArray(0);
}

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
{
    _vertices = vertices;
    _indices = indices;
    _textures = textures;
    setup();
}

void Mesh::draw(Shader &shader)
{
    if (_indices.empty() || _VAO == 0)
        return ;
    // bool hasDiffuse = false;
    // bool hasSpecular = false;
    // bool hasEmission = false;
    shader.use();
    // for (unsigned int idx {0}; idx < _textures.size(); ++idx)
    // {
    //     if (_textures[idx]._ID == 0)
    //         continue ;
    //     glActiveTexture(GL_TEXTURE0 + idx);
    //     std::string name = _textures[idx]._type;
    //     if (name == "texture_diffuse")
    //     {
    //         shader.setInt("material.diffuse", idx);
    //         hasDiffuse = true;
    //     }
    //     else if (name == "texture_specular")
    //     {
    //         shader.setInt("material.specular", idx);
    //         hasSpecular = true;
    //     }
    //     else if (name == "texture_emission")
    //     {
    //         shader.setInt("material.emission", idx);
    //         hasEmission = true;
    //     }
    //     glBindTexture(GL_TEXTURE_2D, _textures[idx]._ID);
    // }
    for (unsigned int idx = 0; idx < _textures.size(); ++idx)
    {
        if (_textures[idx]._ID == 0)
            continue;

        glActiveTexture(GL_TEXTURE0 + idx);

        const std::string &type = _textures[idx]._type;
        if (type == "texture_albedo")
            shader.setInt("material.albedo", idx);
        else if (type == "texture_metallic")
            shader.setInt("material.metallic", idx);
        else if (type == "texture_roughness")
            shader.setInt("material.roughness", idx);
        else if (type == "texture_ao")
            shader.setInt("material.ao", idx);
        else if (type == "texture_normal")
            shader.setInt("material.normal", idx);

        glBindTexture(GL_TEXTURE_2D, _textures[idx]._ID);
    }
    // shader.setBool("material.hasDiffuse", hasDiffuse);
    // shader.setBool("material.hasSpecular", hasSpecular);
    // shader.setBool("material.hasEmission", hasEmission);
    // shader.setFloat("material.shininess", 32.0f);
    glBindVertexArray(_VAO);
    glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(_indices.size()), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
    glActiveTexture(GL_TEXTURE0);
}

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &_VAO);
    glDeleteBuffers(1, &_VBO);
    glDeleteBuffers(1, &_EBO);
}