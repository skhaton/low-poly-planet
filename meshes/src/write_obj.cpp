#include "write_obj.h"
#include <fstream>
#include <cassert>
#include <iostream>

bool write_obj(
  const std::string & filename,
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const Eigen::MatrixXd & UV,
  const Eigen::MatrixXi & UF,
  const Eigen::MatrixXd & NV,
  const Eigen::MatrixXi & NF)
{
  assert((F.size() == 0 || F.cols() == 3 || F.cols() == 4) && "F must have 3 or 4 columns");
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////

	std::ofstream file(filename); //Open the file 
	if(!file){ //If file can't be open 
		std::cerr << "Error: Unable to open file!" << std::endl;
		return false;
	}
	
	for (int i = 0; i < V.rows(); i++){ //Loop through the vertex 
		file << "v " << V(i, 0) << " " << V(i, 1) << " " << V(i, 2) << "\n";
	} //Write x, y, & z coordinates 
	
	for (int i = 0; i < UV.rows(); i++){ //Contains 2 coordiantes 
		file << "vt " << UV(i, 0) << " " << UV(i, 1) << "\n";
	}
	for (int i = 0; i < NV.rows(); i++){ //Normal vector 
		file << "vn " << NV(i, 0) << " " << NV(i, 1) << " " << NV(i, 2) << "\n";
	} // << tells the file this is normal vector
	
	for (int f = 0; f < F.rows(); f++){ //Go through the face 
		file << "f"; //Tell the file face 
		for (int c = 0; c < F.cols(); c++){ //Go through the column
			file << " " << F(f,c)+1 << "/" << UF(f,c)+1 << "/" << NF(f,c)+1;
		} 
		//Send the vertex, UV, & NV
		file << "\n";
	}

  return true;
}
