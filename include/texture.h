/*
This file has a class for textures.
How to use:
   . These are the the variables in object creation:
        . string aPath: The file path to the image file
        . GLenum colour_mode: The colour mode of the image, can be GL_RGB or GL_RGBA, default GL_RGB
        . bool flip: Whether to flip the image's y axis, default true
        . bool mipmap: Whether to create a mipmap, default true
        . GLenum wrap_s: How to handle vertical texture wrapping, can be GL_REPEAT, GL_MIRRORED_REPEAT, GL_CLAMP_TO_EDGE, or GL_CLAMP_TO_BORDER, default GL_REPEAT
        . GLenum wrap_t: How to handle horizontal texture wrapping, can be GL_REPEAT, GL_MIRRORED_REPEAT, GL_CLAMP_TO_EDGE, or GL_CLAMP_TO_BORDER, default GL_REPEAT
        . GLenum min_filter: How to interpolate when texture minimised, can be GL_LINEAR or GL_NEAREST, default GL_NEAREST
        . GLenum mag_filter: How to interpolate when texture magnified, can be GL_LINEAR or GL_NEAREST, default GL_NEAREST

    . A Texture object has an ID attribute to access the texture ID, eg glActiveTexture(test_texture.ID)
*/

#ifndef TEXTURE_H
#define TEXTURE_H

#include "glad/glad.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "stb_image.h"

class Texture {
    public:
        std::string path;
        unsigned int ID;

        Texture(std::string aPath, GLenum colour_mode=GL_RGB, bool flip_y=true, bool mipmap=true) {
            path = aPath;
            stbi_set_flip_vertically_on_load(flip_y);
            int width, height, nrChannels;
            unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
            if (!data) std::cout << "Texture did not load.\n";
            glGenTextures(1, &ID);
            glBindTexture(GL_TEXTURE_2D, ID);
            glTexImage2D(GL_TEXTURE_2D, 0, colour_mode, width, height, 0, colour_mode, GL_UNSIGNED_BYTE, data);
            if (mipmap) glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        }
};
#endif
