#include "Model.h"
#include <iostream>

const unsigned int width = 800;
const unsigned int height = 800;

int main()
{
    // Initialize GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // Tell GLFW what version of OpenGL we are using 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create a GLFWwindow object
    GLFWwindow* window = glfwCreateWindow(width, height, "Model Viewer", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Introduce the window into the current context
    glfwMakeContextCurrent(window);

    // Load GLAD so it configures OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Specify the viewport of OpenGL in the Window
    glViewport(0, 0, width, height);

    // Generates Shader object using shaders default.vert and default.frag
    Shader shaderProgram("default.vert", "default.frag");

    // Check if shader compiled successfully
  /*  if (!shaderProgram.isCompiled()) {
        std::cout << "Shader compilation failed!" << std::endl;
        return -1;
    }*/

    // Take care of all the light related things
    glm::vec4 lightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    glm::vec3 lightPos = glm::vec3(0.5f, 0.5f, 0.5f);

    shaderProgram.Activate();
    glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
    glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);

    // Enables the Depth Buffer
    glEnable(GL_DEPTH_TEST);

    // Creates camera object - start a bit further back
    Camera camera(width, height, glm::vec3(0.0f, 0.0f, 5.0f));

    // Load in a model with error checking
    std::cout << "Loading model..." << std::endl;
    try {
        Model model("models/map/scene.gltf");
        std::cout << "Model loaded successfully!" << std::endl;

        // Print model info for debugging
        //std::cout << "Model has " << model.getMeshes().size() << " meshes" << std::endl;

        // Main while loop
        while (!glfwWindowShouldClose(window)) {
            // Specify the color of the background
            glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
            // Clean the back buffer and depth buffer
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Handles camera inputs
            //camera.Inputs(window);
            camera.Update(window);
            
            // Updates and exports the camera matrix to the Vertex Shader
            camera.updateMatrix(45.0f, 0.1f, 100.0f);

            // Draw the model
            model.Draw(shaderProgram, camera);

            // Swap the back buffer with the front buffer
            glfwSwapBuffers(window);
            // Take care of all GLFW events
            glfwPollEvents();
        }
    }
    catch (const std::exception& e) {
        std::cout << "Failed to load model: " << e.what() << std::endl;
        // Continue with the loop to show the error message
        while (!glfwWindowShouldClose(window)) {
            glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }

    // Delete all the objects we've created
    shaderProgram.Delete();
    // Delete window before ending the program
    glfwDestroyWindow(window);
    // Terminate GLFW before ending the program
    glfwTerminate();
    return 0;
}