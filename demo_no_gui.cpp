//Author: Khuong Thanh Gia Hieu
//Viet Nam - Bach Khoa University - CK16KSCD
//Modified for WSL/headless environment

#include "PPF.h"
#include <thread>
#include <mutex>

int main()
{
	//In this project, we use PPF Descriptor from this paper, please read before continue:
	//Fast and Robust Pose Estimation Algorithm for Bin Picking Using Point Pair Feature
    //Mingyu Li and Koichi Hashimoto 
	//International Conference on Pattern Recognition (ICPR)
	
	std::cout << "Fast-PPF Algorithm - WSL/No-GUI Version" << std::endl;
	std::cout << "========================================" << std::endl;
	
	// Create PPF descriptor - we'll manually handle the processing without GUI
	DescriptorPPF* descr(new DescriptorPPF());
	std::cout << "Descriptor type: " << descr->getType() << std::endl;
	
	//Load model
	std::string model_path = "../data/model/bi/6914.STL";
	descr->setModelPath(model_path);
	std::cout << "Model path set: " << model_path << std::endl;

	//Load scene
	pcl::PointCloud<pcl::PointXYZRGBA>::Ptr cloud (new pcl::PointCloud<pcl::PointXYZRGBA>);
	std::string scene_path = "../data/scene/bi/scene0.pcd";
	
	// Try to get absolute path for better error reporting
	char* abs_path = realpath(scene_path.c_str(), NULL);
	if (abs_path != NULL) {
		scene_path = std::string(abs_path);
		free(abs_path);
	}
	
	std::cout << "Attempting to load scene from: " << scene_path << std::endl;
	
	if (pcl::io::loadPCDFile<pcl::PointXYZRGBA>(scene_path, *cloud) == -1) 
    {
		std::cerr << "Error: Couldn't read scene file: " << scene_path << std::endl;
		std::cerr << "Please check if the file exists and is readable." << std::endl;
		
		// Try to load as PointXYZ instead
		std::cout << "Trying to load as PointXYZ format..." << std::endl;
		pcl::PointCloud<pcl::PointXYZ>::Ptr cloud_xyz(new pcl::PointCloud<pcl::PointXYZ>);
		if (pcl::io::loadPCDFile<pcl::PointXYZ>(scene_path, *cloud_xyz) == -1) {
			std::cerr << "Failed to load as PointXYZ as well." << std::endl;
			return (-1);
		}
		
		// Convert PointXYZ to PointXYZRGBA
		cloud->points.resize(cloud_xyz->points.size());
		for (size_t i = 0; i < cloud_xyz->points.size(); ++i) {
			cloud->points[i].x = cloud_xyz->points[i].x;
			cloud->points[i].y = cloud_xyz->points[i].y;
			cloud->points[i].z = cloud_xyz->points[i].z;
			cloud->points[i].rgba = 0xFFFFFFFF; // White color
		}
		cloud->width = cloud_xyz->width;
		cloud->height = cloud_xyz->height;
		cloud->is_dense = cloud_xyz->is_dense;
		
		std::cout << "Successfully loaded as PointXYZ and converted to PointXYZRGBA" << std::endl;
    }
	std::cout << "Scene loaded: " << scene_path << std::endl;
	std::cout << "Scene points: " << cloud->size() << std::endl;
	descr->storeLatestCloud(cloud);

	// Process without GUI
	std::cout << "\nProcessing (No GUI mode for WSL compatibility)..." << std::endl;
	std::cout << "Step 1: Preparing model descriptor..." << std::endl;
	
	try {
		// Enable no-GUI mode before processing
		descr->setNoGuiMode(true);
		
		// Prepare model descriptor
		if (!descr->prepareModelDescriptor()) {
			std::cerr << "Error: Failed to prepare model descriptor" << std::endl;
			return -1;
		}
		std::cout << "Model descriptor prepared successfully!" << std::endl;
		
		std::cout << "Step 2: Performing 3D matching..." << std::endl;
		
		// Perform 3D matching
		descr->_3D_Matching();
		
		std::cout << "\n3D matching completed successfully!" << std::endl;
		std::cout << "Note: Visualization disabled for WSL compatibility." << std::endl;
		std::cout << "Results are processed but not visualized." << std::endl;
		
	} catch (const std::exception& e) {
		std::cerr << "Error during processing: " << e.what() << std::endl;
		return -1;
	}

	std::cout << "\nProgram completed successfully!" << std::endl;
	return 0;
}