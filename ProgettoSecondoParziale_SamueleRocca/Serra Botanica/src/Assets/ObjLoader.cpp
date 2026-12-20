#include "ObjLoader.h"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <assimp/material.h>
#include <glm/glm.hpp>

#include <algorithm>
#include <filesystem>
#include <optional>

#include <stdexcept>
#include <string>
#include <vector>

namespace {
/**
 * @param a Matrice del nodo Assimp.
 * @return Matrice GLM costruita per colonne a partire dalla trasformazione Assimp.
 */
glm::mat4 toGlm(const aiMatrix4x4& a) {
    return glm::mat4(glm::vec4(a.a1,a.b1,a.c1,a.d1),
                     glm::vec4(a.a2,a.b2,a.c2,a.d2),
                     glm::vec4(a.a3,a.b3,a.c3,a.d3),
                     glm::vec4(a.a4,a.b4,a.c4,a.d4));
}
struct NodePart {
    unsigned int meshIndex;
    glm::mat4 transform;
    std::string name;
};
/**
 * @param node Nodo Assimp da visitare.
 * @param parent Trasformazione cumulativa del genitore.
 * @param imported Scena importata da Assimp.
 * @param out Elenco in cui accumulare le parti triangolari.
 *
 * Visita ricorsivamente la gerarchia e conserva la trasformazione di ogni parte.
 */
void visit(const aiNode* node, const glm::mat4& parent,
           const aiScene* imported, std::vector<NodePart>& out) {
    const glm::mat4 world = parent * toGlm(node->mTransformation);
    for (unsigned int i=0; i<node->mNumMeshes; ++i) {
        const unsigned int meshId=node->mMeshes[i];
        if (meshId >= imported->mNumMeshes) continue;
        const aiMesh* mesh=imported->mMeshes[meshId];
        if (!mesh->HasPositions() || !(mesh->mPrimitiveTypes & aiPrimitiveType_TRIANGLE)) continue;
        out.push_back({meshId, world,
            mesh->mName.length ? mesh->mName.C_Str() : node->mName.C_Str()});
    }
    for (unsigned int k=0; k<node->mNumChildren; ++k)
        visit(node->mChildren[k],world,imported,out);
}
/**
 * @param mesh Mesh di origine di Assimp.
 * @return Dati della mesh pronti per il caricamento.
 *
 * Copia posizioni, normali e primo canale UV e seleziona le facce triangolari.
 */
MeshData convertMesh(const aiMesh* mesh) {
    MeshData out;
    out.vertices.reserve(mesh->mNumVertices);
    for (unsigned int i=0; i<mesh->mNumVertices; ++i) {
        Vertex v;
        const aiVector3D p=mesh->mVertices[i];
        v.position=glm::vec3(p.x,p.y,p.z);
        if (mesh->HasNormals()) {
            const aiVector3D n=mesh->mNormals[i];
            v.normal=glm::vec3(n.x,n.y,n.z);
        }
        if (mesh->HasTextureCoords(0)) {
            const aiVector3D t=mesh->mTextureCoords[0][i];
            v.texCoord=glm::vec2(t.x,t.y);
        }
        out.vertices.push_back(v);
    }
    for (unsigned int f=0; f<mesh->mNumFaces; ++f) {
        const aiFace& face=mesh->mFaces[f];
        if (face.mNumIndices != 3) continue;
        for (unsigned int k=0;k<3;++k) out.indices.push_back(face.mIndices[k]);
    }
    return out;
}
/**
 * @param source Materiale di origine, se presente.
 * @param textures Archivio condiviso delle texture.
 * @param directory Cartella di base per le texture del modello.
 * @param materialName Nome del materiale letto dal modello.
 * @return Materiale della parte con valori predefiniti per i dati mancanti.
 *
 * Legge colori, esponente speculare e texture diffusa esterna quando disponibili.
 */
Material convertMaterial(const aiMaterial* source, TextureLibrary& textures,
                         const std::filesystem::path& directory,
                         std::string& materialName) {
    Material result;
    if (!source) return result;
    aiString name;
    if (source->Get(AI_MATKEY_NAME,name)==AI_SUCCESS)
        materialName=name.C_Str();
    aiColor3D diffuse(1.0f,1.0f,1.0f);
    if (source->Get(AI_MATKEY_COLOR_DIFFUSE,diffuse)==AI_SUCCESS)
        result.diffuseColor=glm::vec3(diffuse.r,diffuse.g,diffuse.b);
    aiColor3D specular(0.5f,0.5f,0.5f);
    if (source->Get(AI_MATKEY_COLOR_SPECULAR,specular)==AI_SUCCESS)
        result.specularColor=glm::vec3(specular.r,specular.g,specular.b);
    float shine=32.0f;
    if (source->Get(AI_MATKEY_SHININESS,shine)==AI_SUCCESS)
        result.shininess=std::max(1.0f,shine);
    if (source->GetTextureCount(aiTextureType_DIFFUSE)>0) {
        aiString path;
        if (source->GetTexture(aiTextureType_DIFFUSE,0,&path)==AI_SUCCESS) {
            const std::string uri=path.C_Str();
            if (!uri.empty() && uri.front()!='*') {
                const std::filesystem::path tex=directory / std::filesystem::path(uri);
                result.diffuseTexture = textures.loadOrWarn(tex.lexically_normal().string());
            }
        }
    }
    return result;
}
}

std::size_t ObjLoader::loadInto(Scene& scene, TextureLibrary& textures,
                                const std::string& filename) {
    Assimp::Importer importer;
    const aiScene* imported=importer.ReadFile(filename,
        aiProcess_Triangulate | aiProcess_GenSmoothNormals |
        aiProcess_JoinIdenticalVertices | aiProcess_SortByPType |
        aiProcess_ImproveCacheLocality);
    if (!imported || !imported->mRootNode || !imported->HasMeshes())
        throw std::runtime_error(std::string("Impossibile leggere OBJ: ")+importer.GetErrorString());

    std::vector<NodePart> nodes;
    visit(imported->mRootNode,glm::mat4(1.0f),imported,nodes);
    if (nodes.empty()) throw std::runtime_error("OBJ privo di triangoli");

    std::vector<std::optional<std::size_t>> geometryIds(imported->mNumMeshes);
    const std::size_t objectId = scene.addObject(std::filesystem::path(filename).filename().string());
    const std::filesystem::path directory=std::filesystem::path(filename).parent_path();
    for (const NodePart& node : nodes) {
        const aiMesh* mesh=imported->mMeshes[node.meshIndex];
        auto& geometry = geometryIds[node.meshIndex];
        if (!geometry) geometry = scene.addGeometry(convertMesh(mesh));
        const std::size_t index=scene.addPart(objectId,*geometry,
                                               node.name,node.transform);
        Instance& part=scene.object(objectId).instances[index];
        if (mesh->mMaterialIndex < imported->mNumMaterials)
            part.material=convertMaterial(imported->mMaterials[mesh->mMaterialIndex],
                                          textures,directory,part.materialName);
    }
    scene.centerObjectPivot(objectId);
    return objectId;
}
