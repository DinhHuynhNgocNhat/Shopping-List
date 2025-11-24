/*
 * ShoppingList.cpp
 *
 *  Created on: 10.02.2024
 *      Author: mnl
 */

#include "ShoppingList.h"
#include "Item.h"

using namespace std;

ShoppingList& ShoppingList::addItem(std::string name, float quantity) {
	// TODO (add code)
	neededItems.push_back(Item(name,quantity));
	return *this;
}

void ShoppingList::items(std::list<Item>::const_iterator& begin,
		std::list<Item>::const_iterator& end) const {
	begin = neededItems.begin();
	end = neededItems.end();
	// TODO (add code)
}
