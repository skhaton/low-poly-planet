#include "kinematics_jacobian.h"
#include "transformed_tips.h"
#include <iostream>

void kinematics_jacobian(
  const Skeleton & skeleton,
  const Eigen::VectorXi & b,
  Eigen::MatrixXd & J)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code

	double r = 1e-7; //Small number + rotate a bit 
	int num_b = skeleton.size(); //Bone size 

	//Each tip has xyz and rotation has 3 angles 
	J = Eigen::MatrixXd::Zero(b.size()*3, num_b*3); //J matrix with 0's 
	Eigen::VectorXd old_t = transformed_tips(skeleton, b); //Current position

	for (int i = 0; i < num_b; i++){ //Loop through the bone
		//whatever bone is chosen go through its angles  
		for (int k = 0; k < 3; k++){ //Loop through x y, z rotation 
			Skeleton c = skeleton; //Copy of the skeleton 

			double a = c[i].xzx(k) + r; //Testing the bone adding a tiny bit to the current bone 
			//Svae the new bone angle to a 
			c[i].xzx(k) = a; //Store the new angle from a in c 
			Eigen::VectorXd new_t = transformed_tips(c, b); //New bone position 
			J.col(i*3 + k) = (new_t - old_t) / r;

		}

	}

	//Comments 
	//Used this link: https://medium.com/unity3danimation/overview-of-jacobian-ik-a33939639ab2
	//https://en.wikipedia.org/wiki/Jacobian_matrix_and_determinant
  /////////////////////////////////////////////////////////////////////////////
}
