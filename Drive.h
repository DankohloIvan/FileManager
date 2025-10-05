#pragma once

#include "Folder.h"

class Drive {
	std::shared_ptr<Catalog> currentCatalog;
	std::shared_ptr<Catalog> previousCatalog;
	std::string name;
	std::vector<std::shared_ptr<Catalog>> roots;
public:
	Drive(std::string name);
	void printContent();
	void addCatalog(std::shared_ptr<Catalog> catalog);
	void setCurrentFolder(int rootIndex);
	void goBack();
	std::shared_ptr<Catalog> getCurrentCatalog();
	std::shared_ptr<Catalog> getBaseFolder();
	
	std::vector<std::shared_ptr<Catalog>>& getRoots();
	std::vector<std::shared_ptr<Catalog>>& getCurrentCatalogs();
};