#pragma once

#include "Mesh.hpp"
#include "ShaderFile.hpp"
#include "ShaderProgram.hpp"
#include "Texture.hpp"

#include <filesystem>
#include <main.h>
#include <string>
#include <ufbx.h>
#include <unordered_map>
#include <unordered_set>

#ifdef ASSET_DIR
const auto assetFolder = std::filesystem::path{ASSET_DIR};
const auto textureFolder = std::filesystem::path{ASSET_DIR} / "textures";
const auto meshFolder = std::filesystem::path{ASSET_DIR} / "mesh";
const auto shaderFolder = std::filesystem::path{ASSET_DIR} / "shaders";
const auto skyboxFolder = std::filesystem::path{ASSET_DIR} / "textures" / "skybox";
#else
const auto assetFolder = std::filesystem::path{"assets"};
const auto textureFolder = std::filesystem::path{"assets/textures"};
const auto meshFolder = std::filesystem::path{"assets/mesh"};
const auto shaderFolder = std::filesystem::path{"assets/shaders"};
const auto skyboxFolder = std::filesystem::path{"assets/textures/skybox/"};
#endif

class AssetManager
{
  public:
    void     init();
    void     loadTextures();
    Texture &getTexture(std::string texName);

    void  loadMeshes();
    Mesh &getMesh(std::string meshName);

    inline static ShaderType getShaderType(std::filesystem::path shaderPath);
    void                     loadShaderFiles();
    GLuint                   getShaderHandle(std::string shaderName, GLuint program);
    void                     updateShaders();

    ShaderProgram *createShaderProgram(std::string name, std::string vertexShaderName, std::string fragShaderName);
    ShaderProgram *createShaderProgram(std::string name, std::string vertexShaderName, std::string geometryShaderName,
                                       std::string fragShaderName);

  private:
    GLuint                                                 m_missingTexHandle;
    std::unordered_map<std::string, Texture>               m_textures;
    std::unordered_map<std::string, Mesh>                  m_meshes;
    std::unordered_map<std::string, ShaderFile>            m_shaderFiles;
    std::unordered_map<std::string, ShaderProgram>         m_shaderPrograms;
    std::unordered_map<GLuint, std::unordered_set<GLuint>> m_shaderRefs;
};

inline ShaderType AssetManager::getShaderType(std::filesystem::path shaderPath)
{
    const auto ext = shaderPath.extension().string();
    if (ext == ".vert")
    {
        return ShaderType::vertex;
    }
    else if (ext == ".frag")
    {
        return ShaderType::fragment;
    }
    else if (ext == ".geom")
    {
        return ShaderType::geometry;
    }
    else
        return ShaderType::none;
}
