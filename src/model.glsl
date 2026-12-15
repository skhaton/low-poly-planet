// Construct the model transformation matrix. The moon should orbit around the
// origin. The other object should stay still.
//
// Inputs:
//   is_moon  whether we're considering the moon
//   time  seconds on animation clock
// Returns affine model transformation as 4x4 matrix
//
// expects: identity, rotate_about_y, translate, PI
mat4 model(bool is_moon, float time)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
  // If is_moon is true, then shrink the model by 70%, shift away
  // from the origin by 2 units and rotate around the origin at a frequency of 1 revolution per 4 seconds.

	//Translate: creates a translation matrix
	//Rotate: creates a rotation matrix, specified in either degrees or radians
	//Scale: create a scale matrix

	if(is_moon){
		return rotate_about_y(2.0 * M_PI * time / 4.0) * translate(vec3(2.0, 0.0, 0.0)) * uniform_scale(0.3);
	}

  return identity();
  /////////////////////////////////////////////////////////////////////////////
}
