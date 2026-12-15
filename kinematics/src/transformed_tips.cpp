#include "transformed_tips.h"
#include "forward_kinematics.h"

Eigen::VectorXd transformed_tips(
  const Skeleton & skeleton, 
  const Eigen::VectorXi & b)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code

	std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > T;
	forward_kinematics(skeleton, T);
	
	Eigen::VectorXd tips(b.size() * 3); //xyz coordinates create space

	for (int i = 0; i < b.size(); i++){ //Loop through the bone	
		Eigen::Vector3d tip(skeleton[b(i)].length, 0, 0); //Starting position of the tip (e.g., (4, 0, 0)  
		tips.segment(3*i, 3) = T[b(i)] * skeleton[b(i)].rest_T * tip; //Moving the tip to reach to the final position 		
	} //Original to Rest to Curr

	return tips;
	

  /////////////////////////////////////////////////////////////////////////////
}
