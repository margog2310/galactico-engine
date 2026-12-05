#include "galactico.hpp"

Shader::Shader(const char* vertexPath, const char* fragPath)
{
    std::string vertexShaderSource;
    std::string fragShaderSource;
    std::ifstream vertexFile;
    std::ifstream fragFile;
    vertexFile.exceptions (std::ifstream::failbit | std::ifstream::badbit); // check if ifstream can throw exceptions
    fragFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        vertexFile.open(vertexPath);
        fragFile.open(fragPath);
        std::stringstream vertexStream;
        std::stringstream fragStream;
        vertexStream << vertexFile.rdbuf();
        fragStream << fragFile.rdbuf();
        vertexFile.close();
        fragFile.close();
        vertexShaderSource = vertexStream.str();
        fragShaderSource = fragStream.str();
    }
    catch(const std::ifstream::failure& e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << e.what() << std::endl;
    }
    const char *vertexSource = vertexShaderSource.c_str();
    const char *fragSource = fragShaderSource.c_str();
    _vertexShader = glCreateShader(GL_VERTEX_SHADER);
    _fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(_vertexShader, 1, &vertexSource, NULL);
    glShaderSource(_fragShader, 1, &fragSource, NULL);
    glCompileShader(_vertexShader);
    glCompileShader(_fragShader);
    int  success;
    char infoLog[100000];
    glGetShaderiv(_vertexShader, GL_COMPILE_STATUS, &success);
    if(!success) // check if vertex shader comp is successful
    {
        glGetShaderInfoLog(_vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    glGetShaderiv(_fragShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(_fragShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    _ID = glCreateProgram();
    glAttachShader(_ID, _vertexShader);
    glAttachShader(_ID, _fragShader);
    glLinkProgram(_ID);
    glGetProgramiv(_ID, GL_LINK_STATUS, &success);
    if(!success) 
    {
        glGetProgramInfoLog(_ID, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
}

void Shader::use()
{
    glUseProgram(_ID);
}

void Shader::setBool(const std::string &name, bool value) const
{         
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), (int)value); 
}
void Shader::setInt(const std::string &name, int value) const
{ 
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), value); 
}
void Shader::setFloat(const std::string &name, float value) const
{ 
    glUniform1f(glGetUniformLocation(_ID, name.c_str()), value); 
}