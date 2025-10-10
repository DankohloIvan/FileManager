#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <io.h>

class Catalog { // <-- Folder or File
protected:
	int typeCode = -1;
	std::string name;
	std::vector<std::shared_ptr<Catalog>> catalogs;
	std::shared_ptr<Catalog> base;
public:
	void addCatalog(std::shared_ptr<Catalog> catalog);
	void printName();
	virtual void printContent(std::ostream& out) const = 0;
	friend std::ostream& operator<<(std::ostream& out, const Catalog& catalog) {
		catalog.printContent(out);
		return out;
	}
	friend std::ostream& operator<<(std::ostream& out, const std::shared_ptr<Catalog>& catalog) {
		if (catalog) {
			out << *catalog;
		}
		else {
			out << "null";
		}
		return out;
	}
	virtual void printAllContent(int margin = 0) = 0;
	virtual std::shared_ptr<Catalog> copy() const = 0;
	Catalog& operator=(const Catalog& other) {
		if (this != &other) {
			*this = *other.copy();
		}
		return *this;
	}
	virtual size_t getSize() = 0;
	std::vector<std::shared_ptr<Catalog>>& getContent() { return catalogs; };
	void setContent(const std::vector<std::shared_ptr<Catalog>>& newContent) { catalogs = newContent; }
	void setBase(std::shared_ptr<Catalog> value) { base = value; };
	std::shared_ptr<Catalog> getBase() { return base; };
	std::string getName() { return name; };
	void setName(std::string newName) { name = newName; };
	int getTypeCode() { return typeCode; };
};