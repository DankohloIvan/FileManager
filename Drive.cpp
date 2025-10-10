#include "Drive.h"

Drive::Drive(std::string name) : name(name), currentCatalog(nullptr), previousCatalog(nullptr)
{

}

void Drive::printContent(int margin)
{
	std::cout << name << '\n';
	for (int i = 0; i < roots.size(); ++i) {
		std::shared_ptr<Catalog> root = roots[i];
		root->printAllContent(margin + 1);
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
		std::vector<std::shared_ptr<Catalog>>& children = currentCatalog->getContent();
		if (rootIndex >= 0 && rootIndex < children.size()) {
			previousCatalog = currentCatalog;
			currentCatalog = children[rootIndex];
			currentCatalog->setBase(previousCatalog);
		}
	}
}

void Drive::goBack()
{
	if (currentCatalog == nullptr) {
		return;
	}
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
	return currentCatalog->getContent();
}

std::vector<std::shared_ptr<Catalog>> Drive::searchByMaskCatalogs(std::string mask)
{
	std::vector<std::shared_ptr<Catalog>> result;

	for (std::shared_ptr<Catalog> catalog : roots) {
		std::string name = catalog->getName();
		if (matchMask(name, mask, 0, 0)) {
			result.push_back(catalog);
		}
	}

	return result;
}

bool Drive::matchMask(const std::string& str, const std::string& mask, int i, int j)
{
	if (i == str.size() && j == mask.size()) return true;
	if (j == mask.size()) return false;

	if (mask[j] == '*') {
		if (matchMask(str, mask, i, j + 1)) return true;
		if (i < str.size() && matchMask(str, mask, i + 1, j)) return true;
		return false;
	}

	if (mask[j] == '?') {
		if (i < str.size()) return matchMask(str, mask, i + 1, j + 1);
		else return false;
	}

	if (i < str.size() && str[i] == mask[j])
		return matchMask(str, mask, i + 1, j + 1);

	return false;
}