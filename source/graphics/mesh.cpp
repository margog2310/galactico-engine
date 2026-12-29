#include "galactico.hpp"

Mesh::Mesh(Mesh&& other) noexcept : _VAO(other._VAO),
                                    _VBO(other._VBO),
                                    _EBO(other._EBO),
                                    _vertices(std::move(other._vertices)),
                                    _indices(std::move(other._indices)),
                                    _textures(std::move(other._textures))
{
    other._VAO = 0;
    other._VBO = 0;
    other._EBO = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other)
    {
        if (_VAO != 0)
            glDeleteVertexArrays(1, &_VAO);
        if (_VBO != 0)
            glDeleteBuffers(1, &_VBO);
        if (_EBO != 0)
            glDeleteBuffers(1, &_EBO);
        _VAO = other._VAO;
        _VBO = other._VBO;
        _EBO = other._EBO;
        _vertices = std::move(other._vertices);
        _indices = std::move(other._indices);
        _textures = std::move(other._textures);
        other._VAO = 0;
        other._VBO = 0;
        other._EBO = 0;
    }
    return *this;
}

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

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<MeshTexture> textures)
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
    shader.use();
    for (unsigned int idx = 0; idx < _textures.size(); ++idx)
    {
        const MeshTexture& meshTexture = _textures[idx];
        const Texture* texture = meshTexture.texture.get();
        if (!texture || texture->_ID == 0)
            continue;

        glActiveTexture(GL_TEXTURE0 + idx);

        const std::string &type = meshTexture.type;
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

        glBindTexture(GL_TEXTURE_2D, texture->_ID);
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
    if (_VAO != 0)
        glDeleteVertexArrays(1, &_VAO);
    if (_VBO != 0)
        glDeleteBuffers(1, &_VBO);
    if (_EBO != 0)
        glDeleteBuffers(1, &_EBO);
}