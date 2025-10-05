#include "Drive.h"

Drive::Drive(std::string name) : name(name), currentCatalog(nullptr), previousCatalog(nullptr)
{

}

void Drive::printContent()
{
	std::cout << name << ":\n";
	for (int i = 0; i < roots.size(); ++i) {
		std::cout << "    ";
		roots[i]->printContent();
	}
}

void Drive::addCatalog(std::shared_ptr<Catalog> catalog)
{
	if (!catalog) {
		std::cout << "Catalog not added\n";
		return;
	}

	if (!currentCatalog) {
		catalog->setBase(nullptr);
		roots.push_back(std::move(catalog));
	}
	else {
		catalog->setBase(currentCatalog);
		currentCatalog->addCatalog(std::move(catalog));
	}
}

void Drive::setCurrentFolder(int rootIndex)
{
	if (currentCatalog == nullptr) {
		if (rootIndex >= 0 && rootIndex < roots.size()) {
			currentCatalog = roots[rootIndex];
		}
	}
	else {
		std::vector<std::shared_ptr<Catalog>>& children = currentCatalog->getCatalogs();
		if (rootIndex >= 0 && rootIndex < children.size()) {
			previousCatalog = currentCatalog;
			currentCatalog = children[rootIndex];
			currentCatalog->setBase(previousCatalog);
		}
	}
}

void Drive::goBack()
{
	if (currentCatalog->getBase() == nullptr) {
		currentCatalog = nullptr;
		return;
	}

	std::shared_ptr<Catalog> prev = currentCatalog->getBase()->getBase();

	if (prev == nullptr) {
		previousCatalog = nullptr;
		currentCatalog = currentCatalog->getBase();
	}
	else {
		previousCatalog = prev;
		currentCatalog = currentCatalog->getBase();
	}
}

std::shared_ptr<Catalog> Drive::getCurrentCatalog()
{
	return currentCatalog;
}

std::shared_ptr<Catalog> Drive::getBaseFolder()
{
	return previousCatalog;
}

std::vector<std::shared_ptr<Catalog>>& Drive::getRoots()
{
	return roots;
}

std::vector<std::shared_ptr<Catalog>>& Drive::getCurrentCatalogs()
{
	if (currentCatalog == nullptr) {
		return roots;
	}
	return currentCatalog->getCatalogs();
}
