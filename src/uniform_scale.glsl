// Inputs:
//   s  amount to scale in all directions
// Return a 4x4 matrix that scales and input 3D position/vector by s in all 3
// directions.
mat4 uniform_scale(float s)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
  //Scale: This transform can change length and possibly direction 
	return mat4(
  		s,0,0,0,
  		0,s,0,0,
  		0,0,s,0,
  		0,0,0,1);
	//Comments
	//Used “Fundamental of Computer Graphics” page 128 section 7.1.1
  /////////////////////////////////////////////////////////////////////////////
}

