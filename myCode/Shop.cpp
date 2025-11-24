/*
 * Shop.cpp
 *
 *  Created on: 10.02.2024
 *      Author: mnl
 */

#include <list>
#include <stdexcept>

#include "Shop.h"
#include "ShoppingList.h"
#include "Item.h"
#include "Discount.h"

using namespace std;

Shop::Shop(std::string name) : name{name} {
}

std::string Shop::getName() const {
	return name;
}

Shop& Shop::addProduct(const Product &product) {
	// TODO (add code)
	products.insert(std::make_pair(product.getName(),product));
	return *this;
}

Shop& Shop::setBasePrice(std::string productName, float basePrice) {
	// TODO (add code)
	auto it = products.find(productName);
	if(it!=products.end()){
		it->second.setBasePrice(basePrice);
	}
	else {
		throw std::invalid_argument("The product is not available at shop.");
	}
	return *this;
}

Shop& Shop::setDiscount(std::string productName,
		std::shared_ptr<Discount> discount) {
	// TODO (add code)
	auto it = products.find(productName);
	if(it!=products.end()){
		it->second.setDiscount(discount);
	}
	else {
		throw std::invalid_argument("The product is not available at shop.");
	}
	return *this;
}

float Shop::calculatePurchase(const ShoppingList& shoppingList,
		std::set<const Item*>& notAvailable) const {
	// TODO (add code/replace "dummy return")

	notAvailable.clear();
	float total=0;
	std::list<Item>::const_iterator begin;
	std::list<Item>::const_iterator end;
	shoppingList.items(begin,end);
	for(auto it = begin;it!=end;it++){
		auto position= products.find(it->getName());
		if(position != products.end()){
			total += position->second.priceFor(it->getQuantity());
		}
		else {
			notAvailable.insert(&*it);
		}
	}
	return total;
}

