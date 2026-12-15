#include "per_corner_normals.h"
#include "triangle_area_normal.h"
// Hint:
#include "vertex_triangle_adjacency.h"
#include <iostream>

void per_corner_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const double corner_threshold,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(F.rows()*3,3);
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:

	//V #V by 3 list of vertex positions 
	Eigen::MatrixXd FN; //Face Normals 
	FN.resize(F.rows(), 3); //x,y,z
	for (int f = 0; f < F.rows(); f++){ //loop through traingle
		FN.row(f) = triangle_area_normal(V.row(F(f,0)), V.row(F(f,1)), V.row(F(f,2)));
	} //get face of 0,1,2 then calculate normal 

		
	//F #F by 3 list of mesh triangle indices into V 
	std::vector<std::vector<int>> VA;
	vertex_triangle_adjacency(F, V.rows(), VA);

	
	//Corner_Threshold thershold in degress on sharp angles 
	double m = cos(corner_threshold * M_PI / 180.0);


	//Loop Through triangle 
	for (int r = 0; r < F.rows(); r++){

		Eigen::Vector3d current = FN.row(r).transpose().normalized();

		for (int c = 0; c < 3; c++){
			Eigen::Vector3d ns(0,0,0);

			for(int i = 0; i < VA[F(r,c)].size(); i++){//Loop through neighbhor 
				Eigen::Vector3d n = FN.row(VA[F(r,c)][i]).transpose().normalized();

				if(current.dot(n) >= m){ //dot product 
					ns = ns + FN.row(VA[F(r,c)][i]).transpose();
				}
			}
			
			//N #F*3 by 3 list of mesh vertex 3d normals, where the normal for corner F(i,j) is at N.row(i*3+j)
			N.row(r * 3 + c) = ns.normalized().transpose();	
		}
	}
	//Comments
	//https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-shading//shading-normals.html
	//Used this to learn about traingel meshes: https://cseweb.ucsd.edu/classes/wi18/cse167-a/lec8.pdf


  ////////////////////////////////////////////////////////////////////////////
}
