#include "forward_kinematics.h"
#include "euler_angles_to_transform.h"
#include <functional> // std::function

void forward_kinematics(
  const Skeleton & skeleton,
  std::vector<Eigen::Affine3d,Eigen::aligned_allocator<Eigen::Affine3d> > & T)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
	int b_num = skeleton.size(); //How many bones 
	T.resize(b_num);
	
	for (int i = 0; i < b_num; i++){ //Loop through the bone 
		Eigen::Affine3d p = Eigen::Affine3d::Identity(); //No movement start for beginning starting position 
		
		if (skeleton[i].parent_index >= 0){
			p = T[skeleton[i].parent_index]; //If current bone has parent we get its parnts transformation
		}
		
		Eigen::Affine3d R = euler_angles_to_transform(skeleton[i].xzx); //Take the bone and transform 3d
	
		T[i] = p * skeleton[i].rest_T * R * skeleton[i].rest_T.inverse();
		//p = Parent bone transformation
		//rest_T = Roatate to rest
		//R = Current bone rotation 
		//rest_T.inverse() = Rotate back to canonical from rest 

		//For each bone, we first undo the map from canonical to rest (via inverting), then rotate by our relative rotation R, then map back to rest (via T)


	//Comments 
	//Fundamental of Computer Graphics Section 16.4
	//Readme "Forward Kinematics" Section

	}
  /////////////////////////////////////////////////////////////////////////////
}
