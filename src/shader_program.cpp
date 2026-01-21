
#include "shader_program.h"
#include "./boost/json/src.hpp"
#define BOOST_ALL_NO_LIB

// Once declared inside of the header file it gives multiple definition.
boost::json::value boostJSONvalue;
boost::json::object boostJSONobject;

ShaderProgram::ShaderProgram(std::string &shaderFileName)
{   this->shaderFileName = shaderFileName;
    configFilePath = getProjectRoot() / configFileName;
	//std::cout << "DEBUG: configFilePath" << configFilePath << std::endl;
    readConfigFile();
	parseJSONconfigFile();
	setPaths();
	ShaderStages source = ParseShader(shaderFullPath);
	this->shaderProgramID = CreateShader(source.VertexSource, source.FragmentSource);
}

ShaderProgram::~ShaderProgram()
{
	//Handle destructor!
}

int ShaderProgram::readConfigFile()
{   
    configFileStream.open(configFilePath);
    if (!configFileStream.is_open()) {
        std::cerr << "Failed to open file!" << std::endl;
        return 1;
    }
}

void ShaderProgram::parseJSONconfigFile(){
    std::stringstream buffer;
    buffer << configFileStream.rdbuf();
    std::string jsonString = buffer.str();
    //std::cout << "DEBUG Json String: " << jsonString << std::endl;
    boostJSONvalue = boost::json::parse(jsonString);
    //std::cout << "DEBUG boostJSONvalue: " << boostJSONvalue << std::endl;
    if (boostJSONvalue.is_object()){
        boostJSONobject = boostJSONvalue.as_object();
    }
}

void ShaderProgram::setPaths(){
    shaderName = boostJSONobject[this->shaderFileName].as_string();
    shadersDir = boostJSONobject[shaderDirKey].as_string();
	shaderFullPath = getProjectRoot() / shadersDir / shaderName;
    //std::cout << "DEBUG: shaderFullPath " << shaderFullPath << std::endl;
}

unsigned int ShaderProgram::getUniformLocation(char* uniformName){
	if (uniformCache.count(uniformName))
		return uniformCache[uniformName];

	GLint location = glGetUniformLocation(this->shaderProgramID, uniformName);
	uniformCache[uniformName] = location;
	return location;
};

unsigned int ShaderProgram::getShaderProgram(){
	return shaderProgramID;
}

void ShaderProgram::useShader(){
    glUseProgram(shaderProgramID);
};

void ShaderProgram::setUniform1f(unsigned int location, bool value){
    glUniform1f(location, value);
};

void ShaderProgram::setUniform1f(unsigned int location, float value){
    glUniform1f(location, value);
};

void ShaderProgram::setUniform3f(unsigned int location, glm::vec3 value){
    glUniform3fv(location, 1, glm::value_ptr(value));
};

void ShaderProgram::setUniform4f(unsigned int location, glm::vec4 value){
    glUniform4fv(location, 1, glm::value_ptr(value));
};

void ShaderProgram::setUniformMatrix4fv(unsigned int location, glm::mat4 value){
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
};

ShaderStages ShaderProgram::ParseShader(const std::string &filepath){

	std::ifstream stream(filepath);

	enum class ShaderType
	{
		NONE = -1, VERTEX= 0, FRAGMENT = 1
	};

	std::string line;
	std::stringstream ss[2];
	ShaderType type = ShaderType::NONE;

	while(getline(stream, line))
	{
		if (line.find("#shader") != std::string::npos)
		{
			if(line.find("vertex") != std::string::npos)
				type = ShaderType::VERTEX;
			else if (line.find("fragment") != std::string::npos)
				type = ShaderType::FRAGMENT;
		}
		else
		{
			ss[(int)type] << line << "\n";
		}
	}
	return { ss[0].str(), ss[1].str() };
}

unsigned int ShaderProgram::CompileShader(unsigned int type, const std::string& source){
	unsigned int id = glCreateShader(type);
	const char* src = source.c_str();
	glShaderSource(id, 1, &src, nullptr);
	glCompileShader(id);

	int result;
	glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if (result == GL_FALSE){
		int length;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
		char* message = (char*)alloca(length * sizeof(char));
		glGetShaderInfoLog(id, length, &length, message);
		std::cout << "Failed to compile shader!" << (type==GL_VERTEX_SHADER ? "vertex" : "fragment")<< std::endl;
		std::cout << message << std::endl;
		glDeleteShader(id);
		return 0;
	}
	// TODO: Error Handling
	return id;
}

unsigned int ShaderProgram::CreateShader(const std::string& vertexShader, const std::string& fragmentShader){
	unsigned int program = glCreateProgram();
	unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
	unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glLinkProgram(program);
	glValidateProgram(program);

	glDeleteShader(vs);
	glDeleteShader(fs);

	return program;
}