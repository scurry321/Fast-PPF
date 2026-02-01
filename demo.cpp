//Author: Khuong Thanh Gia Hieu
//Viet Nam - Bach Khoa University - CK16KSCD

#include "PPF.h"
#include <thread>
#include <mutex>

int main()
{
	//In this project, we use PPF Descriptor from this paper, please read before continue:
	//Fast and Robust Pose Estimation Algorithm for Bin Picking Using Point Pair Feature
    //Mingyu Li and Koichi Hashimoto 
	//International Conference on Pattern Recognition (ICPR)
	DescriptorPPF* descr(new DescriptorPPF());
	descr->setNoGuiMode(true);  // Enable no-GUI mode for WSL
	std::cout << "Descriptor type: " << descr->getType() << endl;
	
	//Load model
	descr->setModelPath("../data/model/bi/6914.STL");
	std::cout << "Done Preparation ... !" << std::endl;

	//Load scene
	pcl::PointCloud<pcl::PointXYZRGBA>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZRGBA>);
	if (pcl::io::loadPCDFile<pcl::PointXYZRGBA> ("../data/scene/bi/scene0.pcd", *cloud) == -1) //* load the file
    {
		PCL_ERROR ("Couldn't read file\n");
		return (-1);
    }
	descr->storeLatestCloud(cloud);

	// Process 3D matching without GUI visualization for WSL compatibility
	std::cout << "Processing 3D matching (No GUI mode for WSL)..." << std::endl;
	
	// Disable visualization initialization to avoid X11 issues
	try {
		descr->prepareModelDescriptor();
		descr->_3D_Matching();
		std::cout << "3D matching completed successfully!" << std::endl;
		std::cout << "Note: Visualization disabled for WSL compatibility." << std::endl;
	} catch (const std::exception& e) {
		std::cerr << "Error during processing: " << e.what() << std::endl;
		return -1;
	}

	return 0;

}