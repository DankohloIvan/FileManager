#include "Catalog.h"


void Catalog::addCatalog(std::shared_ptr<Catalog> catalog) {
	catalogs.push_back(catalog);
}

void Catalog::printName() {
	std::cout << name << '\n';
}