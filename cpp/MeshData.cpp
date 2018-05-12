#include "MeshData.hpp"
#include <stdlib.h>     /* srand, rand */
#include <time.h>       /* time */


MeshData::MeshData()
{
	color.r = 1.0 / (rand() % 255) ;
	color.g = 1.0 / (rand() % 255) ;
	color.b = 1.0 / (rand() % 255) ;
}
bool MeshData::init(ObjectInitDataBase* initData)
{
	return true;
}