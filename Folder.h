#pragma once

#include "File.h"

class Folder : public Catalog{
public:
	Folder() = default;
	Folder(std::string name);
	/*void printContent() override;*/
};