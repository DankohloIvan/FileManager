#pragma once

#include "File.h"

File::File(std::string name)
{
	this->name = name;
}

void File::printContent() {
	printName();
	std::cout << data << "\n";
}