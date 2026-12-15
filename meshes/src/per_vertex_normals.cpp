#include "per_vertex_normals.h"
#include "triangle_area_normal.h"

void per_vertex_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(V.rows(),3); //X, Y, & Z
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
	
	for (int i = 0; i < F.rows(); i++)
        {
                Eigen::RowVector3d first_v = V.row(F(i,0)); //1st vertex of face i
                Eigen::RowVector3d second_v = V.row(F(i,1)); //Vertex 2
                Eigen::RowVector3d third_v = V.row(F(i,2)); //Vertex 3 

                Eigen::RowVector3d n = triangle_area_normal(first_v, second_v, third_v); //Calculate the normal of the traongle using the 3 vertex from the faces


		//"Rather than computing or storing a normal for each face, a normal at each vertex of the mesh is stored 

		for(int k = 0; k < 3; k++){
			N.row(F(i,k)) = N.row(F(i,k)) + n;
		}
	}
	
	//Normalize to 1 length 
	for (int j = 0; j < N.rows(); j++){
		double len = N.row(j).norm();
		if(len > 0){
			N.row(j) = N.row(j) / len;
		}
	}


	//Comments 
	//Used this link to learn about normal: https://www.scratchapixel.com/lessons/3d-basic-rendering/introduction-to-shading//shading-normals.html

  ////////////////////////////////////////////////////////////////////////////
}
