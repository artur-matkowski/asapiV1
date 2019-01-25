#include "Colider.hpp"

void Colider::Init(GameObject & _go)
{
	go = &_go;
	LOG_DEBUG("><><><><> initializint CircleColider", 0);
};

void CircleColider::Init(GameObject & _go)
{
	go = &_go;
	LOG_DEBUG("><><><><> initializint CircleColider", 0);
};


Vector2f Colider::World2ScreenSpace(const Vector3f & point)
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

	ret.x = (1.0 + ret.x) * 512.0;
	ret.y = (1.0 - ret.y) * 300.0;

	return ret;

}

CircleColider::CircleColider(const Vector3f & _position, const float & _radius)
	:position(_position)
	,radius(_radius)
{
	num_segments = 2 * 3.1415926f * _radius * 0.08f;

	LOG_DEBUG("..................CircleColider constructor radius %f", radius);
}

bool CircleColider::IsPointed(float mouseX, float mouseY)
{
	glPushMatrix();

	go->glRecursiveTransform();

	Vector2f mouse = Vector2f(mouseX, mouseY);
	Vector2f point = World2ScreenSpace(position);

	glPopMatrix(); 

	Vector2f diff = point - mouse;

	float length = sqrt(diff.x * diff.x + diff.y * diff.y);

	//LOG_DEBUG("TESTING HIT mouse: %f/%f   position: %f/%f", mouse.x, mouse.y, point.x, point.y);
	//LOG_DEBUG("TESTING HIT diff: %f/%f   length: %f", diff.x, diff.y, length);
	//LOG_DEBUG("TESTING HIT radius %f", radius);


	return length < radius;
}

void CircleColider::Render()
{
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
