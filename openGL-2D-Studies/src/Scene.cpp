#include "Scene.h"
#include <glad.h>
#include "MeshManager.h"
#include "VAOManager.h"
#include "SceneNode.h"
#include "UI.h"
#include "Grid.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

Scene::Scene(GLFWwindow* myWindow)
{
	gridVAO = grid.createGrid(10);
	m_VaoManager = new VAOManager();
	m_MeshManager = new MeshManager(m_VaoManager);
	shader = new Shader();
	CreateShader();
	m_Root = new SceneNode();
	m_Root->SetName("Scene");
	m_UI = new UI(m_MeshManager, m_Root);
	Build(myWindow);
}

Scene::~Scene()
{
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext(); //Saves the panel layout to imgui.ini too.

	delete m_UI;
	delete m_Root;
	delete m_MeshManager;
	delete m_VaoManager;
	delete shader;
}

void Scene::Build(GLFWwindow* myWindow)
{
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(myWindow, true);
	ImGui_ImplOpenGL3_Init();

	ImGui::StyleColorsDark();
}

void Scene::Draw()
{
	glBindVertexArray(gridVAO);
	grid.gridShader->UseShader();
	glDrawElements(GL_LINES, grid.GetGridIndexCount(), GL_UNSIGNED_INT, 0);

	m_Root->Draw(shader);
	DrawGui();
}

void Scene::Update()
{
	m_Root->Update();
}

//Can add parameters for different shaders.
void Scene::CreateShader()
{
	shader->CreateFromFiles(vertexShader, fragmentShader);
}

UI* Scene::GetUI() {
	return m_UI;
}

SceneNode* Scene::GetRoot() {
	return m_Root;
}

void Scene::DrawGui()
{
	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplGlfw_NewFrame();
	ImGui::NewFrame();

	//Creating Scene
	m_UI->Draw();

	ImGui::EndFrame();
	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

MeshManager* Scene::getMeshManager()
{
	return m_MeshManager;
}

VAOManager* Scene::GetVaoManager() {
	return m_VaoManager;
}