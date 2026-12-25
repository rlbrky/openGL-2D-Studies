#include "UI.h"

#include "Mesh.h"
#include "MeshManager.h"
#include "SceneNode.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_stdlib.h"


UI::UI(MeshManager* meshManager, SceneNode* root)
{
	triangleCount = 0; circleCount = 0; squareCount = 0;

	m_MeshManager = meshManager;
	m_Root = root;
	m_ActiveNode = m_Root;
	childToBeName = "";

	m_DroppedNode = nullptr;
	m_DropTarget = nullptr;
}

void UI::SetSceneNodeScale(float zoom)
{
	m_Root->GetTransform()->SetScale(glm::vec2(zoom, zoom));
}

void UI::SetActiveNode(SceneNode* node)
{
	m_ActiveNode = node;
}

//Gets called every frame
void UI::Draw()
{
	ImGui::Begin("Menu");
	if(ImGui::BeginMenu("Object Creator"))
	{
		if (ImGui::MenuItem("Square"))
		{
			squareCount++;
			std::string name = "Square " + std::to_string(squareCount);
			auto mesh = m_MeshManager->createSquare(0.5f);
			SceneNode* squareNode = new SceneNode();
			squareNode->AddMesh(mesh);
			squareNode->SetName(name);
			m_Root->AddChild(squareNode);
			SetActiveNode(squareNode);
		}

		if (ImGui::MenuItem("Triangle"))
		{
			triangleCount++;
			std::string name = "Triangle " + std::to_string(triangleCount);
			auto mesh = m_MeshManager->createTriangle(0.5f);
			SceneNode* triangleNode = new SceneNode();
			triangleNode->AddMesh(mesh);
			triangleNode->SetName(name);
			m_Root->AddChild(triangleNode);
			SetActiveNode(triangleNode);
		}

		if (ImGui::MenuItem("Circle"))
		{
			circleCount++;
			std::string name = "Circle " + std::to_string(circleCount);
			auto mesh = m_MeshManager->createCircle(0.3f, 12);
			SceneNode* circleNode = new SceneNode();
			circleNode->AddMesh(mesh);
			circleNode->SetName(name);
			m_Root->AddChild(circleNode);
			SetActiveNode(circleNode);
		}
		ImGui::EndMenu();
	}
	ImGui::End();
	
	ImGui::Begin("Properties"); //PROPERTIES PANEL
	//Change Name of Object
	std::string	 name = m_ActiveNode->GetName();
	ImGui::InputText("Name", &name);
	m_ActiveNode->SetName(name);
	
	ImGui::Separator();
	//New system that lets you control 1 item at a time.(That item being the selected one.)
	ImGui::SliderFloat("Rotation", &m_ActiveNode->GetTransform()->getRotation().x, 0, 360);
	
	glm::vec2 position = m_ActiveNode->GetTransform()->getPosition();
	ImGui::SliderFloat2("Translation", &position.x, -1, 1);
	m_ActiveNode->GetTransform()->SetPosition(position);

	glm::vec3 color = m_ActiveNode->GetColorValues();
	ImGui::ColorEdit3("Color", (float*)&color);
	m_ActiveNode->SetColorValues(color);

	//Changes the shape of a square, only works on objects with 4 vertices.
	Mesh* mesh = m_ActiveNode->GetMesh();
	if (mesh && mesh->GetVAO()->GetVertexCount() == 4)
	{
		ImGui::Separator();
		if (ImGui::Button("Change Shape"))
		{
			mesh->GetVAO()->SetVertex(0, glm::vec2(-0.35f, -0.35f));
			mesh->GetVAO()->SetVertex(1, glm::vec2(0.2f, -0.2f));
			mesh->GetVAO()->SetVertex(2, glm::vec2(-0.35f, 0.35f));
			mesh->GetVAO()->SetVertex(3, glm::vec2(0.35f, 0.35f));
		}
	}
	ImGui::End(); //End of Properties Panel

	//Incomplete Save System
	/*ImGui::Begin("File Management");
	if (ImGui::Button("Save"))
	{
		//m_FileManager.SaveFile(m_Root);
	}
	if (ImGui::Button("Load"))
	{
		//m_FileManager.LoadFile();
	}
	if (ImGui::Button("Delete"))
	{
		//Delete file
	}
	ImGui::End();*/

	ImGui::Begin("Hierarchy"); //Hierarchy panel
		DrawTree(m_Root);
		if (m_DroppedNode) //Done after drawing, so the tree doesn't change while we go through it.
		{
			m_DropTarget->AddChild(m_DroppedNode);
			m_DroppedNode = nullptr;
			m_DropTarget = nullptr;
		}
	ImGui::End();
}

void UI::DrawTree(SceneNode* node)
{
	if (node)
	{
		unsigned int flags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnDoubleClick;
		if (node == m_ActiveNode)
		{
			flags |= ImGuiTreeNodeFlags_Selected;
		}
		if (node->GetChildList().size() == 0) //If node has no child, don't show arrow.
		{
			flags |= ImGuiTreeNodeFlags_Leaf;
		}
		//Node's address is the ID, because names can be the same or change while typing.
		bool isOpen = ImGui::TreeNodeEx((void*)node, flags, "%s", node->GetName().c_str());

		if (ImGui::BeginDragDropTarget())//Drop procedures.
		{
			if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("Organise_Tree"))
			{
				m_DroppedNode = *(SceneNode**)payload->Data;
				m_DropTarget = node;
			}

			ImGui::EndDragDropTarget();
		}
		if (ImGui::IsItemActive())
		{
			m_ActiveNode = node;
			if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_None)) //No flags set bc every node is both source and targets.
			{
				//Set it to carry nodes
				ImGui::SetDragDropPayload("Organise_Tree", &node, sizeof(SceneNode*), ImGuiCond_Once);
				ImGui::EndDragDropSource();
			}
		}

		if (isOpen)
		{
			for (int i = 0; i < node->GetChildCount(); i++)
			{ //Write sceneNode's childs to panel
				DrawTree(node->GetChild(i));
			}
			ImGui::TreePop();
		}
	}
}

//OLD SYSTEM THAT LETS YOU SEE ALL ITEMS.
/*
	Iterate through and create ImGui sliders to manipulate rotation and transition of the selected object.
	for (int i = 0; i < m_ActiveNode->GetChildCount(); i++)
	{
		//To get unique ID's for the same name in ImGui we use Push/Pop ID functions.
		ImGui::PushID(i);
		ImGui::SliderFloat("Rotation", &m_ActiveNode->GetChild(i)->GetTransform()->getEulerAngles().x, 0, 360);
		ImGui::SliderFloat2("Transition", &m_ActiveNode->GetChild(i)->GetTransform()->getPosition().x, -1, 1);
		ImGui::PopID();
	}*/