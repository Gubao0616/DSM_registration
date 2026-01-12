#include "ICP.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>

using namespace gs;

/*
Create a test box of points.
*/
void createPoints(std::vector<Point*>& points)
{
	for (double i = 0; i < 450; ++i) {
		for (double j = 0; j < 450; ++j) {
			points.push_back(new Point(i/10, j/10, -0.5f));
		}
	}
}

/*
Apply an afine transofrm to a point cloud
*/
void applyAffineTransform(std::vector<Point*>& points, float* rotationMatrix, float* translation)
{
	Point pRot;
	for (int i = 0; i < points.size(); i++)
	{
		pRot.pos[0] = rotationMatrix[0] * points[i]->pos[0] + rotationMatrix[1] * points[i]->pos[1] + rotationMatrix[2] * points[i]->pos[2] + translation[0];
		pRot.pos[1] = rotationMatrix[3] * points[i]->pos[0] + rotationMatrix[4] * points[i]->pos[1] + rotationMatrix[5] * points[i]->pos[2] + translation[1];
		pRot.pos[2] = rotationMatrix[6] * points[i]->pos[0] + rotationMatrix[7] * points[i]->pos[1] + rotationMatrix[8] * points[i]->pos[2] + translation[2];

		*points[i] = pRot;
	}
}

int main()
{
    std::cout << "Generating points..." << std::endl;
	//create a static box point cloud used as a reference.
	std::vector<Point*> staticPointCloud;
	createPoints(staticPointCloud);

	//create a dynamic box point cloud.
	//this point cloud is transformed to match the static point cloud.
	std::vector<Point*> dynamicPointCloud;
	createPoints(dynamicPointCloud);

	//apply an artitrary rotation and translation to the dynamic point cloud to misalign the point cloud.
	float rotation[] = { 1.0f, 0.0f, 0.0f,	0.0f, 0.70710678f, -0.70710678f,	0.0f, 0.70710678f, 0.70710678f };
	float translation[] = { 100.0f, 0.0f, 1.0f };
	applyAffineTransform(dynamicPointCloud, rotation, translation);

    std::cout << "Running ICP..." << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

	//use iterative closest point to transform the dynamic point cloud to best align the static point cloud.
	ICP_Para icp_para;
    icp_para.max_iterations = 10; // Reduced iterations for quicker benchmark, or keep high for better signal?
    // example has default 20. I'll stick to 20 but explicit here is good.
    icp_para.max_iterations = 20;

	ICPResult result;
	icp(dynamicPointCloud, staticPointCloud,icp_para,result);

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;

    std::cout << "ICP Time: " << diff.count() << " s" << std::endl;

	float alignmentError = 0.0f;
	for (int i = 0; i < dynamicPointCloud.size(); i++)
	{
		alignmentError += pow(dynamicPointCloud[i]->pos[0] - staticPointCloud[i]->pos[0], 2.0f);
		alignmentError += pow(dynamicPointCloud[i]->pos[1] - staticPointCloud[i]->pos[1], 2.0f);
		alignmentError += pow(dynamicPointCloud[i]->pos[2] - staticPointCloud[i]->pos[2], 2.0f);
	}

	alignmentError /= (float)dynamicPointCloud.size();

	printf("Alignment Error: %0.5f \n", alignmentError);

    // cleanup
    for(auto p : staticPointCloud) delete p;
    for(auto p : dynamicPointCloud) delete p;

	return 0;
}
