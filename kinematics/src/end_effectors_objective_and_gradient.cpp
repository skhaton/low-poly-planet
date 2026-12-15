#include "end_effectors_objective_and_gradient.h"
#include "transformed_tips.h"
#include "kinematics_jacobian.h"
#include "copy_skeleton_at.h"
#include <iostream>
#include <cassert>

void end_effectors_objective_and_gradient(
  const Skeleton & skeleton,
  const Eigen::VectorXi & b,
  const Eigen::VectorXd & xb0,
  std::function<double(const Eigen::VectorXd &)> & f,
  std::function<Eigen::VectorXd(const Eigen::VectorXd &)> & grad_f,
  std::function<void(Eigen::VectorXd &)> & proj_z)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code

	//Distance between figertip and target
        //f function handle that computes the least-squares objective value given a #bones list of Euler angles
	f = [&](const Eigen::VectorXd & x)->double
  	{
		Skeleton s = copy_skeleton_at(skeleton, x); //Make a copy of the skeleton	
		Eigen::VectorXd t = transformed_tips(s, b); //Find the figer tip of the curr
		return (t - xb0).squaredNorm(); //Distance between curr and target
		//Current tip minus the target 
	};

	//Check direction to rotate
        //grad_f function handle that computes the least sqaures objective gradient given a #bones list of Euler angles
	grad_f = [&](const Eigen::VectorXd & x)->Eigen::VectorXd //Returns a vector 
	{
		Skeleton s = copy_skeleton_at(skeleton, x); //Make a copy 
        	Eigen::VectorXd t = transformed_tips(s, b); //Where is the  curr tip?
		Eigen::MatrixXd J; //Built a matrix J 
		//Call the kinematics_jacobian file and it takes skeleton, bone, and J 
		kinematics_jacobian(s, b, J); ///Used this link to understand kinematics Jacobian: Overview of Jacobian IK: https://medium.com/unity3danimation/overview-of-jacobian-ik-a33939639ab2
		return 2 * J.transpose() * (t - xb0);
  	};

	proj_z = [&](Eigen::VectorXd & x) //Within limit?
	{
		for(int i = 0; i < skeleton.size(); i++){ //Loop through bone in the skeleton  
			for(int j = 0; j < 3; j++){ //Loop through the angle of each bone 
				double a = x(i * 3 + j); //Curr angle and store in x 
				if(a < skeleton[i].xzx_min(j)){ // if angle is less than the min angle  
					a = skeleton[i].xzx_min(j); //if it is then change it to the min 
				} else if (a > skeleton[i].xzx_max(j)){ //Is angle above the max requirement?
					a = skeleton[i].xzx_max(j); //If it is lower to whatever the max is 
				}
				x(i * 3 + j)= a; //Makes chnages so updated angles
			}
		}  
	};
  /////////////////////////////////////////////////////////////////////////////
}
