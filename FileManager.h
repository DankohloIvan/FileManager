#pragma once

#include "Drive.h"

class FileManager {
	Drive* currentDrive;
	Folder* currentFolder;
	Folder* baseFolder;
	std::vector<Drive*> drives;
public:
	FileManager() = default;
	void AddDrive(Drive* drive);
	void printDrives();
	void addFile(File* file);
	void addFolder(Folder* folder);
	void setCurrentDrive(int index);
	void setCurrentFolder(int rootIndex);
	void goBack();
	Folder* getCurrentFolder();
	Folder* getBaseFolder();
	Drive* getCurrentDrive() { return currentDrive; };
};