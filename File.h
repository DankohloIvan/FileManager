#pragma once

#include "Catalog.h"

class File : public Catalog{
	std::string data;
public:
	File() = default;
	File(std::string name);
	/*void printContent() override;*/
};