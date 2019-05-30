uniform mat4 model_view_matrix;
uniform mat4 projection_marix;

void main()
{
	gl_TexCoord[0] = gl_MultiTexCoord0;

	//vec4 view_space_vertex = model_view_matrix * gl_Vertex;
   	//gl_Position = projection_matrix * view_space_vertex;
	//gl_Position = ftransform();
	//gl_Position = gl_Vertex;
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
} 