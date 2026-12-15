// Given a 3d position as a seed, compute an even smoother procedural noise
// value. "Improving Noise" [Perlin 2002].
//
// Inputs:
//   st  3D seed
// Values between  -½ and ½ ?
//
// expects: random_direction, improved_smooth_step
float improved_perlin_noise( vec3 st) 
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 

	vec3 i = floor(st);

        float tx = st.x - floor(st.x);
        float ty = st.y - floor(st.y);
        float tz = st.z - floor(st.z);

        float u = improved_smooth_step(tx);
        float v = improved_smooth_step(ty);
        float w = improved_smooth_step(tz);

        float x0 = tx, x1 = tx - 1.0;
        float y0 = ty, y1 = ty - 1.0;
        float z0 = tz, z1 = tz - 1.0;

        vec3 p000 = vec3(x0, y0, z0);
        vec3 p100 = vec3(x1, y0, z0);
        vec3 p010 = vec3(x0, y1, z0);
        vec3 p110 = vec3(x1, y1, z0);

        vec3 p001 = vec3(x0, y0, z1);
        vec3 p101 = vec3(x1, y0, z1);
        vec3 p011 = vec3(x0, y1, z1);
        vec3 p111 = vec3(x1, y1, z1);

        float a = mix(dot(random_direction(i + vec3(0,0,0)), p000), dot(random_direction(i + vec3(1,0,0)), p100), u);
        float b = mix(dot(random_direction(i + vec3(0,1,0)), p010), dot(random_direction(i + vec3(1,1,0)), p110), u);
        float c = mix(dot(random_direction(i + vec3(0,0,1)), p001), dot(random_direction(i + vec3(1,0,1)), p101), u);
        float d = mix(dot(random_direction(i + vec3(0,1,1)), p011), dot(random_direction(i + vec3(1,1,1)), p111), u);

        float e = mix(a, b, v);
        float f = mix(c, d, v);

        return mix(e, f, w);

	//Comments 
	//Used this link to learn about Perlin Noise: https://www.scratchapixel.com/lessons/procedural-generation-virtual-worlds/perlin-noise-part-2//perlin-noise.html
  /////////////////////////////////////////////////////////////////////////////
}

