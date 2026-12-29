#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include <glad/gl.h>
#include <GLFW/glfw3.h>

class Texture
{
    public:
        std::string _path;
        std::string _type;
        unsigned int _ID;
        int _regID;
        int _w;
        int _h;
        int _nrChannels;
        GLenum  _format;

        Texture() {};
        Texture(const char *texturePath, std::string type);
        ~Texture() { if (_ID != 0) glDeleteTextures(1, &_ID); };
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;
        Texture(Texture&&) noexcept;
        Texture& operator=(Texture&&) noexcept; 
        
        int generateRegID();
} ;

#endif