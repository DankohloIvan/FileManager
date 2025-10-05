#include "FileManager.h"

FileManager::~FileManager()
{
	/*delete currentDrive;
	for (int i = 0; i < drives.size(); ++i) {
		delete drives[i];
	}*/
}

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

void FileManager::createFile(std::string name)
{
	currentDrive->addCatalog(std::make_unique<File>(name));
}

void FileManager::createFolder(std::string name)
{
	currentDrive->addCatalog(std::make_unique<Folder>(name));
}

void FileManager::setCurrentDrive(int index)
{
	currentDrive = drives[index];
}

void FileManager::setCurrentCatalog()
{
	currentDrive->setCurrentFolder(selectedIndex);
	currentCatalog = currentDrive->getCurrentCatalog();
	baseFolder = currentDrive->getBaseFolder();
	selectedIndex = -1;
}

void FileManager::goBack()
{
	currentDrive->goBack();
	currentCatalog = currentDrive->getCurrentCatalog();
}

void FileManager::renameCatalog(std::string newName)
{
	currentDrive->getCurrentCatalogs()[selectedIndex]->setName(newName);
}

void FileManager::removeSelectedFolder()
{
	std::vector<std::shared_ptr<Catalog>>& catalogs = currentDrive->getCurrentCatalogs();
	catalogs.erase(catalogs.begin() + selectedIndex);
}

void FileManager::copyCatalog()
{
	
}

void FileManager::placeCatalog()
{
	
}

std::shared_ptr<Catalog> FileManager::getCurrentFolder()
{
	return currentDrive->getCurrentCatalog();
}

//std::shared_ptr<Catalog> FileManager::getBaseFolder()
//{
//	return currentDrive->getBaseFolder();
//}

void FileManager::printCurrentFolder()
{
	std::shared_ptr<Catalog> currentCatalog = currentDrive->getCurrentCatalog();
	if (currentCatalog != nullptr) {
		currentCatalog->printName();
	}
	else {
		std::cout << "Null\n";
	}
}

void FileManager::printCurrentCatalogs()
{
	std::vector<std::shared_ptr<Catalog>>& catalogs = currentDrive->getCurrentCatalogs();
	for (int i = 0; i < catalogs.size(); ++i) {
		catalogs[i]->printName();
	}
}

void FileManager::menu()
{
	bool run = true;
	while (run) {
		std::cout << "-----------------------------\n";
		std::cout << '\n';
		std::cout << "Previous folder: ";

		if (currentCatalog != nullptr) {
			if (currentDrive->getBaseFolder() != nullptr) {
				currentDrive->getBaseFolder()->printName();
			}
			else {
				std::cout << "The Root\n";
			}
		}
		else {
			std::cout << "Null!\n";
		}

		std::cout << "Current folder: ";
		if (currentCatalog != nullptr) {
			currentCatalog->printName();
		}
		else {
			std::cout << "The Root\n";
		}

		std::cout << "Selected Index: " << selectedIndex << '\n';
		std::cout << "Content:\n";
		printCurrentCatalogs();
		std::cout << '\n';
		std::cout
			<< "Exit - 0\n"
			<< "Create File - 1\n"
			<< "Create Folder - 2\n"
			<< "Select Catalog - 3\n"
			<< "Come to selected folder - 4\n"
			<< "Rename selected catalog - 5\n"
			<< "Go to previous directory - 6\n"
			<< "Remove selected catalog - 7\n"
			<< "Copy selected catalog - 8\n"
			<< "Paste selected catalog - 9\n"
			<< "\n"
			<< "Select code from menu: "
			;
		int code;
		std::cin >> code;
		switch (code) {
			case 0: {
				run = false;
				break;
			}
			case 1: {
				std::cout << "Enter file name: ";
				std::string name;
				std::cin >> name;
				createFile(name);
				break;
			}
			case 2: {
				std::cout << "Enter folder name: ";
				std::string name;
				std::cin >> name;
				createFolder(name);
				break;
			}
			case 3: {
				std::cout << "Enter catalog index: ";
				int catalogIndex;
				std::cin >> catalogIndex;
				selectedIndex = catalogIndex;
				break;
			}
			case 4: {
				setCurrentCatalog();
				break;
			}
			case 5: {
				std::cout << "Enter new name: ";
				std::string name;
				std::cin >> name;
				renameCatalog(name);
				break;
			}
			case 6: {
				goBack();
				break;
			}
			case 7: {
				removeSelectedFolder();
				break;
			}
			case 8: {
				copyCatalog();
			}
			case 9: {
				placeCatalog();
			}
			default: {
				std::cout << "Wrong code!\n";
				break;
			}
		}
		std::cout << '\n';
	}
}
