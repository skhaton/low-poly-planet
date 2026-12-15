#include "catmull_rom_interpolation.h"
#include <Eigen/Dense>
#include <cmath>
#include <algorithm>

Eigen::Vector3d catmull_rom_interpolation(
  const std::vector<std::pair<double, Eigen::Vector3d> > & keyframes,
  double t)
{
  /////////////////////////////////////////////////////////////////////////////
  // Replace with your code
	int n = keyframes.size(); //How many keyframes are there in the path 

	if(!n){ //If there is no keyframes 
		return Eigen::Vector3d(0,0,0);// Return Zero 
	}

	t = std::fmod(t, keyframes.back().first);

	int i = 0; //Starting position at index 0 
	
	//j + 2 < n = we check whether moving to the next position won't go out of bounds of the keyframes 
	//keyframes[j+1].first <= t = check whether next times we want to move to is less than our current time     	
	for (int j = 0; j + 2 < n; j++){ 
		if (keyframes[j+1].first <= t){
			i = j + 1; //Move to the next position if teh aboce foor loop satisfy 
		}
	} 

	//4 points of the path to determine the curve of the line 
	//access the position 	
	Eigen::Vector3d prev = keyframes[std::max(i-1, 0)].second; //Position before current 
		//Position before curr is i - 1 
		//std::max chooses the max between two index
 
	Eigen::Vector3d curr = keyframes[i].second; //Current position 
	Eigen::Vector3d next_curr = keyframes[i+1].second; //Next position 
	Eigen::Vector3d n_next_curr  = keyframes[std::min(i+2, n-1)].second; //The position after next position 
	
	//t - keyframes[i].first = current time minus the starting time
	//End keyframe minus the start, the total time frame of the path  
	//Double s = how far are we  
	double s = (t - keyframes[i].first) / (keyframes[i+1].first - keyframes[i].first);

	return 0.5 * ((2*curr) + (-prev + next_curr)*s 
			+ (2*prev - 5*curr + 4*next_curr - n_next_curr)*s*s 
			+ (-prev + 3*curr - 3*next_curr + n_next_curr)*s*s*s);

	//Comments 
	//Used Catmull-Rom spline: https://en.wikipedia.org/wiki/Catmull–Rom_spline
	//Used https://en.wikipedia.org/wiki/Cubic_Hermite_spline#Catmull–Rom_spline
	//Used this link to help guide: https://deepraster.com/articles/catmull-rom-splines-explained/
  /////////////////////////////////////////////////////////////////////////////
}
