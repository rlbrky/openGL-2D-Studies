#include "SetupHandler.h"

#include "Scene.h"
#include "SceneNode.h"
#include "UI.h"
#include "VertexArrayObject.h"
#include "imgui.h"

#include <algorithm>
#include <iostream>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>

namespace
{
	const float PICK_DISTANCE = 0.05f;	//How close the cursor has to be to grab a vertex.
	const float ZOOM_STEP = 0.125f;
	const float MIN_ZOOM = 0.125f;		//Has to stay above 0, otherwise objects vanish or flip.
	const float MAX_ZOOM = 4.0f;
}

SetupHandler::SetupHandler()
{
	m_Window = nullptr;
	m_Scene = nullptr;
	m_Zoom = 1.0f;
	m_DraggedNode = nullptr;
	m_DraggedVertex = -1;
}

GLFWwindow* SetupHandler::GetWindowPtr()const
{
	return m_Window;
}

bool SetupHandler::Build(int width, int height)
{
	if (!glfwInit())
	{
		std::cout << "Failed to initialize GLFW" << std::endl;
		return false;
	}

	//Shaders are written for 3.3. MacOS only gives a modern context if we ask for core + forward compatible.
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

	m_Window = glfwCreateWindow(width, height, "MyWindow", NULL, NULL);

	if (m_Window == NULL)
	{
		std::cout << "Can not open window" << std::endl;
		glfwTerminate();
		return false;
	}

	glfwSetWindowUserPointer(m_Window, this);

	glfwSetMouseButtonCallback(m_Window, mouse_button_callback);
	glfwSetCursorPosCallback(m_Window, cursor_position_callback);

	//Mouse scroll callback for zoom property.
	glfwSetScrollCallback(m_Window, scroll_callback);
	glfwSetFramebufferSizeCallback(m_Window, framebuffer_size_callback);

	glfwMakeContextCurrent(m_Window);
	glfwSwapInterval(1); //Don't draw faster than the screen refreshes.

	//Checking if GLAD is working correctly.
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize OpenGL context" << std::endl;
		glfwTerminate();
		return false;
	}

	//Framebuffer can be bigger than the window (Retina screens).
	int framebufferWidth, framebufferHeight;
	glfwGetFramebufferSize(m_Window, &framebufferWidth, &framebufferHeight);
	framebuffer_size_callback(m_Window, framebufferWidth, framebufferHeight);

	return true;
}

void SetupHandler::AddRenderFunction(RenderFunction function)
{
	m_RenderFunctionList.push_back(function);
}

void SetupHandler::BeginRenderLoop()
{
	while (!glfwWindowShouldClose(m_Window)) {
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		for (auto& nextFunction : m_RenderFunctionList)
		{
			nextFunction();
		}

		glfwSwapBuffers(m_Window);

		glfwPollEvents();
	}
}

void SetupHandler::SetScene(Scene* scene)
{
	m_Scene = scene;
}

Scene* SetupHandler::GetScene()
{
	return m_Scene;
}

glm::vec2 SetupHandler::CursorToScene(double mouseX, double mouseY)const
{
	int width, height;
	glfwGetWindowSize(m_Window, &width, &height);

	//Scene is drawn to a centered square, see framebuffer_size_callback.
	double size = std::max(1, std::min(width, height));
	double x = (2.0 * mouseX - width) / size;
	double y = (height - 2.0 * mouseY) / size;
	return glm::vec2((float)x, (float)y);
}

void SetupHandler::FindClosestVertex(SceneNode* node, glm::vec2 cursor, float& closestDistance)
{
	if (Mesh* mesh = node->GetMesh())
	{
		//Matrix has the position, rotation, scale and all the parents of the object in it.
		glm::mat3 transform = node->GetTransform()->GetWorldMatrix();
		VertexArrayObject* vao = mesh->GetVAO();

		for (int i = 0; i < vao->GetVertexCount(); i++)
		{
			glm::vec2 position = glm::vec2(transform * glm::vec3(vao->GetVertex(i), 1.0f));
			float distance = glm::distance(position, cursor);
			if (distance <= closestDistance) //Equal ones go to the object that is drawn on top.
			{
				closestDistance = distance;
				m_DraggedNode = node;
				m_DraggedVertex = i;
			}
		}
	}

	for (auto child : node->GetChildList())
	{
		FindClosestVertex(child, cursor, closestDistance);
	}
}

bool SetupHandler::PickVertex(glm::vec2 cursor)
{
	ReleaseVertex();
	if (!m_Scene)
		return false;

	float closestDistance = PICK_DISTANCE;
	FindClosestVertex(m_Scene->GetRoot(), cursor, closestDistance);
	return m_DraggedNode != nullptr;
}

void SetupHandler::DragVertex(glm::vec2 cursor)
{
	if (!m_DraggedNode)
		return;

	//Buffers hold local positions, so cursor has to go through the inverse of the object's transform.
	glm::mat3 toLocal = glm::inverse(m_DraggedNode->GetTransform()->GetWorldMatrix());
	glm::vec2 localPosition = glm::vec2(toLocal * glm::vec3(cursor, 1.0f));
	m_DraggedNode->GetMesh()->GetVAO()->SetVertex(m_DraggedVertex, localPosition);
}

void SetupHandler::ReleaseVertex()
{
	m_DraggedNode = nullptr;
	m_DraggedVertex = -1;
}

void SetupHandler::Zoom(float amount)
{
	if (!m_Scene)
		return;

	m_Zoom = std::max(MIN_ZOOM, std::min(MAX_ZOOM, m_Zoom + amount * ZOOM_STEP));
	m_Scene->GetUI()->SetSceneNodeScale(m_Zoom);
}

void SetupHandler::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	SetupHandler* handler = static_cast<SetupHandler*>(glfwGetWindowUserPointer(window));

	if (button != GLFW_MOUSE_BUTTON_LEFT)
		return;

	//Clicks on the panels should not grab the objects behind them.
	if (action == GLFW_PRESS && !ImGui::GetIO().WantCaptureMouse)
	{
		double mouseX, mouseY;
		glfwGetCursorPos(window, &mouseX, &mouseY);
		handler->PickVertex(handler->CursorToScene(mouseX, mouseY));
	}
	else if (action == GLFW_RELEASE)
	{
		handler->ReleaseVertex();
	}
}

void SetupHandler::cursor_position_callback(GLFWwindow* window, double mouseX, double mouseY)
{
	SetupHandler* handler = static_cast<SetupHandler*>(glfwGetWindowUserPointer(window));
	handler->DragVertex(handler->CursorToScene(mouseX, mouseY));
}

void SetupHandler::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	SetupHandler* handler = static_cast<SetupHandler*>(glfwGetWindowUserPointer(window));

	if (!ImGui::GetIO().WantCaptureMouse)
		handler->Zoom((float)yoffset); //Trackpads send fractions, not just 1 and -1.
}

void SetupHandler::framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	int size = std::min(width, height);
	glViewport((width - size) / 2, (height - size) / 2, size, size);
}
