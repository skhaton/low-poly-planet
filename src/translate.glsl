// Inputs:
//   t  3D vector by which to translate
// Return a 4x4 matrix that translates and 3D point by the given 3D vector
mat4 translate(vec3 t)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
  //"We can index the coordinates of a vector (vec3 a) using a.r, a.g, a.b or a.x, a.y, a.z"
	return mat4(
  		1,0,0,0,
  		0,1,0,0,
  		0,0,1,0,
  		t.x,t.y,t.z,1);
  /////////////////////////////////////////////////////////////////////////////
}

