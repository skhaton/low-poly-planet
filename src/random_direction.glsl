// Generate a pseudorandom unit 3D vector
// 
// Inputs:
//   seed  3D seed
// Returns psuedorandom, unit 3D vector drawn from uniform distribution over
// the unit sphere (assuming random2 is uniform over [0,1]²).
//
// expects: random2.glsl, PI.glsl
vec3 random_direction( vec3 seed)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
  // Unit 3D Vector: Magnitute of 1 
	vec2 r = random2(seed); //Generates two number

	//Longitude/angle
	//2PI = 360 Degree
	float angle = 2.0 * M_PI * r.x; //Multiply random number with 2pi
	
	//Latitude/height
	float h = 1.0 - 2.0 * r.y;

	float radius = pow(1.0 - h*h, 0.5);
	return vec3(radius * cos(angle), radius * sin(angle), h); //a = (cos o sin(theta), sin o sin(theta), cos(theta)

	//Comments
	//Used "Fundamental of Computer Graphics" page 349 & 350	
  /////////////////////////////////////////////////////////////////////////////
}
