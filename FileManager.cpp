#include "FileManager.h"

void FileManager::AddDrive(Drive* drive)
{
	drives.push_back(drive);
}

void FileManager::printDrives()
{
	for (int i = 0; i < drives.size(); ++i) {
		drives[i]->printContent();
	}
}

void FileManager::addFile(File* file)
{
	currentDrive->addFile(file);
}

void FileManager::addFolder(Folder* folder)
{
	currentDrive->addFolder(folder);
}

void FileManager::setCurrentDrive(int index)
{
	currentDrive = drives[index];
}

void FileManager::setCurrentFolder(int rootIndex)
{
	currentDrive->setCurrentFolder(rootIndex);
}

void FileManager::goBack()
{
	currentDrive->goBack();
}

Folder* FileManager::getCurrentFolder()
{
	return currentDrive->getCurrentFolder();
}

Folder* FileManager::getBaseFolder()
{
	return currentDrive->getBaseFolder();
}
