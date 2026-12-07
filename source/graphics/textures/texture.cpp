#include "galactico.hpp"

Texture::Texture(const char *texturePath)
{
    glGenTextures(1, &_ID);
    glBindTexture(GL_TEXTURE_2D, _ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(texturePath, &_w, &_h, &_nrChannels, 0);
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
            _format = GL_RGBA;
    };
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, _format, _w, _h, 0, _format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
        std::cout << "Failed to load texture. - dirt.png" << std::endl;
    stbi_image_free(data);
}