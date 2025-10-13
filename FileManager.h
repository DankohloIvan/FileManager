#pragma once

#include "Drive.h"

class FileManager {
	std::shared_ptr<Drive> currentDrive;
	std::shared_ptr < Catalog > currentCatalog;
	std::shared_ptr<Catalog> baseFolder;
	int selectedIndex = -1;
	std::vector<std::shared_ptr<Drive>> drives;
	std::shared_ptr<Catalog> buffer;
public:
	FileManager() : currentDrive(nullptr), currentCatalog(nullptr), baseFolder(nullptr), buffer(nullptr) {};
	void AddDrive(std::shared_ptr<Drive> drive);
	void printDrives();
	void createFile(std::string name);
	void createFolder(std::string name);
	void createDisk(std::string name);
	void setCurrentDrive(int index);
	void goToSelectedCatalog();
	void goBack();
	void renameCatalog(std::string newName);
	void removeSelectedFolder();
	void copyCatalog();
	void placeCatalog();
	void printCatalogSize();
	std::vector<std::shared_ptr<Catalog>> searchByMaskCatalogs(std::string mask);
	std::shared_ptr<Catalog> getCurrentFolder();
	std::shared_ptr<Catalog> getBaseFolder();
	std::shared_ptr<Drive> getCurrentDrive() { return currentDrive; };

	void printCurrentFolder();
	void printCurrentCatalogs();

	void menu();
	void fileMenu();

	void setIndex(int value) { selectedIndex = value; };

	bool isFile(std::shared_ptr<Catalog> catalog) {
		if (catalog->getTypeCode() == 0) {
			return true;
		}
		return false;
	}

	void printRoots();
	void printPreviousCatalog();
	void printCurrentCatalog();
};