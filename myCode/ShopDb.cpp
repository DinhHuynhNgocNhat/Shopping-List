/*
 * ShopDb.cpp
 *
 *  Created on: 10.02.2024
 *      Author: mnl
 */

#include "ShopDb.h"
#include "Shop.h"

using namespace std;

ShopDb& ShopDb::addShop(std::unique_ptr<Shop>&& shop) {
	// TODO (add code)
	knownShops.insert(make_pair(shop->getName(),std::move(shop)));
	return *this;
}

vector<Shop*> ShopDb::shops() const {
	// TODO (add code/replace "dummy return")
	vector<Shop*> shops;
	for(const auto& shop:knownShops){
		shops.push_back(shop.second.get());
	}
	return shops;
}

Shop* ShopDb::shopByName(std::string name) {
	// TODO (add code/replace "dummy return")
	auto position = knownShops.find(name);
	if(position==knownShops.end()){
		return nullptr;
	}
	return position->second.get();
}
