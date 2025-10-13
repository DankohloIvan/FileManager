#include "FileManager.h"

void FileManager::AddDrive(std::shared_ptr<Drive> drive)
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

void FileManager::createDisk(std::string name)
{
	AddDrive(std::make_unique<Drive>("Disk"));
}

void FileManager::setCurrentDrive(int index)
{
	currentDrive = drives[index];
}

void FileManager::goToSelectedCatalog()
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
	buffer = currentDrive->getCurrentCatalogs()[selectedIndex];
}

void FileManager::placeCatalog()
{
	if (buffer == nullptr) {
		return;
	}

	currentDrive->getCurrentCatalogs().push_back(buffer);
}

void FileManager::printCatalogSize()
{
	std::cout
		<< "Size: " << currentDrive->getCurrentCatalogs()[selectedIndex]->getSize() << std::endl;
		;
	std::cout << "Enter any key to close view: ";
	char temp;
	std::cin >> temp;
}

std::vector<std::shared_ptr<Catalog>> FileManager::searchByMaskCatalogs(std::string mask)
{
	return currentDrive->searchByMaskCatalogs(mask);
}

std::shared_ptr<Catalog> FileManager::getCurrentFolder()
{
	return currentDrive->getCurrentCatalog();
}

std::shared_ptr<Catalog> FileManager::getBaseFolder()
{
	return currentDrive->getBaseFolder();
}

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
		printPreviousCatalog();
		printCurrentCatalog();
		std::cout << "Selected Index: " << selectedIndex << '\n';
		std::cout << "Content:\n";
		
		if (currentCatalog != nullptr) {
			std::cout << currentCatalog;
		}
		else {
			printRoots();
		}

		std::cout << '\n';
		std::cout
			<< "Exit - 0\n"
			<< "Create File - 1\n"
			<< "Create Folder - 2\n"
			<< "Select catalog - 3\n"
			<< "Come to selected catalog - 4\n"
			<< "Rename selected catalog - 5\n"
			<< "Go to previous directory - 6\n"
			<< "Remove selected catalog - 7\n"
			<< "Copy selected catalog - 8\n"
			<< "Paste selected catalog - 9\n"
			<< "View selected catalog size - 10\n"
			<< "Print current disk content - 11\n"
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
				goToSelectedCatalog();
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
				break;
			}
			case 9: {
				placeCatalog();
				break;
			}
			case 10: {
				printCatalogSize();
				break;
			}
			case 11: {
				system("cls");
				currentDrive->printContent();
				std::cout << "\nEnter any key to continue: ";
				char temp;
				std::cin >> temp;
			}
			default: {
				std::cout << "Wrong code!\n";
				break;
			}
		}

		if (currentCatalog != nullptr) {
			if (currentCatalog->getTypeCode() == 0) {
				system("cls");
				fileMenu();
			}
		}

		std::cout << '\n';
		system("cls");
	}
}

void FileManager::fileMenu()
{
	bool open = true;
	while (open) {
		File& fileRef = dynamic_cast<File&>(*currentCatalog);

		std::cout << "Data:\n";
		std::cout << fileRef.getData() << '\n';

		std::string data = fileRef.getData();

		std::cout 
			<< "Exit - 0\n"
			<< "Write - 1\n"
			<< "Enter code: "
			;
		int code;
		std::cin >> code;
		switch (code) {
		case 0: {
			open = false;
			break;
		}
		case 1: {
			std::cout << data;
			std::string writedData;
			std::cin >> writedData;
			data += writedData;
			fileRef.setData(data);
			break;
		}
		default :{
			break;
		}
		}
		system("cls");
	}
}

void FileManager::printRoots()
{
	std::vector<std::shared_ptr<Catalog>> roots = currentDrive->getRoots();
	for (int i = 0; i < roots.size(); ++i) {
		roots[i]->printName();
	}
}

void FileManager::printPreviousCatalog()
{
	std::cout << "Previous catalog: ";

	if (currentCatalog != nullptr) {
		if (currentDrive->getBaseFolder() != nullptr) {
			currentDrive->getBaseFolder()->printName();
		}
		else {
			std::cout << currentDrive->getName() << '\n';
		}
	}
	else {
		std::cout << "Null!\n";
	}
}

void FileManager::printCurrentCatalog()
{
	std::cout << "Current catalog: ";
	if (currentCatalog != nullptr) {
		currentCatalog->printName();
	}
	else {
		std::cout<<currentDrive->getName()<<'\n';
	}
}
