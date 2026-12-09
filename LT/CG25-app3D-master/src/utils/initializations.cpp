#include "initializations.h"

#include <glm/glm.hpp>
#include <glm/fwd.hpp>

#include "../entities/PhysicalObjectFactory.h"
#include "../entities/PhysicalObject.h"

int init_gl_glfw() {

	if (!glfwInit()) return -1;

	// Set context and profile properties
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	// Enable double buffering
	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);

	return 0;
}

/* Create a windowed mode window and its OpenGL context */
GLFWwindow* init_window_context_events() {

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    
    const GLFWvidmode* mode = glfwGetVideoMode(monitor); // Contains current monitor resolution

    int window_width = (int)(WIDTH_RESIZE_FACTOR * mode->width);
    int window_height = (int)(HEIGHT_RESIZE_FACTOR * mode->height);
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, WINDOW_NAME, NULL, NULL);

    if (!window) {
        std::cout << "Failde to create the window !" << std::endl;
        glfwTerminate();
        return NULL;
    }

    /* Creates the current context and associates it with window.
     * In OpenGL, a rendering context is a state machine that stores all the necessary
     * information and resources for graphics rendering.
     */
    glfwMakeContextCurrent(window);


    // Checks whether the GLAD library successfully loaded all required OpenGL function pointers.
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to load opengl function pointers !" << std::endl;
        glfwTerminate();
        return NULL;
    }

    return window;
}

void init_callbacks(GLFWwindow* window) {

    // Reset mouse position before attaching callback
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPos(window, 0, 0);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    glfwSetCursorPosCallback(window, cursor_position_callback);

    glfwSetKeyCallback(window, key_callback);

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetDropCallback(window, dragdrop_callback);
}

void init_imgui(GLFWwindow* window) {

    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    // Get ImGui IO object to configure options
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = FONT_RESIZE_FACTOR;
    io.IniFilename = NULL; // Deactivate ini file

    ImGui::StyleColorsDark(); // Set ImGUI dark theme

    // Initialize ImGui for GLFW and OpenGL 3.3
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
}

std::map<std::string, Shader*>* init_shaders() {
    std::map<std::string, Shader*>* shaders = new std::map<std::string, Shader*>();
    shaders->insert({ FLAT_SHADER_NAME, new Shader(FLAT_SHADER_NAME, "flat.vert", "flat.frag") });
    shaders->insert({ GOURAUD_SHADER_NAME, new Shader(GOURAUD_SHADER_NAME, "gouraud.vert", "gouraud.frag") });
    shaders->insert({ PHONG_SHADER_NAME, new Shader(PHONG_SHADER_NAME, "phong.vert", "phong.frag") });
    shaders->insert({ REFLECTION_SHADER_NAME, new Shader(REFLECTION_SHADER_NAME, "reflection.vert", "reflection.frag") });
    shaders->insert({ WAVE_SHADER_NAME, new Shader(WAVE_SHADER_NAME, "wave.vert", "gouraud.frag") });
    return shaders;
}

std::map<std::string, Texture*>* init_textures() {
    std::map<std::string, Texture*>* textures = new std::map<std::string, Texture*>();
    textures->insert({ GRASS_TEXTURE_NAME, new Texture("Grass", (std::string(TEXTURES_PATH) + std::string("grass.png")).c_str()) });
    textures->insert({ "Cement", new Texture("Cement", (std::string(TEXTURES_PATH) + std::string("grey_cement.jpg")).c_str()) });
    textures->insert({ "Italian flag", new Texture("Italian flag", (std::string(TEXTURES_PATH) + std::string("italian_flag.jpg")).c_str())});
    textures->insert({ WATER_TEXTURE_NAME, new Texture(WATER_TEXTURE_NAME, (std::string(TEXTURES_PATH) + std::string("water.jpg")).c_str())});
    textures->insert({ "Mickey Mouse", new Texture("Mickey Mouse", (std::string(TEXTURES_PATH) + std::string("mickey_mouse.jpg")).c_str())});
    textures->insert({ "Brick Wall", new Texture("Brick Wall", (std::string(TEXTURES_PATH) + std::string("brick_wall.jpg")).c_str())});
    textures->insert({ "Steve", new Texture("Steve", (std::string(TEXTURES_PATH) + std::string("steve.jpg")).c_str()) });
    textures->insert({ "Horse", new Texture("Horse", (std::string(TEXTURES_PATH) + std::string("horse.jpg")).c_str()) });
    textures->insert({ BRASS_TEXTURE_NAME, new Texture(BRASS_TEXTURE_NAME, (std::string(TEXTURES_PATH) + std::string("brass.png")).c_str()) });
    return textures;
}

std::map<std::string, Material*>* init_materials() {
    std::map<std::string, Material*>* materials = new std::map<std::string, Material*>();

    // No material
    glm::vec3 no_material_ambient = vec3(1);
    glm::vec3 no_material_diffuse = vec3(0);
    glm::vec3 no_material_specular = vec3(0);
    float no_material_shininess = 1;
    materials->insert({ NO_MATERIAL_NAME, new Material(NO_MATERIAL_NAME, no_material_ambient, no_material_diffuse, no_material_specular, no_material_shininess) });

    // Red plastic
    glm::vec3 red_plastic_ambient = { 0.1f, 0.0f, 0.0f };
    glm::vec3 red_plastic_diffuse = { 0.6f, 0.1f, 0.1f };
    glm::vec3 red_plastic_specular = { 0.7f, 0.6f, 0.6f };
    float red_plastic_shininess = 150.0f;
    materials->insert({ "Red Plastic", new Material("Red Plastic", red_plastic_ambient, red_plastic_diffuse, red_plastic_specular, red_plastic_shininess) });

    // Brass
    glm::vec3 brass_ambient = { 0.5f, 0.06f, 0.015f };
    glm::vec3 brass_diffuse = { 0.78f, 0.57f, 0.11f };
    glm::vec3 brass_specular = { 0.99f, 0.91f, 0.81f };
    float brass_shininess = 27.8f;
    materials->insert({ BRASS_MATERIAL_NAME, new Material(BRASS_MATERIAL_NAME, brass_ambient, brass_diffuse, brass_specular, brass_shininess)});

    // Emerald
    glm::vec3 emerald_ambient = { 0.0215f, 0.04745f, 0.0215f };
    glm::vec3 emerald_diffuse = { 0.07568f, 0.61424f, 0.07568f };
    glm::vec3 emerald_specular = { 0.633f, 0.727811f, 0.633f };
    float emerald_shininess = 78.8f;
    materials->insert({ "Emerald", new Material("Emerald", emerald_ambient, emerald_diffuse, emerald_specular, emerald_shininess) });

    // Snow white
    glm::vec3 snow_white_ambient = { 0.2f, 0.2f, 0.2f };
    glm::vec3 snow_white_diffuse = { 0.95f, 0.96f, 0.98f };
    glm::vec3 snow_white_specular = { 0.8f, 0.8f, 0.8f };
    float snow_white_shininess = 1.78125f;
    materials->insert({ "Snow White", new Material("Snow White", snow_white_ambient, snow_white_diffuse, snow_white_specular, snow_white_shininess) });

    // Yellow
    glm::vec3 yellow_ambient = { 0.8f, 0.8f, 0.0f };
    glm::vec3 yellow_diffuse = { 1.0f, 1.0f, 0.6f };
    glm::vec3 yellow_specular = { 0.9f, 0.9f, 0.04f };
    float yellow_shininess = 1.78125f;
    materials->insert({ "Yellow", new Material("Yellow", yellow_ambient, yellow_diffuse, yellow_specular, yellow_shininess) });

    // Pink
    glm::vec3 pink_ambient = { 0.05f, 0.0f, 0.0f };
    glm::vec3 pink_diffuse = { 0.5f, 0.4f, 0.4f };
    glm::vec3 pink_specular = { 0.7f, 0.04f, 0.04f };
    float pink_shininess = 1.78125f;
    materials->insert({ "Pink", new Material("Pink", pink_ambient, pink_diffuse, pink_specular, pink_shininess) });

    // Brown
    glm::vec3 brown_ambient = { 0.19125f, 0.0735f, 0.0225f };
    glm::vec3 brown_diffuse = { 0.7038f, 0.27048f, 0.0828f };
    glm::vec3 brown_specular = { 0.256777f, 0.137622f, 0.086014f };
    float brown_shininess = 12.8f;
    materials->insert({ "Brown", new Material("Brown", brown_ambient, brown_diffuse, brown_specular, brown_shininess) });

    // Grass
    glm::vec3 grass_ambient = { 0.02f, 0.04f, 0.02f };
    glm::vec3 grass_diffuse = { 0.8f, 0.9f, 0.7f };
    glm::vec3 grass_specular = { 0.02f, 0.02f, 0.02f };
    float grass_shininess = 2.0f;
    materials->insert({ GRASS_MATERIAL_NAME, new Material(GRASS_MATERIAL_NAME, grass_ambient, grass_diffuse, grass_specular, grass_shininess) });

    // Water
    glm::vec3 water_ambient = { 0.0f, 0.1f, 0.2f };
    glm::vec3 water_diffuse = { 0.1f, 0.3f, 0.5f };
    glm::vec3 water_specular = { 0.9f, 0.9f, 0.9f };
    float water_shininess = 65.0f;
    materials->insert({ WATER_MATERIAL_NAME, new Material(WATER_MATERIAL_NAME, water_ambient, water_diffuse, water_specular, water_shininess) });

    return materials;
}

void add_scene_objects(Scene* scene, map<string, Shader*>* shaders, map<string, Texture*>* textures, map<string, Material*>* materials) {
    PhysicalObjectFactory* objectsFactory = scene->getObjectsFactory();
    PhysicalObject* toAdd;
    toAdd = objectsFactory->createBase();
    toAdd->getMeshes()->at("Plane")->setTexture(textures->at(GRASS_TEXTURE_NAME));
    toAdd->getMeshes()->at("Plane")->setMaterial(materials->at(GRASS_MATERIAL_NAME));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Hyrule_Castle.obj").c_str());
    toAdd->setName("Castle");
    toAdd->updateModelMatrix(vec3(-52, 40, -70), vec3(0, 1, 0), 35, vec3(40));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Island.obj").c_str());
    toAdd->setName("Island");
    toAdd->updateModelMatrix(vec3(160, 149, 105), vec3(0, 1, 0), 60, vec3(150));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createSimplePlane(vec3(1));
    toAdd->setName("Lake");
    toAdd->getMeshes()->at("Plane")->setTexture(textures->at(WATER_TEXTURE_NAME));
    toAdd->getMeshes()->at("Plane")->setMaterial(materials->at(WATER_MATERIAL_NAME));
    toAdd->getMeshes()->at("Plane")->setShader(shaders->at(WAVE_SHADER_NAME));
    toAdd->updateModelMatrix(vec3(160, 0.4f, 105), vec3(0, 1, 0), 60, vec3(300, 0.4f, 300));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Urbosa.obj").c_str());
    toAdd->setName("Urbosa");
    toAdd->updateModelMatrix(vec3(42.5f, CHARACTER_SIZE, -34.5f), vec3(0, 1, 0), -27, vec3(CHARACTER_SIZE));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Paya.obj").c_str());
    toAdd->setName("Paya");
    toAdd->updateModelMatrix(vec3(20, CHARACTER_SIZE, -43), vec3(0, 1, 0), -19, vec3(CHARACTER_SIZE));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Zelda.obj").c_str());
    toAdd->setName("Zelda");
    toAdd->updateModelMatrix(vec3(-2, CHARACTER_SIZE, -42), vec3(0, 1, 0), 6.3f, vec3(CHARACTER_SIZE));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Horse.obj").c_str());
    toAdd->setName("Horse");
    toAdd->updateModelMatrix(vec3(-28, CHARACTER_SIZE, 60), vec3(0, 1, 0), 145, vec3(CHARACTER_SIZE));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Ganon.obj").c_str());
    toAdd->setName("Ganon");
    toAdd->updateModelMatrix(vec3(-48, CHARACTER_SIZE * 3, -10), vec3(0, 1, 0), 80, vec3(CHARACTER_SIZE * 3));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "House.obj").c_str());
    toAdd->setName("House");
    toAdd->updateModelMatrix(vec3(-66, 27.9f, 51), vec3(0, 1, 0), 115, vec3(30));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Link.obj").c_str());
    toAdd->setName("Link");
    toAdd->updateModelMatrix(vec3(-25, CHARACTER_SIZE, 52), vec3(0, 1, 0), 120, vec3(CHARACTER_SIZE));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Bass.obj").c_str());
    toAdd->setName("Fish");
    toAdd->updateModelMatrix(vec3(56, 2, 20), vec3(0, 1, 0), 190, vec3(3));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createSimpleTorus(vec3(1));
    toAdd->setName("Swim Ring");
    toAdd->updateModelMatrix(vec3(26.5f, -1.3, 78), vec3(0), 0, vec3(3));
    toAdd->getMeshes()->at("Torus")->setMaterial(materials->at(EMERALD_MATERIAL_NAME));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createFromFile((string(MESHES_PATH) + "Diamond.obj").c_str());
    toAdd->setName("Diamond");
    toAdd->updateModelMatrix(vec3(19, 3, -16), vec3(1, 0, 0), 90, vec3(3));
    toAdd->getMeshes()->at("Body__Mt_Ore")->setShader(shaders->at(REFLECTION_SHADER_NAME));
    scene->addObject(toAdd);
    toAdd = objectsFactory->createTriforce(vec3(0));
    toAdd->setName("Triforce");
    toAdd->updateModelMatrix(vec3(-1, 0, 17.5f), vec3(0), 0, vec3(3, 4.5f, 3));
    for (auto m : *toAdd->getMeshes()) {
        m.second->setMaterial(materials->at(BRASS_MATERIAL_NAME));
        m.second->setTexture(textures->at(BRASS_TEXTURE_NAME));
    }
    scene->addObject(toAdd);
    scene->setRotatingObject(toAdd);
}
