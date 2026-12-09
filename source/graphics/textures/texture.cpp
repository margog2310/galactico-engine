#include "galactico.hpp"

Texture::Texture(const char *texturePath, std::string type)
{
    _path = texturePath;
    _type = type;
    _regID = generateRegID();
    glGenTextures(1, &_ID);
    glBindTexture(GL_TEXTURE_2D, _ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(_path.c_str(), &_w, &_h, &_nrChannels, 0);
    if (!data)
    {
        std::cerr << "Failed to load texture: " << _path << '\n';
        std::cerr << "Reason: " << stbi_failure_reason() << '\n';
        return;
    }
    switch(_nrChannels)
    {
        case 1:
            _format = GL_RED;
            break ;
        case 3:
            _format = GL_RGB;
            break ;
        case 4:
            _format = GL_RGBA;
            break ;
        default:
            std::cerr << "Unsupported channel count: " << _nrChannels << '\n';
            stbi_image_free(data);
            return;
    };
    glTexImage2D(GL_TEXTURE_2D, 0, _format, _w, _h, 0, _format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);
}

int Texture::generateRegID()
{
    static int id {0};
    return id++;
}