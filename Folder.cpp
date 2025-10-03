#include "Folder.h"
#include "FileManager.h"

Folder::Folder(std::string name) : name(name)
{

}

void Folder::print()
{
	std::cout << name << ":\n";
}

void Folder::printContent() {
	print();
	for (int i = 0; i < folders.size(); ++i) {
		//std::cout << root << "th - ";
		for (int i = 0; i < root + 2; ++i) {
			std::cout << "    ";
		}
		folders[i]->printContent();
	}
	for (int i = 0; i < files.size(); ++i) {
		for (int i = 0; i < root; ++i) {
			std::cout << "    ";
		}
		files[i]->print();
	}
}

void Folder::addFile(File* file)
{
	files.push_back(file);
}

void Folder::addFolder(Folder* folder)
{
	folders.push_back(folder);
}
