//------- Ignore this ----------
#include<filesystem>

#include "headers/Camera.h"
#include "Cube.h"
#include "Ground.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "LightRays.h"
#include "Line.h"
//------------------------------

#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<stb/stb_image.h>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>


#include"headers/Colors.h"
#include"shaderClass.h"
#include"Line.h"
#include"VAO.h"
#include"VBO.h"
#include"EBO.h"



const unsigned int width = 800;
const unsigned int height = 800;
float speed = 0.5f;
bool xRot = false, yRot = false, zRot = false, rays = false;
bool lineX = false, lineY = false, lineZ = false;
glm::vec3 lightPos(2.0f, 3.0f, 1.0f);


bool DrawPerlinMenu() {
	bool changed = false;

	ImGui::Begin("Light Settings");


	// Speed
	changed |= ImGui::SliderFloat("speed", &speed, -5, 5);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;

	// The power of light "the force be with you"
	ImGui::SliderFloat3("light pos", &lightPos.x, -10.0f, 10.0f);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;

	// Rotaiton
	changed |= ImGui::Checkbox("XROT", &xRot);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	ImGui::SameLine();
	changed |= ImGui::Checkbox("YROT", &yRot);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	ImGui::SameLine();
	changed |= ImGui::Checkbox("ZROT", &zRot);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;

	// linile alea colorate de axe
	changed |= ImGui::Checkbox("LineX Axis", &lineX);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	ImGui::SameLine();
	changed |= ImGui::Checkbox("LineY Axis", &lineY);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
	ImGui::SameLine();
	changed |= ImGui::Checkbox("LineZ", &lineZ);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;

	// the Light
	changed |= ImGui::Checkbox("Rays for light", &rays);
	if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;

	ImGui::End();

	return changed;
}



int main()
{

	glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
	// Initialize GLFW
	glfwInit();

	// Tell GLFW what version of OpenGL we are using
	// In this case we are using OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// Tell GLFW we are using the CORE profile
	// So that means we only have the modern functions
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create a GLFWwindow object of 800 by 800 pixels
	GLFWwindow* window = glfwCreateWindow(width, height, "Cube", NULL, NULL);
	// Error check if the window fails to create
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	// Introduce the window into the current context
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	gladLoadGL();
	// Specify the viewport of OpenGL in the Window
	// In this case the viewport goes from x = 0, y = 0, to x = 800, y = 800
	glViewport(0, 0, width, height);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");




	GLfloat centerPoint[2] = {0.0f, 0.0f};
	Cube cube(centerPoint, 0.5f, 0.5f, colors::white);
	cube.cubeInit();

	Ground ground(centerPoint, colors::gray);
	ground.GroundInit();

	LightRays light;
	light.init();

	GLfloat lineX_[12] = {
		-10.0f, 0.02f, 0.0f,
		-10.0f, -0.02f, 0.0f,
		10.0f, 0.02f, 0.0f,
		10.0f, -0.02f, 0.0f

	};
	Line LineXRay(lineX_, colors::red);
	LineXRay.LineInit();

	GLfloat lineY_[12] = {
		-0.02f, 10.0f, 0.0f,
		-0.02f, -10.0f, 0.0f,
		0.02f, 10.0f, 0.0f,
		0.02f,  - 10.0f, 0.0f,
	};
	Line LineYRay(lineY_, colors::green);
	LineYRay.LineInit();

	GLfloat lineZ_[12] = {
		0.0f, -0.02f, 10.0f,
		0.0f, -0.02f, -10.0f,
		0.0f, 0.02f, 10.0f,
		0.0f, 0.02f, -10.0f
	};
	Line LineZRay(lineZ_, colors::blue);
	LineZRay.LineInit();


	// Enables the Depth Buffer
	glEnable(GL_DEPTH_TEST);

	glm::vec3 rotaiton(0, 0, 0);

	bool dirty = true;


	Camera camera(width, height, glm::vec3(0.0f, 0.0f, 2.0f));

	// Main while loop
	while (!glfwWindowShouldClose(window))
	{
		// Draws the color of the back
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();


		if (DrawPerlinMenu()) dirty = true;
		// Clean the back buffer and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		if (xRot) {
			rotaiton.x = 1;
		} else {
			rotaiton.x = 0;
		}

		if (yRot) {
			rotaiton.y = 1;
		} else {
			rotaiton.y = 0;
		}

		if (zRot) {
			rotaiton.z = 1;
		} else {
			rotaiton.z = 0;
		}

		if ((!zRot && !xRot && !yRot)) {
			speed = 0.0f;
			rotaiton = glm::vec3(1.0f, 1.0f, 1.0f);
		}



		cube.getCubeShader().Activate();


		// Handles camera inputs
		if (!ImGui::GetIO().WantCaptureMouse)
			camera.Inputs(window);
		// Updates and exports the camera matrix to the Vertex Shader
		camera.Matrix(45.0f, 0.1f, 100.0f, cube.getCubeShader(), "camMatrix");

		cube.drawCube(speed, width, height, rotaiton);


		ground.GroundShader.Activate();
		camera.Matrix(45.0f, 0.1f, 500.0f, ground.GroundShader, "camMatrix");
		ground.drawGround(lightPos, cube.modelMatrix, cube.boxMin, cube.boxMax);

		if (rays)
			light.draw(camera, lightPos, cube.modelMatrix, cube.vertices, -0.5);

		if (lineX) {
			LineXRay.LineShader.Activate();
			camera.Matrix(45.0f, 0.1f, 500.0f, LineXRay.LineShader, "camMatrix");
			LineXRay.drawLine();
		}

		if (lineY) {
			LineYRay.LineShader.Activate();
			camera.Matrix(45.0f, 0.1f, 500.0f, LineYRay.LineShader, "camMatrix");
			LineYRay.drawLine();
		}

		if (lineZ) {
			LineZRay.LineShader.Activate();
			camera.Matrix(45.0f, 0.1f, 500.0f, LineZRay.LineShader, "camMatrix");
			LineZRay.drawLine();
		}


		// draw ImGui on top
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// Swap the back buffer with the front buffer
		glfwSwapBuffers(window);
		// Take care of all GLFW events
		glfwPollEvents();
	}


	cube.cubeDelete();
	ground.GroundDelete();
	light.lightDelete();
	LineXRay.LineDelete();
	LineYRay.LineDelete();
	LineZRay.LineDelete();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();


	// Delete window before ending the program
	glfwDestroyWindow(window);
	// Terminate GLFW before ending the program
	glfwTerminate();
	return 0;
}