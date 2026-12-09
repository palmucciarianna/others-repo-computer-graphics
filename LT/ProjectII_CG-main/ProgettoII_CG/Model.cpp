#include "Model.h"
#include <iostream>

// --- 1. Implementazione del Costruttore ---
Model::Model(const std::string& path) {
    loadModel(path);
}

// --- 2. Implementazione di Draw ---
void Model::draw(const Renderer& renderer, Shader& shader, const glm::mat4& modelMatrix, std::shared_ptr<Texture> overrideTexture, ObjectMaterial* overrideMaterial) {
    for (auto& mm : meshes) {
        if (mm.visible) {
            // Seleziona il materiale: Override o quello della mesh?
            ObjectMaterial& matToUse = (overrideMaterial) ? *overrideMaterial : mm.material;

            // Passa i dati del materiale allo shader
            shader.setUniform3f("material.ambient", matToUse.ambient);
            shader.setUniform3f("material.diffuse", matToUse.diffuse);
            shader.setUniform3f("material.specular", matToUse.specular);
            shader.setUniform1f("material.shininess", matToUse.shininess);

            // Gestione Texture
            std::shared_ptr<Texture> textureToUse = mm.texture; // Default
            if (overrideTexture) {
                textureToUse = overrideTexture; // Override
            }

            // Bind Texture
            if (textureToUse) {
                textureToUse->bind(0);
                shader.setUniform1i("u_Texture", 0);
            }

            // Passa la matrice Model
            shader.setUniformMat4f("model", modelMatrix);

            // Disegna la mesh effettiva
            mm.mesh->draw(renderer, shader);
        }
    }
}

// --- 3. Caricamento Modello (Assimp) ---
void Model::loadModel(const std::string& path) {
    Assimp::Importer importer;
    // Flag importanti: Triangola le facce e calcola le normali se mancano
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate |
        aiProcess_JoinIdenticalVertices |
        aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace | aiProcess_FlipUVs);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return;
    }

    // Salva la directory per caricare le texture relative
    directory = path.substr(0, path.find_last_of('/'));
    if (directory == path) directory = path.substr(0, path.find_last_of('\\'));

    processNode(scene->mRootNode, scene);
}

// --- 4. Processamento Nodi Ricorsivo ---
void Model::processNode(aiNode* node, const aiScene* scene) {
    // Processa tutte le mesh del nodo corrente
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh, scene));
    }
    // Processa i figli
    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
    }
}

// --- 5. Conversione aiMesh -> ModelMesh ---
ModelMesh Model::processMesh(aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    // A. Vertici
    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;

        // Posizione
        vertex.position.x = mesh->mVertices[i].x;
        vertex.position.y = mesh->mVertices[i].y;
        vertex.position.z = mesh->mVertices[i].z;

        // Normali
        if (mesh->HasNormals()) {
            vertex.normal.x = mesh->mNormals[i].x;
            vertex.normal.y = mesh->mNormals[i].y;
            vertex.normal.z = mesh->mNormals[i].z;
        }

        // Texture Coordinates
        if (mesh->mTextureCoords[0]) {
            vertex.texCoords.x = mesh->mTextureCoords[0][i].x;
            vertex.texCoords.y = mesh->mTextureCoords[0][i].y;
        }
        else {
            vertex.texCoords = glm::vec2(0.0f, 0.0f);
        }

        vertices.push_back(vertex);
    }

    // B. Indici
    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    // C. Crea la Mesh OpenGL
    std::shared_ptr<Mesh> myMesh = std::make_shared<Mesh>(vertices, indices);

    // D. Materiali
    ObjectMaterial myMaterial;
    // Inizializza default
    myMaterial.ambient = glm::vec3(0.1f);
    myMaterial.diffuse = glm::vec3(0.8f);
    myMaterial.specular = glm::vec3(0.5f);
    myMaterial.shininess = 32.0f;

    std::shared_ptr<Texture> myTexture = nullptr;

    if (mesh->mMaterialIndex >= 0) {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        // Carica le proprietà (Ambient, Diffuse, Specular)
        myMaterial = loadMaterial(material);

        // Carica la Texture Diffuse (se esiste)
        if (material->GetTextureCount(aiTextureType_DIFFUSE) > 0) {
            myTexture = loadTexture(material, aiTextureType_DIFFUSE);
        }
    }

    ModelMesh modelMesh;
    modelMesh.mesh = myMesh;
    modelMesh.material = myMaterial;
    modelMesh.texture = myTexture;
    modelMesh.name = mesh->mName.C_Str();

    return modelMesh;
}

// --- 6. Helper Caricamento Materiale ---
ObjectMaterial Model::loadMaterial(aiMaterial* mat) {
    ObjectMaterial m;
    aiColor3D color(0.f, 0.f, 0.f);
    float shininess;

    if (mat->Get(AI_MATKEY_COLOR_AMBIENT, color) == AI_SUCCESS)
        m.ambient = glm::vec3(color.r, color.g, color.b);
    else m.ambient = glm::vec3(0.1f);

    if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS)
        m.diffuse = glm::vec3(color.r, color.g, color.b);
    else m.diffuse = glm::vec3(0.8f);

    if (mat->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS)
        m.specular = glm::vec3(color.r, color.g, color.b);
    else m.specular = glm::vec3(0.5f);

    if (mat->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS)
        m.shininess = shininess;
    else m.shininess = 32.0f;

    return m;
}

// --- 7. Helper Caricamento Texture (con Cache) ---
std::shared_ptr<Texture> Model::loadTexture(aiMaterial* mat, aiTextureType type) {
    aiString str;
    mat->GetTexture(type, 0, &str);

    std::string filename = std::string(str.C_Str());
    std::string fullPath = directory + "/" + filename;

    // Check Cache
    if (loadedTextures.find(fullPath) != loadedTextures.end()) {
        return loadedTextures[fullPath];
    }

    // Load New
    try {
        auto tex = std::make_shared<Texture>(fullPath);
        loadedTextures[fullPath] = tex;
        return tex;
    }
    catch (...) {
        std::cout << "Texture failed to load at path: " << fullPath << std::endl;
        return nullptr;
    }
}