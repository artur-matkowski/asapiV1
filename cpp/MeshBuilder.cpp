#include "MeshBuilder.hpp"


bool BoxBuilder::Build()
{
	{
		Vector3f tmp[] = 
		{
			Vector3f(0.5f, 0.5f, 0.5f),		// 0
			Vector3f(0.5f, 0.5f, -0.5f),	// 1
			Vector3f(0.5f, -0.5f, -0.5f),	// 2
			Vector3f(0.5f, -0.5f, 0.5f),	// 3

			Vector3f(-0.5f, 0.5f, 0.5f),	// 4
			Vector3f(-0.5f, 0.5f, -0.5f),	// 5
			Vector3f(-0.5f, -0.5f, -0.5f),	// 6
			Vector3f(-0.5f, -0.5f, 0.5f)	// 7
		};

		*Vertecies = new Vector3f[8];

		memcpy(*Vertecies, tmp, sizeof(Vector3f)*8);

		*VerteciesCount = 8;
	}
	{
		int tmp[] = 
		{
			0, 1, 2,
			1, 2, 3,
			
			4, 5, 6,
			5, 6, 7,
			
			0, 1, 4, 
			1, 4, 5,

			2, 3, 6,
			3, 6, 7,

			0, 3, 4,
			3, 4, 7,

			1, 2, 5,
			2, 5, 6
		};

		*Triangles = new int[36];

		memcpy(*Triangles, tmp, sizeof(int)*36);

		*TrianglesCount = 36;
	} 
}




bool SphereBuilder::Build()
{
	{
		Vector3f tmp[] = 
		{
			Vector3f(0.5f, 0.0f, 0.5f),		// 0
			Vector3f(0.5f, 0.0f, -0.5f),	// 1
			Vector3f(-0.5f, 0.0f, -0.5f),	// 2
			Vector3f(-0.5f, 0.0f, 0.5f),	// 3

			Vector3f(0.0f, 0.71f, 0.0f),	// 4
			Vector3f(0.0f, -0.71f, 0.0f),	// 5
		};

		*Vertecies = new Vector3f[6];

		memcpy(*Vertecies, tmp, sizeof(Vector3f)*6);

		*VerteciesCount = 6;
	}
	{
		int tmp[] = 
		{
			0, 1, 4,
			1, 2, 4,
			
			2, 3, 4,
			3, 0, 4,


			0, 1, 5,
			1, 2, 5,
			
			2, 3, 5,
			3, 0, 5,
			
		};

		*Triangles = new int[24];

		memcpy(*Triangles, tmp, sizeof(int)*24);

		*TrianglesCount = 24;
	} 
}