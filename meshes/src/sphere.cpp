#include "sphere.h"
#include <iostream>
#include <cmath>

void sphere(
  const int num_faces_u,
  const int num_faces_v,
  Eigen::MatrixXd & V,
  Eigen::MatrixXi & F,
  Eigen::MatrixXd & UV,
  Eigen::MatrixXi & UF,
  Eigen::MatrixXd & NV,
  Eigen::MatrixXi & NF)
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:

	//Sphere grid has a column (goes around) & rows (goes top to bottom)

	const int cols = num_faces_u + 1; //3 points has 2 faces, so faces + 1 gives 3
	const int rows = num_faces_v + 1; //Going up and down 

	V.resize(cols * rows, 3); //3D (x,y,z)
	UV.resize(cols * rows, 2); //2
	NV.resize(cols * rows, 3); //Normal of x,y,z

	//Need a loop that goes through columns and rows 
	for (int r = 0; r < rows; r++){ //moves up and down
		for (int c = 0; c < cols; c++){ //goes around  
			
			double u = (double) c / num_faces_u; //How far around the sphere 
			double v = (double) r / num_faces_v; //Hoar far from top to bottom 

		
		//Ф(x, y, z) = ([pi + atan2(y, x)|/ 2pi, [pi — acos (z/||x||)]/т) (Pg 261, section 11.2)
        
	        //Comments: chttps://danielsieger.com/blog/2021/03/27/generating-spheres.html
        	//auto x = std::sin(phi) * std::cos(theta);
        	//auto y = std::cos(phi)
        	//auto z = std::sin(phi) * std::sin(theta);

			double theta = 2 * M_PI * u;
			double phi = -M_PI / 2 + M_PI * v;

			double x = std::cos(phi) * std::cos(theta);
			double y = std::sin(phi);
			double z = -std::cos(phi) * std::sin(theta);


			V.row(r * cols + c) << x, y, z; 
			UV.row(r * cols + c) << u, v;
			NV.row(r * cols + c) << x, y, z; //Normal
		}
	}
		
	F.resize(num_faces_u * num_faces_v, 4);
	
	for (int r = 0; r < num_faces_v; r++){
		for(int c = 0; c < num_faces_u; c++){
			int i = r * cols + c;
		
			F.row(r * num_faces_u + c) << i, i + 1, i + cols + 1, i + cols;
		}
	}

	UF = F;
	NF = F;

	//https://danielsieger.com/blog/2021/03/27/generating-spheres.html
  ////////////////////////////////////////////////////////////////////////////
}
