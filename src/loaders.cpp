#include <cstdint>
#include <epoxy/gl.h>
#include <GLFW/glfw3.h>

#include <epoxy/gl_generated.h>
#include <fstream>
#include <iostream>
#include <cstdio>
#include <optional>
#include <cstring>
#include <epoxy/gl.h>
#include <sstream>

struct mcol {
    uint16_t width;
    uint16_t height;
    char *data;
};

std::optional<unsigned int> load_shader(const char* path, GLenum shaderType, bool appendBaseTextureFunction = false) {
    int  success;
    char infoLog[512];

    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Failed to open shader: " << path << '\n';
        return {};
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string as_str;

    if (appendBaseTextureFunction) {
        std::ifstream functionfile("/home/mirko/Documents/Projects/Tuxtris/block.glsl");
        if (!functionfile.is_open())
        {
            std::cerr << "Failed to open shader: block.glsl" << '\n';
            return {};
        }

        std::stringstream functionbuffer;
        functionbuffer << functionfile.rdbuf();
        std::string fas_str = functionbuffer.str();
        as_str = fas_str.append(buffer.str());
    } else {
        as_str = buffer.str();
    }

    const char *as_cstr = as_str.c_str();


    unsigned int shader = glCreateShader(shaderType);


    glShaderSource(shader, 1, &as_cstr, NULL);
    glCompileShader(shader);

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::LOADER::COMPILATION_FAILED (" << path << ")" << infoLog << "\n" << std::endl;
        std::abort();
        return {};
    }



    return shader;
}

std::optional<unsigned int> compose_program(const char* vertex, const char* fragment, bool appendBaseTextureFunction = false) {

    int  success;
    char infoLog[512];

    unsigned int vertexShader = load_shader(vertex, GL_VERTEX_SHADER).value();
    unsigned int fragmentShader = load_shader(fragment, GL_FRAGMENT_SHADER, appendBaseTextureFunction).value();
    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        return {};
    }
    return program;
}


std::optional<unsigned int> compose_program(const char* vertex, const char* geometry, const char* fragment, bool appendBaseTextureFunction = false) {
    int  success;
    char infoLog[512];

    unsigned int vertexShader = load_shader(vertex, GL_VERTEX_SHADER).value();
    unsigned int fragmentShader = load_shader(fragment, GL_FRAGMENT_SHADER, appendBaseTextureFunction).value();
    unsigned int geometryShader = load_shader(geometry, GL_GEOMETRY_SHADER).value();
    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, geometryShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(geometryShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(program, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        return {};
    }
    return program;
    }




std::optional<struct mcol> load_image(const char *filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        printf("Couldnt open file %s\n", filename);
        return {};
    }

    uint32_t magic_number;
    file.read((char*)&magic_number, sizeof (uint32_t));
    if (magic_number != 1819239277) {
        printf("Couldnt read file (Magic number mismatch) %s\n", filename);
        return {};
    }

    uint16_t width,height;
    file.read((char*)&width, sizeof(uint16_t));
    file.read((char*)&height, sizeof(uint16_t));

    char *data = new char[width *height * 4];

    file.read(data, width *height * 4);

    return mcol{
        .width = width,
        .height = height,
        .data = data
    };



};

