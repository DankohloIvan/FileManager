#include "FileManager.h"

int main() {
	FileManager fileManager;
	fileManager.AddDrive(new Drive("Disk"));
	fileManager.setCurrentDrive(0);
	Drive* drive = fileManager.getCurrentDrive();


	/*fileManager.printCurrentCatalog();*/

	fileManager.createFolder("Base_0");
	fileManager.createFolder("Base_1");
	fileManager.createFolder("Base_2");

	//fileManager.createFolder("Child");
	//fileManager.setIndex(0);
	//fileManager.setCurrentCatalog();

	//fileManager.createFolder("Child^2");
	//fileManager.setIndex(0);
	//fileManager.setCurrentCatalog();

	fileManager.menu();

	return 0;
}