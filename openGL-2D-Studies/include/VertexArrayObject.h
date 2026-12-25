#pragma once
#include "VertexTypes.h"
class VertexArrayObject
{
private:
	unsigned int m_VboID;
	unsigned int m_IboID;
	unsigned int m_VaoID;
	std::vector<unsigned int> m_AttribList;
	unsigned int m_IndexCount;
	VertexTypeList m_Vertices;																									//Copy of the data in VBO, 3 floats for every vertex.
public:
	VertexArrayObject();
	~VertexArrayObject();

	void Build(const VertexTypeList& vertices, const IndexList& indexList);			//Standart Opengl pipeline with VAO, VBO, IBO

	unsigned int GetVboID();

	int GetIndexCount();
	int GetVertexCount();

	glm::vec2 GetVertex(int index);																							//Local position of the vertex.
	void SetVertex(int index, const glm::vec2& position);													//Changes both our copy and the VBO.

	void Activate();																														//Bind vertexArray and VertexAttribArray
	void Deactivate();
};
