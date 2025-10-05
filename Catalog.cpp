#include "Catalog.h"


void Catalog::addCatalog(std::shared_ptr<Catalog> catalog) {
	catalogs.push_back(catalog);
}

void Catalog::printName() {
	std::cout << name << '\n';
}

//std::shared_ptr<Catalog> Catalog::clone() const
//{
//    std::shared_ptr<Catalog> newCat = std::make_shared<Catalog>(name);
//    for (int i = 0; i < catalogs.size(); ++i) {
//        std::shared_ptr<Catalog> child = catalogs[i];
//        newCat->addCatalog(child->clone());
//    }
//    return newCat;
//}
