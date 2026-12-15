#include "cube.h"

void cube(
  Eigen::MatrixXd & V,
  Eigen::MatrixXi & F,
  Eigen::MatrixXd & UV,
  Eigen::MatrixXi & UF,
  Eigen::MatrixXd & NV,
  Eigen::MatrixXi & NF)
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////

  ////Hint:
  V.resize(8,3); //There is 8 corners & 3 columns 
	V << 0,0,0, //V 0
	     1,0,0, //V 1
	     1,0,1, //V 2
	     0,0,1, //V 3
	     0,1,1, //V 4
  	     1,1,1, //V 5
	     1,1,0, //V 6	
	     0,1,0; //V 7		

  F.resize(6,4); //There is 6 faces & 4 corners 
	F << 0,1,2,3, //F 1
	     1,6,5,2, //F 2
	     4,5,6,7, //F 3
	     0,3,4,7, //F 4
	     3,2,5,4, //F 5
 	     0,7,6,1; //F 6
	
  UV.resize(14,2); //14 UV points and 2 coordinates 
	UV << 0.25, 0.25,
	      0.25, 0.00, 
	      0.50, 0.00,
	      0.50, 0.25,
	      0.75, 0.25,
	      1.00, 0.25,
	      1.00, 0.50,
	      0.75, 0.50,
	      0.50, 0.50,
	      0.50, 0.75,
	      0.25, 0.75,
	      0.25, 0.50,
	      0.00, 0.50,
	      0.00, 0.25;

  UF.resize(6,4);
	UF << 0,3,8,11, //Front
	      3,4,7,8, //right
	      6,7,4,5, //back
	      0,11,12,13, //left
	      11,8,9,10, //top
	      0,1,2,3; //bottom

	
  NV.resize(6,3);
	NV << 0,-1,0, //Front
	      1,0,0, //Right
	      0,1,0, //Back
              -1,0,0, //Left
	      0,0,1, //Top
	      0,0,-1; //Bottom

  NF.resize(6,4);
	NF << 0,0,0,0,
	      1,1,1,1,
	      2,2,2,2,
	      3,3,3,3,
	      4,4,4,4,
	      5,5,5,5;
}
