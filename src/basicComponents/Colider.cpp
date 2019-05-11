#include "Colider.hpp"
#include "OGLE.hpp"
#include <math.h> 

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

bool CircleColider::IsPointed(float mouseX, float mouseY)
{
	if(!go->IsActive())
		return false;

	glPushMatrix();

	go->glRecursiveTransform();

	Vector2f mouse = Vector2f(mouseX, mouseY);
	Vector2f point = World2ScreenSpace(position);
	//LOG_DEBUG("point:%.3f : %.3f", point.x, point.y);

	glPopMatrix(); 

	Vector2f diff = point - mouse;

	float length = sqrt(diff.x * diff.x + diff.y * diff.y);

	//LOG_DEBUG("TESTING HIT mouse: %f/%f   position: %f/%f", mouse.x, mouse.y, position.x, position.y);
	//LOG_DEBUG("TESTING HIT diff: %f/%f   length: %f", diff.x, diff.y, length);
	//LOG_DEBUG("TESTING HIT radius %f", radius);


	return length < radius;
}

void CircleColider::Render()
{
	if(!go->IsActive())
		return;
	//LOG_DEBUG("position:(%.3f : %.3f", position.x, position.y);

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

Vector2f CircleColider::GetCursorRelativeInsidePosition(float mouseX, float mouseY)
{
	return Vector2f(nan(""), nan(""));
}


void BoxColider::OnAttach(GameObject & _go)
{
	go = &_go;
};

BoxColider::BoxColider(const Vector3f & _boxOrigin, const Vector3f & _boxEnd, const float & _boxWidth)
{
	boxOrigin = _boxOrigin;
	boxEnd = _boxEnd;
	boxWidth = _boxWidth;
}

double DistancePoint2Line(Vector2f p0, Vector2f p1, Vector2f point)
{
	double a = (p0.y - p1.y) / (p0.x - p1.x);
	double b = p0.y - a*p0.x;

	double a1 = -1.0/a;
	double b1 = point.y - a1 * point.x;

	double x3 = (b - b1) / (a1 - a);
	double y3 = a*x3 + b;

	return sqrt((point.y-y3)*(point.y-y3) + (point.x-x3)*(point.x-x3));
}

bool BoxColider::IsPointed(float mouseX, float mouseY)
{
	if(!go->IsActive())
		return false;

	glPushMatrix();

	go->glRecursiveTransform();

	Vector2f p0 = World2ScreenSpace(boxOrigin);
	Vector2f p1 = World2ScreenSpace(boxEnd);

	glPopMatrix(); 

	Vector2f diff = p0 - p1;

	bool verticlyInside = false;
	bool horizontalyInside = false;

	if(diff.y == 0)
	{
		verticlyInside = boxWidth > abs(p0.y - mouseY);
		horizontalyInside = mouseX > p0.x && mouseX < p1.x;
	}
	else
	{
		double a = (p0.y - p1.y) / (p0.x - p1.x);
		double b = p0.y - a*p0.x;

		double a1 = -1.0/a;
		double b1 = mouseY - a1 * mouseX;

		double x3 = (b - b1) / (a1 - a);
		double y3 = a*x3 + b;

		double d = sqrt((mouseY-y3)*(mouseY-y3) + (mouseX-x3)*(mouseX-x3));

		double d0 = sqrt((p0.y-y3)*(p0.y-y3) + (p0.x-x3)*(p0.x-x3));
		double d1 = sqrt((p1.y-y3)*(p1.y-y3) + (p1.x-x3)*(p1.x-x3));
		double dp01 = sqrt((p1.y-p0.y)*(p1.y-p0.y) + (p1.x-p0.x)*(p1.x-p0.x));

		verticlyInside = d < boxWidth;
		horizontalyInside = d0 < dp01 && dp01 > d1;
		//LOG_DEBUG("d0:%.3f d1:%.3f", d0, d1);
	}


	//LOG_DEBUG("p0.x:%.3f y:%.3f", p0.x, p0.y);
	//LOG_DEBUG("boxOrigin.x:%.3f y:%.3f", boxOrigin.x, boxOrigin.y);

	return verticlyInside && horizontalyInside;
}

void BoxColider::Render()
{
	if(!go->IsActive())
		return;

	Vector2f p0 = Vector2f(boxOrigin.x, boxOrigin.y);
	Vector2f p1 = Vector2f(boxEnd.x, boxEnd.y);

	Vector2f diff = p0 - p1;

	Vector2f c1;
	Vector2f c2;
	Vector2f c3;
	Vector2f c4;


	if(diff.y == 0)
	{
		c2 = c1 = p0;
		c3 = c4 = p1;

		c3.y = c1.y += boxWidth;
		c4.y = c2.y -= boxWidth;
	}
	else
	{

		double a = (p0.y - p1.y) / (p0.x - p1.x);
		double b = p1.y - a * p1.x;
		double r = boxWidth;

		//////////////////////////

		double b1 = p0.y + 1/a*p0.x;
		double a1 = - 1/a;


		//////////////////////////
		double _a = 1.0 + a1*a1;
		double _b = -2*p0.x + 2*a1*b1 - 2*a1*p0.y;
		double _c = p0.x*p0.x + b1*b1 - 2*b1*p0.y + p0.y*p0.y - r*r;


		double sqrtDelta = sqrt(_b*_b - 4*_a*_c);

		double x1 = (-_b + sqrtDelta) / (2*_a);
		double x2 = (-_b - sqrtDelta) / (2*_a);

		double y1 = a1 * x1 + b1;
		double y2 = a1 * x2 + b1;

		c1 = Vector2f(x1,y1);
		c2 = Vector2f(x2,y2);
		c3 = c1 - diff;
		c4 = c2 - diff;
/*
		LOG_DEBUG("boxOrigin:(%.3f : %.3f : %.3f", boxOrigin.x, boxOrigin.y, boxOrigin.z);
		LOG_DEBUG("boxEnd:(%.3f : %.3f : %.3f", boxEnd.x, boxEnd.y, boxEnd.z);

		LOG_DEBUG("p0:(%.3f : %.3f", p0.x, p0.y);
		LOG_DEBUG("p1:(%.3f : %.3f", p1.x, p1.y);
		LOG_DEBUG("diff:(%.3f : %.3f", diff.x, diff.y);
		
		LOG_DEBUG("a:%f  b:%f  r:%f  sqrtDelta:%f", a, b, r, sqrtDelta);
		LOG_DEBUG("_a:%f _b:%f _c:%f", _a, _b, _c);
		*/
	}
/*
	LOG_DEBUG("c1: %f/%f", c1.x, c1.y);
	LOG_DEBUG("c2: %f/%f", c2.x, c2.y);
	LOG_DEBUG("c3: %f/%f", c3.x, c3.y);
	LOG_DEBUG("c4: %f/%f", c4.x, c4.y);
*/
	glBegin(GL_LINE_LOOP);

    glVertex2f(c1.x, c1.y);
    glVertex2f(c2.x, c2.y);
    glVertex2f(c4.x, c4.y);
	glVertex2f(c3.x, c3.y);
    
    
    glEnd();

}

Vector2f BoxColider::GetCursorRelativeInsidePosition(float mouseX, float mouseY)
{
	Vector2f ret;

	glPushMatrix();

	go->glRecursiveTransform();

	Vector2f p0 = World2ScreenSpace(boxOrigin);
	Vector2f p1 = World2ScreenSpace(boxEnd);

	glPopMatrix(); 

	Vector2f diff = p0 - p1;

	bool verticlyInside = false;
	bool horizontalyInside = false;

	if(diff.y == 0)
	{
		ret.y = glm::abs(p0.y - mouseY - boxWidth);
		ret.x = mouseX - p0.x;
		//verticlyInside = boxWidth > abs(p0.y - mouseY);
		//horizontalyInside = mouseX > p0.x && mouseX < p1.x;
	}
	else
	{
		double a = (p0.y - p1.y) / (p0.x - p1.x);
		double b = p0.y - a*p0.x;

		double a1 = -1.0/a;
		double b1 = mouseY - a1 * mouseX;

		double x3 = (b - b1) / (a1 - a);
		double y3 = a*x3 + b;

		double d = sqrt((mouseY-y3)*(mouseY-y3) + (mouseX-x3)*(mouseX-x3));

		double d0 = sqrt((p0.y-y3)*(p0.y-y3) + (p0.x-x3)*(p0.x-x3));
		double d1 = sqrt((p1.y-y3)*(p1.y-y3) + (p1.x-x3)*(p1.x-x3));
		double dp01 = sqrt((p1.y-p0.y)*(p1.y-p0.y) + (p1.x-p0.x)*(p1.x-p0.x));

		verticlyInside = d < boxWidth;
		horizontalyInside = d0 < dp01 && dp01 > d1;

		ret.x = (float)nan("");
		ret.y = (float)nan("");
	}


	//LOG_DEBUG("p0.x:%.3f y:%.3f", p0.x, p0.y);
	//LOG_DEBUG("boxOrigin.x:%.3f y:%.3f", boxOrigin.x, boxOrigin.y);

	return ret;

}