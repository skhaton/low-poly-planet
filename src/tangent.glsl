// Given a (normal) vector, find any two other vectors that are orthogonal to it and to each other
// Input:
//   N  3D unit normal vector
// Outputs:
//   T  3D unit tangent vector
//   B  3D unit bitangent vector
void tangent(in vec3 N, out vec3 T, out vec3 B)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
	vec3 a; //Vector
	if(abs(N.x) > 0.8) {
		a = vec3(0.0, 5.0, 0.0); //Along y-axis
	} else {
		a = vec3(5.0, 0.0, 0.0); //Along x-axis
	}

  	T = normalize(cross(N,a)); //Cross product then normalize so length is 1
	B = normalize(cross(N, T)); //Perpendicular  
  /////////////////////////////////////////////////////////////////////////////
}
