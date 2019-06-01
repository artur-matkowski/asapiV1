#include "Colider.hpp"
#include "OGLE.hpp"
#include "Shader.hpp"
#include <math.h> 
#include "glm/gtx/string_cast.hpp"

#include <iostream>

void Colider::OnAttach(GameObject & _go)
{
	go = &_go;
};

Vector2f World2ScreenSpace(const Vector3f & point)
{
	GLfloat mat[16];

	Vector2f ret;

	glGetFloatv(GL_MODELVIEW_MATRIX, mat);


	ret.x = mat[0] * point.x + mat[4] * point.y + mat[8] * point.z + mat[12];
	ret.y = mat[1] * point.x + mat[5] * point.y + mat[9] * point.z + mat[13];
	//ret.z = mat[2] * point.x + mat[6] * point.y + mat[10] * point.z + mat[14];
	float d = mat[3] * point.x + mat[7] * point.y + mat[11] * point.z + mat[15];

	ret.x /= d;
	ret.y /= d;
	//ret.z /= d;

	ret.x = (1.0 + ret.x) * OGLESYSTEMS::getRenderer()->GetWidth() * 0.5;
	ret.y = (1.0 - ret.y) * OGLESYSTEMS::getRenderer()->GetHeight() * 0.5;

	return ret;

}

void CircleColider::OnAttach(GameObject & _go)
{
	go = &_go;
};

CircleColider::CircleColider(const Vector3f & _position, const float & _radius)
	:position(_position)
	,radius(_radius)
{
	num_segments = 2 * 3.1415926f * _radius * 0.08f;

	//LOG_DEBUG("..................CircleColider constructor radius %f", radius);
}

bool CircleColider::IsPointed(const glm::vec2& mousePos, glm::vec2& coliderRelativePos)
{
	if(!go->IsActive())
		return false;


	return false;
}

void CircleColider::Render()
{
	if(!go->IsActive())
		return;
	//LOG_DEBUG("position:(%.3f : %.3f", position.x, position.y);

	Shader::ResetShaderProgram();

	glColor3f( 1.0f, 1.0f, 1.0f);

	glBegin(GL_LINE_LOOP);
	
    for(int ii = 0; ii < num_segments; ii++)
    {
        float theta = 2.0f * 3.1415926f * float(ii) / float(num_segments);//get the current angle

        float x = radius * cosf(theta);//calculate the x component
        float y = radius * sinf(theta);//calculate the y component

        glVertex2f(x + position.x, y + position.y);//output vertex

    }
    glEnd();
}


void BoxColider::OnAttach(GameObject & _go)
{
	go = &_go;
};

BoxColider::BoxColider(const Vector2f & _boxDim, const Vector2f & _boxOffset)
{
	boxDims = _boxDim;
	boxOffset = _boxOffset;
}


glm::vec2 vectorise(const glm::vec4& t )
{
	glm::vec2 ret;

	ret.x = t.x;
	ret.y = t.y;

	return ret;
}
glm::vec4 vectorise(const glm::vec2& t )
{
	glm::vec4 ret = glm::vec4(1.0f);

	ret.x = t.x;
	ret.y = t.y;

	return ret;
}

glm::vec4 vectorise(const glm::vec3& t )
{
	glm::vec4 ret = glm::vec4(1.0f);

	ret.x = t.x;
	ret.y = t.y;
	ret.z = t.z;

	return ret;
}

float BoxColider::DistancePoint2Line(const Vector2f& _straight, const Vector2f& p)
{
	Vector2f origin = vectorise(*go->GetTransformation().GetModelViewMatrix() * vectorise(boxOffset));
	Vector2f straight = vectorise(*go->GetTransformation().GetModelViewMatrix() * vectorise(_straight));

	float A = straight.y - origin.y;
	float B = origin.x - straight.x;
	float C = origin.x * (origin.y - straight.y) - origin.y * (origin.x - straight.x);

	float up = (A * p.x - B * p.y + C);
	float down = sqrt(A*A + B*B);


	//LOG_DEBUG("origin.x:%.3f y:%.3f", origin.x, origin.y);
	//LOG_DEBUG("straight.x:%.3f y:%.3f", straight.x, straight.y);

	return up / down;
}

bool BoxColider::IsPointed(const glm::vec2& mousePos, glm::vec2& coliderRelativePos)
{
	if(!go->IsActive())
		return false;

	float dX = DistancePoint2Line( glm::vec2(0.0f, -boxDims.y), mousePos);
	float dY = DistancePoint2Line( glm::vec2(boxDims.x, 0.0f), mousePos);

	coliderRelativePos.x = dX / boxDims.x;
	coliderRelativePos.y = dY / boxDims.y;


	//LOG_DEBUG("dX:%.3f dY:%.3f", dX, dY);
	//LOG_DEBUG("mousePos.x:%.3f y:%.3f", mousePos.x, mousePos.y);
	//LOG_DEBUG("coliderRelativePos.x:%.3f y:%.3f", coliderRelativePos.x, coliderRelativePos.y);


	if( dX < 0.0f || dY < 0.0f)
		return false;

	if( dX > boxDims.x || dY > boxDims.y)
		return false;

	return true;
}

void BoxColider::Render()
{
	if(!go->IsActive())
		return;

	Shader::ResetShaderProgram();

	glColor3f( 1.0f, 1.0f, 1.0f);

	glBegin(GL_LINE_LOOP);

    glVertex2f(boxOffset.x, boxDims.y+boxOffset.y);
	glVertex2f(boxDims.x+boxOffset.x, boxDims.y+boxOffset.y);
    glVertex2f(boxDims.x+boxOffset.x, boxOffset.y);
    glVertex2f(boxOffset.x, boxOffset.y);
    
    
    glEnd();

}
