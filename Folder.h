#pragma once

#include "File.h"
#include <vector>

class Folder {
	int root = 0;
	std::string name;
	std::vector<File*> files;
	std::vector<Folder*> folders;
public:
	Folder() = default;
	Folder(std::string name);
	void print();
	void printContent();
	void addFile(File* file);
	void addFolder(Folder* folder);
	void setRoot(int root) {this->root = root;};
	std::vector<Folder*>& getFolders() { return folders; };
	void printRoot() { std::cout << root << '\n'; }
};