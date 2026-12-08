#pragma once

#include <cstdint>
#include <optional>
#include <epoxy/gl.h>
struct mcol {
    uint16_t width;
    uint16_t height;
    char *data;
};



std::optional<struct mcol> load_image(const char *filename);

std::optional<unsigned int> load_shader(const char* path, GLenum shaderType, bool appendBaseTextureFunction = false);

std::optional<unsigned int> compose_program(const char* vertex, const char* geometry, const char* fragment,  bool appendBaseTextureFunction = false);

std::optional<unsigned int> compose_program(const char* vertex, const char* fragment,  bool appendBaseTextureFunction = false);
