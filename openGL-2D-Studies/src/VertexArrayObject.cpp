#include "VertexArrayObject.h"
#include <glad.h>

VertexArrayObject::VertexArrayObject() {
	m_VaoID = 0;
	m_VboID = 0;
	m_IboID = 0;
	m_IndexCount = 0;
}

void VertexArrayObject::Build(const VertexTypeList& vertices, const IndexList& indices) {
	glGenVertexArrays(1, &m_VaoID);
	glGenBuffers(1, &m_VboID);
	glGenBuffers(1, &m_IboID);

	glBindVertexArray(m_VaoID);
	glBindBuffer(GL_ARRAY_BUFFER, m_VboID);
	//Giving the class size multiplied by list size
	glBufferData(GL_ARRAY_BUFFER, sizeof(VertexTypes) * vertices.size(), &vertices[0], GL_DYNAMIC_DRAW);
	//Be Careful about the 3 here
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indices.size(), &indices[0], GL_STATIC_DRAW);

	m_AttribList.push_back(0);

	m_Vertices = vertices;

	m_IndexCount = indices.size();
}

unsigned int VertexArrayObject::GetVboID()
{
	if (m_VboID)
		return m_VboID;
	else
		return 0;
}

void VertexArrayObject::Activate() {
	glBindVertexArray(m_VaoID);
	for (auto next : m_AttribList)
		glEnableVertexAttribArray(next);
}

void VertexArrayObject::Deactivate() {
	for (auto next : m_AttribList)
		glDisableVertexAttribArray(next);
	glBindVertexArray(0);
}

int VertexArrayObject::GetIndexCount() {
	return m_IndexCount;
}

int VertexArrayObject::GetVertexCount() {
	return m_Vertices.size() / 3;
}

glm::vec2 VertexArrayObject::GetVertex(int index)
{
	return glm::vec2(m_Vertices.at(index * 3), m_Vertices.at(index * 3 + 1));
}

void VertexArrayObject::SetVertex(int index, const glm::vec2& position)
{
	m_Vertices.at(index * 3) = position.x;
	m_Vertices.at(index * 3 + 1) = position.y;

	glBindBuffer(GL_ARRAY_BUFFER, m_VboID);
	glBufferSubData(GL_ARRAY_BUFFER, index * 3 * sizeof(float), 2 * sizeof(float), &m_Vertices[index * 3]);
}

VertexArrayObject::~VertexArrayObject() {
	if (m_VboID)
		glDeleteBuffers(1, &m_VboID);
	if (m_VaoID)
		glDeleteVertexArrays(1, &m_VaoID);
	if (m_IboID)
		glDeleteBuffers(1, &m_IboID);
}