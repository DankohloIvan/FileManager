#pragma once

#include "Folder.h"
#include "File.h"

class Drive {
	std::shared_ptr<Catalog> currentCatalog;
	std::shared_ptr<Catalog> previousCatalog;
	std::string name;
	std::vector<std::shared_ptr<Catalog>> roots;
public:
	Drive() = default;
	Drive(std::string name);
	void printContent(int margin = 0);
	void addCatalog(std::shared_ptr<Catalog> catalog);
	void setCurrentFolder(int rootIndex);
	void goBack();
	std::shared_ptr<Catalog> getCurrentCatalog();
	std::shared_ptr<Catalog> getBaseFolder();
	
	std::vector<std::shared_ptr<Catalog>>& getRoots();
	void setRoots(const std::vector<std::shared_ptr<Catalog>>& newContent) { roots = newContent; }
	std::vector<std::shared_ptr<Catalog>>& getCurrentCatalogs();

	std::vector<std::shared_ptr<Catalog>> searchByMaskCatalogs(std::string mask);
	bool matchMask(const std::string& str, const std::string& mask, int i, int j);

	std::string getName() { return name; };
};