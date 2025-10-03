#include "FileManager.h"

int main() {
	FileManager fileManager;
	fileManager.AddDrive(new Drive("Disk"));
	fileManager.setCurrentDrive(0);

	fileManager.addFolder(new Folder("Base"));
	fileManager.setCurrentFolder(0);

	fileManager.addFolder(new Folder("Child_1"));

	fileManager.addFolder(new Folder("Child_2"));

	fileManager.addFolder(new Folder("Child_3"));

	fileManager.goBack();

	fileManager.printDrives();

	fileManager.setCurrentFolder(0);
	
	fileManager.goBack();

	std::cout << "Current folder: ";
	Folder* currentFolder = fileManager.getCurrentFolder();
	currentFolder->print();
	currentFolder->printRoot();

	//Folder* baseFolder = fileManager.getBaseFolder();
	/*std::cout << "Current base folder: ";
	baseFolder->print();
	baseFolder->printRoot();*/

	

	return 0;
}