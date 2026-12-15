#include "projected_gradient_descent.h"
#include "line_search.h"

void projected_gradient_descent(
  const std::function<double(const Eigen::VectorXd &)> & f,
  const std::function<Eigen::VectorXd(const Eigen::VectorXd &)> & grad_f,
  const std::function<void(Eigen::VectorXd &)> & proj_z,
  const int max_iters,
  Eigen::VectorXd & z)
{
  /////////////////////////////////////////////////////////////////////////////
  // Add your code here

	for (int i = 0; i < max_iters; i++){ //loop through max_iters 
		Eigen::VectorXd d = -grad_f(z); //What direction should we move to get less error?  
		double new_step = line_search(f, proj_z, z, d, 10000); //Calculate the step  
		z = z + new_step * d; //New position 
		proj_z(z);//is angle within limit?
	}


  /////////////////////////////////////////////////////////////////////////////
}
