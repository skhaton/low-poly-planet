// Add (hard code) an orbiting (point or directional) light to the scene. Light
// the scene using the Blinn-Phong Lighting Model.
//
// Uniforms:
uniform mat4 view;
uniform mat4 proj;
uniform float animation_seconds;
uniform bool is_moon;
// Inputs:
in vec3 sphere_fs_in;
in vec3 normal_fs_in;
in vec4 pos_fs_in; 
in vec4 view_pos_fs_in; 
// Outputs:
out vec3 color;
// expects: PI, blinn_phong
void main()
{
   /////////////////////////////////////////////////////////////////////////////
  // Replace with your code 

	//Orbiting Light 
	float theta = animation_seconds * M_PI / 2.0; //theta = wt to find the angle 
	vec3 orbit = vec3(cos(theta), 0.5, sin(theta)); //x = rcos(t) & z = rsin(t)
	
	//Normal:Surface Normal that is pointing straight out of the surface
	vec3 n = normalize(normal_fs_in); //normal = normalMatrix * vec4(in_Normal, 0.0)
	
	//Light: direction from surface to light
	//"The light direction l is computed from the light source position or direction as part of shading
	vec3 l = normalize((view * vec4(orbit, 0.0)).xyz);
	
	//View:"The viewing direction v is simply opposite the direction of teh viewing ray
	vec3 v = normalize(-view_pos_fs_in.xyz); //vec3 v = normalize(-pos.xyz) 

	//Color 
	vec3 moon_color;
	if(is_moon){
		moon_color = vec3(0.5, 0.5, 0.5); //Gray
	}else{
		moon_color = vec3(0.0, 0.0, 1.0); //Blue
	}
	
	color = blinn_phong(moon_color * moon_color, moon_color, vec3(1.0), 500.0, n, v, l); // I = Iambient + Idiffuse + Ispecular

	//Comments
	//Learned about parametric equation of a circle using this link: https://www.mathopenref.com/coordparamcircle.html
	//Used "Fundamentals of Computer Graphics" pg 92
  /////////////////////////////////////////////////////////////////////////////


}
