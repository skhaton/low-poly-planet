#include "euler_angles_to_transform.h"
#include <Eigen/Geometry>
#include <cmath>

Eigen::Affine3d euler_angles_to_transform(
  const Eigen::Vector3d & xzx) //Eugler angles into a 3D Transformation 
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
	//Euler angle model rotations as twist-bend-twist
	//xzx: rotate aorund x, then around z, and then x again.

	double d_to_r = M_PI / 180.0; //Degree to radian 

	//xzx  3-vector of extrinsic Euler angles rotating about the x-, z-, and x-axes.
	//Get the first degree from the vector then which angles to rotate around 
	Eigen::AngleAxisd x1(xzx(0) * d_to_r, Eigen::Vector3d::UnitX()); //Degree (In Radian), Rotate around X-axis
	Eigen::AngleAxisd z(xzx(1) * d_to_r, Eigen::Vector3d::UnitZ()); 
	Eigen::AngleAxisd x2(xzx(2) * d_to_r, Eigen::Vector3d::UnitX());

	Eigen::Affine3d transformation = Eigen::Affine3d::Identity(); //create a tranformation but don't move 

	transformation.linear() = (x2 * z * x1).toRotationMatrix(); //Combine all the rotation 

	return transformation;

	//Comments
	//Used this link to learn about Euler angles: https://en.wikipedia.org/wiki/Euler_angles
  /////////////////////////////////////////////////////////////////////////////
}
