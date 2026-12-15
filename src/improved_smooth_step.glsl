// Filter an input value to perform an even smoother step. This function should
// be a quintic polynomial with improved_smooth_step(0) = 0,
// improved_smooth_step(1) = 1, and zero first _and_ second derivatives at f=0
// and f=1. "Improving Noise" [Perlin 2002].
//
// Inputs:
//   f  input value
// Returns filtered output value
float improved_smooth_step( float f)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
	return 6.0*f*f*f*f*f - 15.0*f*f*f*f + 10.0*f*f*f;
  /////////////////////////////////////////////////////////////////////////////
}
vec3 improved_smooth_step( vec3 f)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
	return 6.0*f*f*f*f*f - 15.0*f*f*f*f + 10.0*f*f*f;

	//Comments: Learned about Smoothstep using this link: https://en.wikipedia.org/wiki/Smoothstep
  /////////////////////////////////////////////////////////////////////////////
}
