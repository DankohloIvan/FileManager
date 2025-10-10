#pragma once

#include "Catalog.h"

class Folder : public Catalog {
public:
	Folder() = default;
	Folder(std::string name);

	void printContent(std::ostream& out) const override {
		for (int i = 0; i < catalogs.size(); ++i) {
			out << catalogs[i]->getName() << '\n';
		}
	}
	std::shared_ptr<Catalog> copy() const override {
		std::shared_ptr<Folder> newFolder = std::make_shared<Folder>(name);
		for (size_t i = 0; i < catalogs.size(); ++i) {
			std::shared_ptr<Catalog> childCopy = catalogs[i]->copy();
			newFolder->catalogs.push_back(childCopy);
		}
		return newFolder;
	}

	size_t getSize() override {
		size_t size = 0;
		for (int i = 0; i < catalogs.size(); ++i) {
			size += catalogs[i]->getSize();
		}
		return size;
	};

	void printAllContent(int margin = 0) override {
		int tab = 4;
		for (int i = 0; i < margin * tab; ++i) {
			std::cout << ' ';
		}
		printName();
		for (int i = 0; i < catalogs.size(); ++i) {
			catalogs[i]->printAllContent(margin + 1);
		}
	}
};