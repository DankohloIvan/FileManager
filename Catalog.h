#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <vector>

class Catalog { // <-- Папка або Файл
protected:
	std::string name;
	std::vector<std::shared_ptr<Catalog>> catalogs;

	std::shared_ptr<Catalog> base;
public:
	void addCatalog(std::shared_ptr<Catalog> catalog);
	void printName();
	std::shared_ptr<Catalog> clone() const;
	/*virtual void printContent() = 0;*/

	std::vector<std::shared_ptr<Catalog>>& getCatalogs() { return catalogs; };
	void setBase(std::shared_ptr<Catalog> value) { base = value; };
	std::shared_ptr<Catalog> getBase() { return base; };
	std::string getName() { return name; };
	void setName(std::string newName) { name = newName; };
};