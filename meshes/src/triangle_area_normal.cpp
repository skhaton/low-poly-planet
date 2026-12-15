#include "triangle_area_normal.h"
#include <Eigen/Geometry>

Eigen::RowVector3d triangle_area_normal(
  const Eigen::RowVector3d & a, 
  const Eigen::RowVector3d & b, 
  const Eigen::RowVector3d & c)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code:
  ////////////////////////////////////////////////////////////////////////////
	//The normal vector to a triangle can be found by taking the cross product of any two vectors in the plane of the triangle. 
	//n = (b - a) x (c - a)
	//A = 1/2 x h x b
	Eigen::RowVector3d e1 = b - a;
	Eigen::RowVector3d e2 = c - a;
	return 0.5 * e1.cross(e2);

	//Comments
	//Fundamental of Computer Graphics - Section 2.9, Pg 53
}
