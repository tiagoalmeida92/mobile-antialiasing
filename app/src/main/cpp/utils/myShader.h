/*
 *    Copyright 2016 Anand Muralidhar
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

#ifndef MY_SHADER_H
#define MY_SHADER_H

#include <string>

#include <GLES3/gl3.h>
#include "myJNIHelper.h"
#include "../glm/gtc/type_ptr.hpp"
#include "../glm/vec3.hpp"
#include "../glm/detail/type_mat.hpp"
#include "../glm/detail/type_mat4x4.hpp"


class Shader {
public:
    unsigned int ID;

    Shader(std::string vertexShaderFilename,
           std::string fragmentShaderFilename);


    void use();

    void setFloat(const std::string &name, float value);

    void setMat4(const std::string &name, glm::mat4 mat);

    void setVec2(const std::string &name, glm::vec2);

    void setVec3(const std::string &name, glm::vec3);

    void setVec4(const std::string &name, glm::vec4 vec);

    void setMat3(const std::string &name, glm::mat3 mat);

    void setInt(const std::string &name, int value);

    void setBool(std::string name, bool value);
};


GLuint LoadShaders(std::string vertexShaderCode, std::string fragmentShaderCode);

GLuint GetAttributeLocation(GLuint programID, std::string variableName);

GLint GetUniformLocation(GLuint programID, std::string uniformName);

#endif //MY_SHADER_H