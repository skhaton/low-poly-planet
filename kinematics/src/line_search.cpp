#include "line_search.h"
#include <iostream>

double line_search(
  const std::function<double(const Eigen::VectorXd &)> & f, //Score
  const std::function<void(Eigen::VectorXd &)> & proj_z, //limit 
  const Eigen::VectorXd & z, //Current Position 
  const Eigen::VectorXd & dz, //Direction to move 
  const double max_step)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code

	//Score of current angle
	double f_curr_score = f(z);

	//Take the largest step 
	double ls = max_step;

	//Loop through 100 times 
	for (int i = 0; i < 100; i++){

	//New location of the step 
		Eigen::VectorXd new_step = z + ls * dz;

		proj_z(new_step); //Is new position within limit?

	//Score of the new angle
		double f_new_score = f(new_step);

		if(f_new_score < f_curr_score){
			break; //The score decreased so end 
		} else {
			ls = ls / 2.0; //Decrease sigma by a constant factor (e.g., 1/2) 
		}
	}
		
	return ls;
	
	//Comments 
	//Used this link to learn about line search: https://en.wikipedia.org/wiki/Line_search
	//ReadMe "Line Search" 
 /////////////////////////////////////////////////////////////////////////////
}
