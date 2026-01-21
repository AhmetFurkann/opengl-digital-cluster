#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include <fstream>
#include <string>
#include "utils.h"
// <iostream>, <algorithm> and <glm.hpp> imported from "utils.h"
#include "gl_header_wrapper.h"

namespace fs = std::filesystem;

struct ShaderStages
{
	std::string VertexSource;
	std::string FragmentSource;
};

class ShaderProgram {
    const std::string configFileName = "config.json";
    const std::string shaderDirKey   = "shaders_dir";
private:
    std::string shaderFileName;

    std::string configFilePath;
    std::ifstream configFileStream;

    fs::path shadersPath;
    fs::path shaderFullPath;
    std::string shaderName;
    std::string shadersDir;

    unsigned int shaderProgramID;
    std::unordered_map<std::string, GLint> uniformCache;
public:
    ShaderProgram(std::string &shaderFileName);
    ~ShaderProgram();

    int readConfigFile();
    void parseJSONconfigFile();
    unsigned int CompileShader(unsigned int type, const std::string& source);
    unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader);
    ShaderStages ParseShader(const std::string &filepath);
    //void setShader(const std::string &shaderName);
    void setPaths();

    unsigned int getShaderProgram();
    unsigned int getUniformLocation(char* uniformName);
    void useShader();

    void setUniform1f(unsigned int location, bool value);
    void setUniform1f(unsigned int location, float value);
    void setUniform3f(unsigned int location, glm::vec3 value);
    void setUniform4f(unsigned int location, glm::vec4 value);
    void setUniformMatrix4fv(unsigned int location, glm::mat4 value);
};
#endif