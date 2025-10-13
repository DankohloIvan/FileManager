#include "FileManager.h"

int main() {
	FileManager fileManager;
	fileManager.createDisk("Disk");
	fileManager.setCurrentDrive(0);

	fileManager.createFolder("Base_0");
	fileManager.createFolder("Base_1");
	fileManager.createFolder("Base_2");
	fileManager.createFile("File");

	fileManager.setIndex(0);
	fileManager.goToSelectedCatalog();
	fileManager.createFolder("Child_0");
	fileManager.createFolder("Child_1");
	fileManager.createFolder("Child_2");

	fileManager.goBack();

	fileManager.menu();

	return 0;
}