#include "ImGuiManager.h"
#include "SceneObject.h"
#include "Window.h"
#include "Engine.h"
#include "ShapeGenerator.h"
#include "TextureManager.h"

void ImGuiManager::init(Window& window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window.getGLFWWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void ImGuiManager::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void ImGuiManager::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGuiManager::endFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool ImGuiManager::wantCaptureMouse() {
    return ImGui::GetIO().WantCaptureMouse;
}

// PANNELLO ILLUMINAZIONE
void ImGuiManager::drawIlluminationPanel(bool& useBlinnPhong) {
    ImGui::Begin("Impostazioni Globali");

    ImGui::Text("Formula Illuminazione (Speculare)");
    // Checkbox che controlla la variabile booleana dell'Engine
    ImGui::Checkbox("Usa Blinn-Phong", &useBlinnPhong);

    if (useBlinnPhong)
        ImGui::TextDisabled("Formula: Halfway Vector (H)");
    else
        ImGui::TextDisabled("Formula: Reflect Vector (R)");

    ImGui::End();
}

// MENU CAMERA (popup con tasto destro)
void ImGuiManager::drawCameraMenu(Engine* engine, bool& isOrbitMode)
{
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) &&
        !ImGui::IsAnyItemHovered())
    {
        ImGui::OpenPopup("Camera_Context_Menu");
    }

    if (ImGui::BeginPopup("Camera_Context_Menu")) {

        ImGui::Text("Modalità Navigazione");
        ImGui::Separator();

        if (ImGui::Selectable("Free Look (WASD)", !isOrbitMode)) {
            engine->setCameraMode(MODE_FREELOOK);
            isOrbitMode = false;
        }

        if (ImGui::Selectable("Orbit / Trackball", isOrbitMode)) {
            engine->setCameraMode(MODE_ORBIT);
            isOrbitMode = true;
        }

        if (ImGui::Selectable("Navigation", isOrbitMode)) {
            engine->setCameraMode(MODE_NAVIGATION);
            isOrbitMode = true;
        }

        ImGui::EndPopup();
    }
}

void ImGuiManager::drawStats(float deltaTime)
{
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_Once);

    ImGui::Begin(
        "Debug Info",
        nullptr,
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoBackground |
        ImGuiWindowFlags_AlwaysAutoResize
    );

    ImGuiIO& io = ImGui::GetIO();

    ImGui::TextColored(ImVec4(1, 1, 0, 1), "FPS: %.1f", io.Framerate);
    ImGui::Text("Ms/Frame: %.3f ms", 1000.0f / io.Framerate);

    ImGui::End();
}

void ImGuiManager::renderLightControls(LightManager& lightManager) {
    ImGui::Begin("Gestione Luci Avanzata");

    // Pulsante per aggiungere nuove luci (limite shader MAX_LIGHTS = 16)
    if (lightManager.lights.size() < 16) {
        if (ImGui::Button("+ Aggiungi Luce")) {
            Light newLight;
            newLight.type = POINT; // Default Point
            newLight.position = glm::vec3(0, 5, 0);
            newLight.diffuse = glm::vec3(0.8f);
            newLight.ambient = glm::vec3(0.1f);
            newLight.specular = glm::vec3(1.0f);
            newLight.active = true;
            lightManager.addLight(newLight);
        }
    }
    else {
        ImGui::TextColored(ImVec4(1, 0, 0, 1), "Max luci raggiunto (16)");
    }

    ImGui::Separator();

    // Cicliamo su tutte le luci
    for (int i = 0; i < lightManager.lights.size(); i++) {
        Light& light = lightManager.lights[i];

        // PushID è fondamentale quando si hanno elementi ripetuti in un loop
        ImGui::PushID(i);

        std::string headerName = "Luce " + std::to_string(i);
        if (!light.active) headerName += " (OFF)";

        if (ImGui::CollapsingHeader(headerName.c_str(), ImGuiTreeNodeFlags_DefaultOpen)) {

            // 1. ON/OFF e RIMOZIONE
            ImGui::Checkbox("Attiva", &light.active);
            ImGui::SameLine();
            if (ImGui::Button("Rimuovi")) {
                lightManager.lights.erase(lightManager.lights.begin() + i);
                ImGui::PopID();
                continue; // Usciamo dal ciclo corrente perché l'indice è cambiato
            }

            // 2. TIPO DI LUCE
            const char* lightTypes[] = { "Directional (Sole)", "Point (Lampadina)", "Spot (Torcia)" };
            int currentType = (int)light.type;
            if (ImGui::Combo("Tipo", &currentType, lightTypes, IM_ARRAYSIZE(lightTypes))) {
                light.type = (LightType)currentType;
            }

            ImGui::Separator();

            // 3. PROPRIETÀ COMUNI (Colori)
            ImGui::ColorEdit3("Diffuse", &light.diffuse.x);
            ImGui::ColorEdit3("Ambient", &light.ambient.x);
            ImGui::ColorEdit3("Specular", &light.specular.x);

            ImGui::Separator();

            // 4. PROPRIETÀ SPECIFICHE
            // Posizione: Solo per Point e Spot
            if (light.type == POINT || light.type == SPOT) {
                ImGui::SliderFloat3("Posizione", &light.position.x, -5, 5);
            }

            // Direzione: Solo per Directional e Spot
            if (light.type == DIRECTIONAL || light.type == SPOT) {
                ImGui::DragFloat3("Direzione", &light.direction.x, 0.05f, -1.0f, 1.0f);
                // Normalizziamo la direzione per evitare bug grafici se l'utente mette 0,0,0
                if (glm::length(light.direction) > 0.001f) {
                    // light.direction = glm::normalize(light.direction); 
                }
            }

            // Attenuazione: Solo per Point e Spot
            if (light.type == POINT || light.type == SPOT) {
                ImGui::Text("Attenuazione");
                ImGui::DragFloat("Constant", &light.constant, 0.01f, 0.0f, 1.0f);
                ImGui::DragFloat("Linear", &light.linear, 0.001f, 0.0f, 1.0f);
                ImGui::DragFloat("Quadratic", &light.quadratic, 0.001f, 0.0f, 1.0f);
            }

            // Cutoff: Solo per Spot
            if (light.type == SPOT) {
                ImGui::Separator();
                ImGui::Text("Cono Spot (Gradi)");

                float innerDeg = glm::degrees(glm::acos(light.cutOff));
                float outerDeg = glm::degrees(glm::acos(light.outerCutOff));

                if (ImGui::DragFloat("CutOff Interno", &innerDeg, 0.5f, 0.0f, 90.0f)) {
                    light.cutOff = glm::cos(glm::radians(innerDeg));
                }
                if (ImGui::DragFloat("CutOff Esterno", &outerDeg, 0.5f, 0.0f, 90.0f)) {
                    light.outerCutOff = glm::cos(glm::radians(outerDeg));
                }

                // Assicuriamoci che outer sia sempre >= inner
                if (outerDeg < innerDeg) light.outerCutOff = light.cutOff;
            }
        }
        ImGui::PopID();
    }

    ImGui::End();
}

void ImGuiManager::renderObjectProperties(SceneObject* obj) {
    ImGui::Begin("Proprieta' Oggetto");

    if (obj == nullptr) {
        ImGui::Text("Nessun oggetto selezionato.");
    }
    else {
        ImGui::TextColored(ImVec4(0, 1, 0, 1), "Oggetto: %s", obj->name.c_str());
        ImGui::Separator();

        if (ImGui::CollapsingHeader("Rendering & Shading")) {
            // Aggiorna la lista
            const char* shadingItems[] = { "Phong (Per-Pixel)", "Gouraud (Per-Vertex)", "Reflection (Specchio)" };

            int currentItem = (int)obj->shadingType;

            if (ImGui::Combo("Tecnica Shading", &currentItem, shadingItems, IM_ARRAYSIZE(shadingItems))) {
                obj->shadingType = (ShadingType)currentItem;
            }
        }

        // 1. Trasformazioni (esistente)
        if (ImGui::CollapsingHeader("Trasformazione", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::DragFloat3("Posizione", &obj->position.x, 0.1f);

            ImGui::DragFloat("Rotazione (Gradi)", &obj->rotationAngle, 1.0f);
            // Limitiamo l'asse tra -1 e 1 per evitare valori enormi
            ImGui::DragFloat3("Asse Rotazione", &obj->rotationAxis.x, 0.05f, -1.0f, 1.0f);
            // Normalizziamo l'asse se l'utente lo modifica (per evitare deformazioni)
            if (glm::length(obj->rotationAxis) > 0.001f) {
                obj->rotationAxis = glm::normalize(obj->rotationAxis);
            }

            ImGui::DragFloat3("Scala", &obj->scale.x, 0.05f, 0.1f, 10.0f);
        }

        // 2. Rendering (esistente)
        if (ImGui::CollapsingHeader("Rendering")) {
            ImGui::Checkbox("Wireframe", &obj->showWireframe);
            ImGui::Checkbox("Mostra Ancora", &obj->showAnchor);

            ImGui::Separator();

            ImGui::Separator();

            if (obj != nullptr) {
                // Recupera la lista dei nomi
                std::vector<std::string> texNames = TextureManager::getTextureNames();

                // Se textureName è vuoto, mettiamo qualcosa di default per l'UI
                if (obj->textureName.empty()) obj->textureName = "Seleziona...";

                if (ImGui::BeginCombo("Texture", obj->textureName.c_str())) {
                    for (const auto& name : texNames) {
                        bool isSelected = (obj->textureName == name);

                        if (ImGui::Selectable(name.c_str(), isSelected)) {
                            // Assegna la nuova texture
                            obj->texture = TextureManager::get(name);
                            obj->textureName = name; // Aggiorna il nome per la UI
                        }

                        if (isSelected) {
                            ImGui::SetItemDefaultFocus();
                        }
                    }
                    ImGui::EndCombo();
                }

                if (obj->texture) {
                    ImGui::SameLine();
                    ImGui::Image((ImTextureID)(intptr_t)obj->texture->getID(), ImVec2(64, 64));

                    // Tooltip on hover
                    if (ImGui::IsItemHovered()) {
                        ImGui::BeginTooltip();
                        ImGui::Image((ImTextureID)(intptr_t)obj->texture->getID(), ImVec2(256, 256));
                        ImGui::Text("Risoluzione: %dx%d", obj->texture->getWidth(), obj->texture->getHeight());
                        ImGui::EndTooltip();
                    }
                }
            }
        }

        if (ImGui::CollapsingHeader("Animazione")) {
            // Aggiorna la lista con i nuovi nomi
            const char* animNames[] = {
                "Nessuna",
                "Rotazione Y",
                "Rotazione X",
                "Rotazione Z",
                "PingPong X",
                "Salto (Bounce)",
                "Onda (Galleggiamento)",
                "Bandiera (Oscillazione)"
            };

            int current = (int)obj->animType;
            // Ricordati di aggiornare il numero di elementi (ora sono 8)
            if (ImGui::Combo("Tipo", &current, animNames, IM_ARRAYSIZE(animNames))) {
                obj->animType = (AnimationType)current;

                obj->startPosSet = false;
            }
            ImGui::DragFloat("Velocità", &obj->animSpeed, 0.1f);
        }

        // MATERIALE
        if (ImGui::CollapsingHeader("Materiale", ImGuiTreeNodeFlags_DefaultOpen)) {

            ImGui::Checkbox("Sovrascrivi materiale tramite override", &obj->useMaterialOverride);

            if (obj->useMaterialOverride) {
                // Preset Selector
                const char* items[] = { "Custom", "Gold", "Emerald", "Obsidian" };
                static int item_current = 0;
                if (ImGui::Combo("Preset", &item_current, items, IM_ARRAYSIZE(items))) {
                    if (item_current == 1) MaterialUtils::setMaterialGold(obj->material);
                    if (item_current == 2) MaterialUtils::setMaterialEmerald(obj->material);
                    if (item_current == 3) MaterialUtils::setMaterialObsidian(obj->material);
                }

                ImGui::Separator();
                ImGui::SliderFloat("Riflettivita'", &obj->reflectivity, 0.0f, 1.0f);
                ImGui::Separator();
                // Controlli manuali (sempre attivi per "Custom" o per modificare i preset)
                ImGui::ColorEdit3("Ambient", &obj->material.ambient.x);
                ImGui::ColorEdit3("Diffuse", &obj->material.diffuse.x);
                ImGui::ColorEdit3("Specular", &obj->material.specular.x);
                ImGui::SliderFloat("Shininess", &obj->material.shininess, 2.0f, 256.0f);
            }
        }
        ImGui::Separator();
        if(obj->isModel && obj->model) {
            if (ImGui::CollapsingHeader("Inspector Modello", ImGuiTreeNodeFlags_DefaultOpen)) {

                ImGui::TextDisabled("Modificando questi materiali cambi la risorsa condivisa!");

                auto& meshes = obj->model->meshes;
                for (int i = 0; i < meshes.size(); i++) {
                    auto& part = meshes[i];

                    // Usa l'indirizzo o l'indice per un ID univoco
                    ImGui::PushID(i);

                    // Nodo dell'albero per ogni mesh
                    // Mostra il nome (o "Mesh N" se vuoto)
                    std::string label = part.name.empty() ? ("Mesh " + std::to_string(i)) : part.name;

                    // Checkbox veloce per visibilità accanto al nome
                    bool treeOpen = ImGui::TreeNode(label.c_str());
                    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 30);
                    ImGui::Checkbox("##vis", &part.visible);

                    if (treeOpen) {
                        // A. Texture Preview
                        if (part.texture) {
                            ImGui::Text("Texture:");
                            // Mostra una piccola anteprima della texture (64x64 pixel)
                            ImGui::Image((ImTextureID)(intptr_t)part.texture->getID(), ImVec2(64, 64));
                            ImGui::SameLine();
                            ImGui::TextWrapped("%dx%d", part.texture->getWidth(), part.texture->getHeight());
                            ImGui::SameLine(ImGui::GetContentRegionAvail().x - 30);
                        }
                        else {
                            ImGui::TextColored(ImVec4(1, 0, 0, 1), "Nessuna Texture");
                        }

                        // B. Materiali della Mesh (Interni)
                        if (ImGui::TreeNode("Materiale Interno")) {
                            ImGui::ColorEdit3("Ambient", &part.material.ambient.x);
                            ImGui::ColorEdit3("Diffuse", &part.material.diffuse.x);
                            ImGui::ColorEdit3("Specular", &part.material.specular.x);
                            ImGui::SliderFloat("Shininess", &part.material.shininess, 1.0f, 128.0f);
                            ImGui::TreePop();
                        }

                        ImGui::TreePop(); // Chiude il nodo della mesh
                    }

                    ImGui::PopID();
                }
            }
        }
    }
    ImGui::End();
}

void ImGuiManager::addShapeFromSelection(std::vector<SceneObject>& objects, SceneObject*& selectedObject) {
    ImGui::Begin("Creazione Oggetti");

    // Aggiornata la lista
    const char* items[] = { "Sfera", "Cubo", "Cilindro", "Piramide", "Toro", "Piano" };
    static int current_item = 0;

    ImGui::Combo("Primitiva", &current_item, items, IM_ARRAYSIZE(items));
    ImGui::Separator();

    if (ImGui::Button("Aggiungi alla Scena", ImVec2(-1, 0))) {

        SceneObject newObj;

        switch (current_item) {
        case 0: // Sfera
            newObj.mesh = ShapeGenerator::createSphere(1.0f, 32, 32);
            newObj.name = "Sfera_" + std::to_string(objects.size());
            break;
        case 1: // Cubo (Ora corretto)
            newObj.mesh = ShapeGenerator::createCube();
            newObj.name = "Cubo_" + std::to_string(objects.size());
            break;
        case 2: // Cilindro (Parametri: BaseRadius, TopRadius, Height, Sectors, Stacks)
            newObj.mesh = ShapeGenerator::createCylinder(0.5f, 0.5f, 1.0f, 32, 1);
            newObj.name = "Cilindro_" + std::to_string(objects.size());
            break;
        case 3: // Piramide (Già implementata in ShapeGenerator)
            newObj.mesh = ShapeGenerator::createPyramid();
            newObj.name = "Piramide_" + std::to_string(objects.size());
            break;
        case 4: // Toro (Parametri: MainRadius, TubeRadius, MainSegs, TubeSegs)
            newObj.mesh = ShapeGenerator::createTorus(0.7f, 0.3f, 32, 16);
            newObj.name = "Toro_" + std::to_string(objects.size());
            break;
        case 5: // Piano (Width, Depth, TexRepeat)
            newObj.mesh = ShapeGenerator::createPlane(10.0f, 10.0f, 5.0f);
            newObj.name = "Piano_" + std::to_string(objects.size());
            newObj.position = glm::vec3(-1.0f);
            break;
        }

        // Default properties
        if (current_item != 5) newObj.position = glm::vec3(0.0f, 0.0f, 0.0f);
        newObj.scale = glm::vec3(1.0f);

        MaterialUtils::setMaterialDefault(newObj.material);

        // Texture default
        newObj.textureName = "Bianco";
        newObj.texture = TextureManager::get(newObj.textureName);

        objects.push_back(newObj);
        selectedObject = &objects.back();
    }

    ImGui::End();
}

void ImGuiManager::drawSceneHierarchy(std::vector<SceneObject>& objects, SceneObject*& selectedObject) {
    ImGui::Begin("Gerarchia Scena");

    // Pulsante rapido per deselezionare
    if (ImGui::Button("Deseleziona Tutto")) {
        selectedObject = nullptr;
    }
    ImGui::Separator();

    // Variabile per gestire la rimozione sicura durante il loop
    int nodeToDelete = -1;
    int nodeToDuplicate = -1;

    for (int i = 0; i < objects.size(); i++) {
        SceneObject& obj = objects[i];

        // ID univoco per ImGui basato sull'indice (fondamentale se hai nomi uguali)
        ImGui::PushID(i);

        // Determina se questo oggetto è quello selezionato
        // Nota: confrontiamo gli indirizzi di memoria
        bool isSelected = (selectedObject == &obj);

        // Disegna l'elemento della lista
        // Selectable ritorna true se ci clicchi sopra
        if (ImGui::Selectable(obj.name.c_str(), isSelected)) {
            selectedObject = &obj;
        }

        // --- MENU CONTESTUALE (Tasto Destro) ---
        if (ImGui::BeginPopupContextItem()) {
            // Opzione 1: Duplica
            if (ImGui::MenuItem("Duplica")) {
                nodeToDuplicate = i;
            }
            // Opzione 2: Elimina
            if (ImGui::MenuItem("Elimina")) {
                nodeToDelete = i;
            }
            ImGui::EndPopup();
        }

        if (isSelected) {
            ImGui::SetItemDefaultFocus();
        }

        ImGui::PopID();
    }

    // --- GESTIONE AZIONI DIFFERITE ---
    // Non possiamo modificare il vettore mentre lo iteriamo, quindi lo facciamo dopo

    if (nodeToDuplicate != -1) {
        SceneObject newObj = objects[nodeToDuplicate]; // Copia
        newObj.name += "_Copia";
        // Sposta leggermente la copia per vederla
        newObj.position.x += 2.0f;
        objects.push_back(newObj);

        // Seleziona la nuova copia (l'ultimo elemento)
        // Il puntatore potrebbe cambiare se il vector si rialloca -> Ricalcoliamo il puntatore dopo il push_back
        selectedObject = &objects.back();
    }

    if (nodeToDelete != -1) {
        // Se stiamo cancellando l'oggetto selezionato, deselezioniamo prima
        if (selectedObject == &objects[nodeToDelete]) {
            selectedObject = nullptr;
        }
        // Rimuovi dal vettore
        objects.erase(objects.begin() + nodeToDelete);

        selectedObject = nullptr;
    }

    ImGui::End();
}