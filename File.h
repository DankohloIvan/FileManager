#pragma once

#include "Catalog.h"

class File : public Catalog{
	std::string data = "";
public:
	File() = default;
	File(std::string name_);
	void setData(std::string value) { data = value; };
	std::string getData() { return data; };
	size_t getSize() override { 
		return data.length(); 
	};
	void printContent(std::ostream& out) const override {
		out << data << '\n';
	}
	std::shared_ptr<Catalog> copy() const override {
		std::shared_ptr<Catalog> newFile = std::make_shared<File>(name);
		File& fileRef = dynamic_cast<File&>(*newFile);
		fileRef.setData(data);
		return newFile;
	}
	void printAllContent(int margin = 0) override {
		int tab = 4;
		for (int i = 0; i < margin * tab; ++i) {
			std::cout << ' ';
		}
		std::cout << name << '\n';
		for (int i = 0; i < (margin + 1) * tab; ++i) {
			std::cout << ' ';
		}
		std::cout << data << '\n';
	}
};