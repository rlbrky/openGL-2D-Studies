#define GLM_ENABLE_EXPERIMENTAL //Needed for the gtx headers.
#include "Transform.h"
#include <glm/gtx/matrix_transform_2d.hpp>
#include <glm/trigonometric.hpp>

Transform::Transform() {
	m_position = glm::vec2(0.0f, 0.0f);
	m_scale = glm::vec2(1.0f, 1.0f);
	m_Rotation = glm::vec2(0.0f, 0.0f);
	m_mtxTransform = glm::mat3(1);
	m_Parent = nullptr;
}
glm::mat3 Transform::getMatrix() {
	return m_mtxTransform;
}
glm::vec2& Transform::getRotation() {
	return m_Rotation;
}
glm::vec2& Transform::getPosition() {
	return m_position;
}
glm::vec2& Transform::getScale()
{
	return m_scale;
}
Transform* Transform::GetParent()
{
	return m_Parent;
}

void Transform::SetParentTransform(Transform* parent)
{
	m_Parent = parent;
}

glm::mat3 Transform::GetWorldMatrix() const
{
	//Calculate transform in TRS - Translate - Rotate - Scale order.
	glm::mat3 matrix = glm::translate(glm::mat3(1), m_position);
	matrix = glm::rotate(matrix, glm::radians(m_Rotation.x));
	matrix = glm::scale(matrix, m_scale);

	//Parent goes to the left, so child moves, rotates and scales around its parent.
	if (m_Parent)
		return m_Parent->GetWorldMatrix() * matrix;
	return matrix;
}

void Transform::SetRotation(const glm::vec2& angles) {
	m_Rotation = angles;
	Update();
}
void Transform::SetPosition(const glm::vec2& pos) {
	m_position = pos;
	Update();
}
void Transform::SetScale(const glm::vec2& scale)
{
	m_scale = scale;
	Update();
}

void Transform::Update()
{
	m_mtxTransform = GetWorldMatrix();
}
