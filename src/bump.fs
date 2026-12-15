// Set the pixel color using Blinn-Phong shading (e.g., with constant blue and
// gray material color) with a bumpy texture.
// 
// Uniforms:
uniform mat4 view;
uniform mat4 proj;
uniform float animation_seconds;
uniform bool is_moon;
// Inputs:
//                     linearly interpolated from tessellation evaluation shader
//                     output
in vec3 sphere_fs_in;
in vec3 normal_fs_in;
in vec4 pos_fs_in; 
in vec4 view_pos_fs_in; 
// Outputs:
//               rgb color of this pixel
out vec3 color;
// expects: model, blinn_phong, bump_height, bump_position,
// improved_perlin_noise, tangent


void main()
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 
	vec3 T;
	vec3 B;
	tangent(normalize(sphere_fs_in), T, B);

	float step = 0.0001;
	vec3 pT = bump_position(is_moon, normalize(normalize(sphere_fs_in) + step * T));
	vec3 pB = bump_position(is_moon, normalize(normalize(sphere_fs_in) + step * B));

	vec3 n_obj = normalize(cross(
		(pT - bump_position(is_moon, normalize(sphere_fs_in))) / step, 
		(pB - bump_position(is_moon, normalize(sphere_fs_in))) / step));


	//f(t+Δt)−f(t / Δt

	if(dot(n_obj, normalize(sphere_fs_in)) < 0.0) 
		{n_obj = -n_obj; 
	} 


	vec3 n = normalize((view * vec4(n_obj, 0.0)).xyz);


	//Orbiting Light
        float theta = animation_seconds * M_PI / 2.0; //theta = wt to find the angle
        vec3 orbit = vec3(cos(theta), 0.5, sin(theta)); //x = rcos(t) & z = rsin(t)


        //Light: direction from surface to light
        vec3 light_pos = (view * vec4(orbit, 0.0)).xyz;
        vec3 l = normalize(light_pos);
        vec3 v = normalize(-view_pos_fs_in.xyz); //vec3 v = normalize(-pos.xyz)

	vec3 moon_color;
	if (is_moon){
		moon_color = vec3(0.5, 0.5, 0.5); //Gray
	} else {
		moon_color = vec3(0.0, 0.0, 0.6);
	}

        //I = Iambient + Idiffuse + Ispecular
        color = blinn_phong(moon_color, moon_color, vec3(1.0), 200.0, n, v, l);

	//Comments
	//Learned about bump mapping from this link: https://en.wikipedia.org/wiki/Bump_mapping

  /////////////////////////////////////////////////////////////////////////////
}
