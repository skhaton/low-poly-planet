#include "linear_blend_skinning.h"

void linear_blend_skinning(
  const Eigen::MatrixXd & V, //vertex positions 
  const Skeleton & skeleton, //bones 
  const std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > & T,
  const Eigen::MatrixXd & W,
  Eigen::MatrixXd & U) //output
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code

	//How many vertices are there?
	int v_num = V.rows();
	
	//How many bones?
	int b_num = skeleton.size();

	//New vertices 
	U = Eigen::MatrixXd::Zero(v_num, 3); //Creating empty vertices later we will add 

	//Loop through the vertex
	for (int v = 0; v < v_num; v++){
		Eigen::Vector3d old_v = V.row(v).transpose(); //original vertex
		Eigen::Vector3d r = Eigen::Vector3d::Zero(); //empty position 

		for(int i = 0; i <b_num; i++){ //loop through bone 
			int j = skeleton[i].weight_index; //Get the weight at the index
			if(j < 0) { //If its a negative weight 
				continue;	
			}
			double w = W(v, j);
			r = r + w * (T[i] * old_v); //Multiply the new position with weight 
		}
		
		U.row(v) = r.transpose();

	}

	//Comments 
	//Fundamental of Computer Graphic section 15.3.5 pg 398
	//Linear Blend Skinning README
  /////////////////////////////////////////////////////////////////////////////
}
