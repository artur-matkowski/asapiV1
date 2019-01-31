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
			1, 2, 0,
			0, 2, 3,
			
			5, 6, 4,
			4, 6, 7, 
			
			1, 4, 0, 
			1, 4, 5,

			3, 6, 2, 
			3, 6, 7,

			3, 4, 0, 
			3, 4, 7,

			2, 5, 1,
			2, 5, 6
		};

		*Triangles = new int[36];

		memcpy(*Triangles, tmp, sizeof(int)*36);

		*TrianglesCount = 36;
	} 
	{
		Vector3f tmp[] = 
		{
			Vector3f(0.0f, 0.0f, 1.0f),			// 0
			Vector3f(0.0f, 0.0f, -1.0f),		// 1
			Vector3f(0.0f, 1.0f, 0.0f),			// 2
			Vector3f(0.0f, -1.0f, 0.0f),		// 3
			Vector3f(1.0f, 0.0f, 0.0f),			// 4
			Vector3f(-1.0f, 0.0f, 0.0f),		// 5
		};

		*Normals = new Vector3f[6];

		memcpy(*Normals, tmp, sizeof(Vector3f)*6);

		*NormalsCount = 6;
	}
	{
		int tmp[] = 
		{
			4, 4, 4,
			4, 4, 4,
			
			5, 5, 5,
			5, 5, 5,
			
			2, 2, 2,
			2, 2, 2,

			3, 3, 3,
			3, 3, 3,

			0, 0, 0,
			0, 0, 0,

			1, 1, 1,
			1, 1, 1
		};

		*TriangleNormals = new int[36];

		memcpy(*TriangleNormals, tmp, sizeof(int)*36);
	} 
	return true;
}




bool TrapezoidBuilder::Build()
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
	return true;
}


FlatMesh::FlatMesh(float width, float height)
{
	_stopX = width;
	_stopY = height;
	_startX = 0.0;
	_startY = 0.0;

	_UVstartX = 0.0;
	_UVstartY = 0.0;

	_UVstopX = 1.0;
	_UVstopY = 1.0;
}

FlatMesh::FlatMesh(float startX, float startY, float stopX, float stopY)
{
	_stopX = stopX;
	_stopY = stopY;
	_startX = startX;
	_startY = startY;

	_UVstartX = 0.0;
	_UVstartY = 0.0;

	_UVstopX = 1.0;
	_UVstopY = 1.0;
}

void FlatMesh::OverrideUvTange(float UVstartX, float UVstartY, float UVstopX, float UVstopY)
{
	_UVstartX = UVstartX;
	_UVstartY = UVstartY;

	_UVstopX = UVstopX;
	_UVstopY = UVstopY;
}

bool FlatMesh::Build()
{
	{
		Vector3f tmp[] = 
		{
			Vector3f(_startX, _startY, 0.0),		// 0
			Vector3f(_stopX, _startY, 0.0),		// 1
			Vector3f(_stopX, _stopY, 0.0),	// 2
			Vector3f(_startX, _stopY, 0.0),	// 3
		};

		*Vertecies = new Vector3f[4];

		memcpy(*Vertecies, tmp, sizeof(Vector3f)*4);

		*VerteciesCount = 4;
	}
	{
		int tmp[] = 
		{
			0, 1, 2,
			0, 2, 3
		};

		*Triangles = new int[6];

		memcpy(*Triangles, tmp, sizeof(int)*6);

		*TrianglesCount = 6;
	} 
	{
		Vector2f tmp[] = 
		{
			Vector2f(_UVstartX, _UVstopY),		// 0
			Vector2f(_UVstopX, _UVstopY),		// 1
			Vector2f(_UVstopX, _UVstartY),		// 2
			Vector2f(_UVstartX, _UVstartY),		// 3
		};
		
		*UVs = new Vector2f[4];

		memcpy(*UVs, tmp, sizeof(Vector2f)*4);

		*UVsCount = 4;
	}
	return true;
}

void SphereBuilder::SplitTriangle(int a, int b, int c)
{
	int newA = newVertecies->size();
	int newB = newA + 1;
	int newC = newB + 1;
	int newAB = newC + 1;
	int newCB = newAB + 1;
	int newCA = newCB + 1;


	newVertecies->push_back( (*otherNewVertecies)[a] );
	newVertecies->push_back( (*otherNewVertecies)[b] );
	newVertecies->push_back( (*otherNewVertecies)[c] );

	newVertecies->push_back( ((*otherNewVertecies)[a] + (*otherNewVertecies)[b]) * 0.5f);
	newVertecies->push_back( ((*otherNewVertecies)[c] + (*otherNewVertecies)[b]) * 0.5f);
	newVertecies->push_back( ((*otherNewVertecies)[c] + (*otherNewVertecies)[a]) * 0.5f);


	newTriangles->push_back( newA );
	newTriangles->push_back( newAB );
	newTriangles->push_back( newCA );

	newTriangles->push_back( newB );
	newTriangles->push_back( newCB );
	newTriangles->push_back( newAB );

	newTriangles->push_back( newC );
	newTriangles->push_back( newCA );
	newTriangles->push_back( newCB );

	newTriangles->push_back( newCA );
	newTriangles->push_back( newCB );
	newTriangles->push_back( newAB );

}

void SphereBuilder::DevideMesh()
{
	otherNewVertecies = new std::vector<Vector3f>(*Vertecies, *Vertecies + *VerteciesCount);
	otherNewTriangles = new std::vector<int>(*Triangles, *Triangles + *TrianglesCount);

	newVertecies = new std::vector<Vector3f>();
	newTriangles = new std::vector<int>();

	for(int r=0; r<subdivisions; ++r)
	{
		for(int i=0; i<otherNewTriangles->size(); i+=3)
		{
			SplitTriangle(
				(*otherNewTriangles)[i],
				(*otherNewTriangles)[i+1],
				(*otherNewTriangles)[i+2]);
		}
		void* tmp = otherNewVertecies;
		otherNewVertecies = newVertecies;
		newVertecies = (std::vector<Vector3f> *)tmp;

		tmp = otherNewTriangles;
		otherNewTriangles = newTriangles;
		newTriangles = (std::vector<int> *)tmp;
	}

	delete *Vertecies;
	delete *Triangles;

	*VerteciesCount = otherNewVertecies->size();
	*TrianglesCount = otherNewTriangles->size();

	*Vertecies = new Vector3f[*VerteciesCount];
	*Triangles = new int[*TrianglesCount];

	for(int i=0; i<*VerteciesCount; ++i)
	{
		(*Vertecies)[i] = (*otherNewVertecies)[i];
	}
	for(int i=0; i<*TrianglesCount; ++i)
	{
		(*Triangles)[i] = (*otherNewTriangles)[i];
	}

	delete otherNewVertecies;
	delete otherNewTriangles;

	delete newVertecies;
	delete newTriangles;
}

SphereBuilder::SphereBuilder(float radius, int subdivisions)
{
	this->radius = radius;
	this->subdivisions = subdivisions;
}

bool SphereBuilder::Build()
{
	TrapezoidBuilder::Build();

	DevideMesh();

	for(int i=0; i<*VerteciesCount; ++i)
	{
		(*Vertecies)[i] = glm::normalize((*Vertecies)[i]) * radius;
	}

	return true;
}