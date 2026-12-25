#pragma once
#include <functional>
#include <vector>
#include <glad.h>
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>

class Scene;
class SceneNode;

typedef std::function<void()> RenderFunction;
typedef std::vector<RenderFunction> RenderFunctionList;

class SetupHandler
{
public:
	SetupHandler();
	bool Build(int width, int height);													//Initialise glfw, glad
	void BeginRenderLoop();																//Call Render functions that was added.

	void AddRenderFunction(RenderFunction function);			//Add Render Function
	
	void SetScene(Scene* scene);
	Scene* GetScene();

	//Vertex dragging. Positions are in the -1,1 range of the grid.
	bool PickVertex(glm::vec2 cursor);													//Grab the vertex closest to the cursor, false if there is none.
	void DragVertex(glm::vec2 cursor);													//Move the grabbed vertex to the cursor.
	void ReleaseVertex();
	void Zoom(float amount);

	static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);		//A glfw function template for using mouse informations.
	static void cursor_position_callback(GLFWwindow* window, double mouseX, double mouseY);				//Moves the grabbed vertex while mouse is held.
	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);							//A glfw function template for mouse scroll activities.
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);							//Keeps the scene square when window is resized.
	
	GLFWwindow* GetWindowPtr()const;

private:
	glm::vec2 CursorToScene(double mouseX, double mouseY)const;							//Pixel coordinates to -1,1 range.
	void FindClosestVertex(SceneNode* node, glm::vec2 cursor, float& closestDistance);

	RenderFunctionList		m_RenderFunctionList;
	GLFWwindow*				m_Window;
	Scene*								m_Scene;
	float									m_Zoom;
	SceneNode*						m_DraggedNode;
	int										m_DraggedVertex;
};
