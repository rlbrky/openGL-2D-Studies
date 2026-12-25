#include "SceneNode.h"
#include "Shader.h"

SceneNode::SceneNode(SceneNode* parent)
{
	m_parent = parent;
	m_transform = new Transform();
	m_color = glm::vec3(1.0f, 1.0f, 0.0f);
}

SceneNode::~SceneNode()
{
	for (auto nextNode : m_childs)
		delete nextNode;
	for (auto nextMesh : m_meshes)
		delete nextMesh;
	delete m_transform;
}

void SceneNode::Build(MeshManager* MeshManager)
{
	for (auto nextNode : m_childs)
	{
		nextNode->Build(MeshManager);
	}
}

void SceneNode::Start()
{
}

void SceneNode::Update()
{
	//UPDATE Codes
	m_transform->Update();

	for (auto nextNode : m_childs)
	{
		nextNode->Update();
	}
}

void SceneNode::Draw(Shader* shader)
{
	shader->UseShader();
	shader->SetUniformColor(glm::vec4(m_color, 1.0f));

	glm::mat3 mtxTransform = m_transform->getMatrix();
	shader->SetUniformMatrixTransform(mtxTransform);

	for (auto nextMesh : m_meshes)
		nextMesh->Draw();
	for (auto nextNode : m_childs)
	{
		nextNode->Draw(shader);
	}
}

void SceneNode::AddChild(SceneNode* child)
{//Set child properties.
	//A node can't go under itself or one of its own childs, that would make an endless loop.
	for (SceneNode* node = this; node; node = node->GetParent())
	{
		if (node == child)
			return;
	}

	if (child->GetParent()) //Remove child from its previous parent.
		child->GetParent()->RemoveChild(child);

	m_childs.push_back(child);
	child->SetParent(this);
	child->GetTransform()->SetParentTransform(m_transform);
}

void SceneNode::RemoveChild(SceneNode* child)
{
	for (std::vector<SceneNode*>::iterator iter = m_childs.begin(); iter != m_childs.end(); iter++)
	{
		if (*iter == child) //Names can be the same, so compare the nodes.
		{
			m_childs.erase(iter);
			break;
		}
	}
}

void SceneNode::AddMesh(Mesh* mesh)
{
	m_meshes.push_back(mesh);
}
void SceneNode::SetParent(SceneNode* parent)
{
	m_parent = parent;
}
void SceneNode::SetName(const std::string& name)
{
	m_name = name;
}

void SceneNode::SetTransform(Transform* transform)
{
	if (m_transform)
		delete m_transform;
	m_transform = transform;
}

void SceneNode::SetColorValues(glm::vec3 colorVec)
{
	m_color = colorVec;
}

glm::vec3 SceneNode::GetColorValues()
{
	return m_color;
}

std::string SceneNode::GetName()
{
	return m_name;
}

SceneNode* SceneNode::GetChild(int index)
{
	if (index >= 0 && index < (int)m_childs.size())
		return m_childs[index];

	return nullptr;
}

SceneNode* SceneNode::GetChildByName(std::string name)
{
	for (auto child : m_childs)
	{
		if (child->GetName() == name)
		{
			return child;
		}
	}
	return nullptr;
}

SceneNode::SceneNodeList SceneNode::GetChildList()
{
	return m_childs;
}

int SceneNode::GetChildCount()
{
	return m_childs.size();
}

SceneNode* SceneNode::GetParent()
{
	return m_parent;
}
Transform* SceneNode::GetTransform()
{
	return m_transform;
}

Mesh* SceneNode::GetMesh()
{
	return m_meshes.empty() ? nullptr : m_meshes[0];
}
