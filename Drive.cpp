#include "Drive.h"

Drive::Drive(std::string name) : name(name), currentFolder(nullptr), baseFolder(nullptr)
{

}

void Drive::printContent()
{
	std::cout << name << ":\n";
	for (int i = 0; i < folders.size(); ++i) {
		std::cout << "    ";
		folders[i]->printContent();
	}
	for (int i = 0; i < files.size(); ++i) {
		files[i]->print();
	}
}

void Drive::addFile(File* file)
{
	files.push_back(file);
}

void Drive::addFolder(Folder* folder)
{
	if (currentFolder == nullptr) {
		folders.push_back(folder);
	}
	else {
		currentFolder->addFolder(folder);
	}

	folder->setRoot(root);
	root++;
}

void Drive::setCurrentFolder(int rootIndex)
{
	if (currentFolder == nullptr) {
		if (rootIndex >= 0 && rootIndex < folders.size())
			
			currentFolder = folders[rootIndex];
	}
	else {
		std::vector<Folder*>& children = currentFolder->getFolders();
		if (rootIndex >= 0 && rootIndex < children.size()) {
			baseFolder = currentFolder;
			currentFolder = children[rootIndex];
		}
	}
}

void Drive::goBack()
{
	currentFolder = baseFolder;
}

Folder* Drive::getCurrentFolder()
{
	return currentFolder;
}

Folder* Drive::getBaseFolder()
{
	return baseFolder;
}