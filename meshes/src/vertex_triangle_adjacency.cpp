#include "vertex_triangle_adjacency.h"

void vertex_triangle_adjacency(
  const Eigen::MatrixXi & F,
  const int num_vertices,
  std::vector<std::vector<int> > & VF)
{
  VF.resize(num_vertices);
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
	for (int i = 0; i < F.rows(); i++){ //Loop through faces 
		for (int c = 0; c < 3; c++){ //Lopp through the columns
			int v = F(i, c); //"The index of the kth vertex of the ith triangle is found in tInd[i][k]"

			VF[v].push_back(i); //"Given a vertex, which faces share it?" 
		}
	}

	//Comments
	//Fundamental of Computer Graphics, section 12.1 pg 295
  ////////////////////////////////////////////////////////////////////////////
}

