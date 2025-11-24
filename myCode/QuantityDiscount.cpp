/*
 * QuantityDiscount.cpp
 *
 *  Created on: 11.02.2024
 *      Author: mnl
 */

#include "QuantityDiscount.h"

QuantityDiscount& QuantityDiscount::addLimit(float quantity, float discount) {
	// TODO (add code)
	limits[quantity]=discount;
	return *this;
}

float QuantityDiscount::discountFor(float quantity) const {
	// TODO (add code/replace dummy return)
	if(quantity<limits.begin()->first){
		return 0;
	}
	float dis=0;
	for(const auto& limit:limits){
		if(quantity>=limit.first){
			dis=limit.second;
		}
	}
	return dis;
}
