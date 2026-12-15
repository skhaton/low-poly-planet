#include "per_face_normals.h"
#include "triangle_area_normal.h"

void per_face_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  Eigen::MatrixXd & N)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code:
	
	N = Eigen::MatrixXd::Zero(F.rows(),3);

	for (int f = 0; f < F.rows(); f++) //loop through the faces 
	{
		Eigen::RowVector3d a = V.row(F(f,0)); //Vecrtex 1
		Eigen::RowVector3d b = V.row(F(f,1)); //Vertex 2
		Eigen::RowVector3d c = V.row(F(f,2)); //Vertex 3 

		Eigen::RowVector3d n = triangle_area_normal(a, b, c);

		//normalize length make it 1 
		double l = n.norm();
		if(l > 0){
			n = n / l;
		}
		N.row(f) = n;

	}
	//Comments 
	//Used this link to learn about mesh normals: https://adamsturge.github.io/Engine-Blog/mydoc_mesh_normals.html


  ////////////////////////////////////////////////////////////////////////////
}
