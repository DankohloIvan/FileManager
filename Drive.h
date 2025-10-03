#pragma once

#include "Folder.h"

class Drive {
	int root = 0;
	Folder* currentFolder;
	Folder* baseFolder;
	std::string name;
	std::vector<File*> files;
	std::vector<Folder*> folders;
public:
	Drive(std::string name);
	void printContent();
	void addFile(File* file);
	void addFolder(Folder* folder);
	void setCurrentFolder(int rootIndex);
	void goBack();
	Folder* getCurrentFolder();
	Folder* getBaseFolder();
	int getCurrentRoot() { return root; };
};