#pragma once

#include "Drive.h"

class FileManager {
	Drive* currentDrive;
	std::shared_ptr < Catalog > currentCatalog;
	std::shared_ptr<Catalog> baseFolder;
	int selectedIndex = -1;
	std::vector<Drive*> drives;
	std::shared_ptr<Catalog> buffer;
public:
	FileManager() : currentDrive(nullptr), currentCatalog(nullptr), baseFolder(nullptr), buffer(nullptr) {};
	~FileManager();
	void AddDrive(Drive* drive);
	void printDrives();
	void createFile(std::string name);
	void createFolder(std::string name);
	void setCurrentDrive(int index);
	void setCurrentCatalog();
	void goBack();
	void renameCatalog(std::string newName);
	void removeSelectedFolder();
	void copyCatalog();
	void placeCatalog();
	std::shared_ptr<Catalog> getCurrentFolder();
	/*std::shared_ptr<Catalog> getBaseFolder();*/
	Drive* getCurrentDrive() { return currentDrive; };

	void printCurrentFolder();
	void printCurrentCatalogs();

	void menu();

	void setIndex(int value) { selectedIndex = value; };
};