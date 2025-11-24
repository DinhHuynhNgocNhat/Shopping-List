#include <iostream>
#include <cstdlib>
#include <memory>
#include <set>
#include <cmath>
#include <stdexcept>

#include "FixedDiscount.h"
#include "ShoppingList.h"
#include "ShopDb.h"
#include "Shop.h"
#include "Item.h"
#include "QuantityDiscount.h"

using namespace std;

/**
 * Outputs the failedMessage on the console if condition is false.
 *
 * @param condition the condition
 * @param failedMessage the message
 */
void assertTrue(bool condition, string failedMessage) {
    if (!condition) {
        cout << failedMessage << endl;
    }
}

/**
 * Tests for the shopping list classes. (XX points)
 */
void shoppingListTests() {
	/*
	 * Create a shopping list with 2 (l) of milk, 250 (g) butter,
	 * and 1.5 (kg) bread. Use ShoppingList::items to retrieve
	 * the items and assert that for each that they have the
	 * expected name and quantity. (12 points)
	 */
	// TODO

	std::map<string,Item> items = {{"milk",Item("milk",2)},
			{"butter",Item("butter",250)},{"bread",Item("bread",1.5)}};
	ShoppingList list;
	list.addItem("milk",2);
	list.addItem("butter",250);
	list.addItem("bread",1.5);
	std::list<Item>::const_iterator begin;
	std::list<Item>::const_iterator end;
	list.items(begin,end);
	for(auto it = begin;it!=end;it++){
		auto position = items.find(it->getName());
		if(position!=items.end()){
			assertTrue(position->first==it->getName(),"Assert failed wrong name");
			assertTrue(position->second.getQuantity()==it->getQuantity(),
					"Assert failed wrong quantity");
		}
		else{
			assertTrue(0,"Assert failed no product");
		}
	}
}

/**
 * Tests for the shop db classes. (XX points)
 */
void shopDbTests() {
    /*
     * (1) Test the methods of class ShopDb using the names given below.
     * Proceed as follows:
     *   * Create a ShopDb and add shops with the given names to it.
     *   * Use ShopDb::shops to get pointers to the shops in the database.
     *   * For each shop,
     *       * assert that that the shop's name is in the set "names".
     *       * assert that that the pointer that you got from ShopDb::shops
     *         is equal to the pointer that you get from ShopDb::shopByName
     *       * remove the shop's name from the set "names".
     *   * Finally assert that that you got all shops by checking that the
     *     set "names" is empty.
     *   (7 points)
     */
	set<string> names = { "Foodie1", "Bakers4less", "Spiceology", "Grainfruit",
		"Sweetteas", "Savorystyle", "TheSpiceHouse", "FoodieFun",
		"FlavorStation", "DoughLife", "INGredientsOnly", "FreshFix", "Tastync",
		"FlavorFile", "BiteMe", "TheFlavorSpot", "AtisfyMyCravings",
		"TastyTreats", "TheFoodFactor", "MunchiesLand", "TheSnackCave",
		"FoodieFrenzy", "TheMorselMansion", "BiteClub", "TheSavorStore",
		"TheFoodieFactor", "FlavorfulFinds", "TheTastyTrove" };
	// TODO
	ShopDb db;
	for(const auto&name:names){
		std::unique_ptr<Shop> shop = make_unique<Shop>(name);
		db.addShop(std::move(shop));
	}

	for(const auto& shop:db.shops()){
		assertTrue(names.count(shop->getName()),"Assert failed shop's name is "
				"in the set ");
		assertTrue(shop==db.shopByName(shop->getName()),"Assert failed wrong "
				"pointer");
	}

	for(const auto& shop:db.shops()){
		names.erase(shop->getName());
	}
	assertTrue(names.empty(),"Assert failed set names is empty.");

	/*
	 * (2) Test LinearDiscount by creating an instance for 5% (0.05) and
	 * another one for 10% (0.1) and then asserting for each of the
	 * two that you get the expected result when invoking
	 * LinearDiscount::discountFor with arguments 0, 10 and 100. (6 points)
	 */
	// TODO
	FixedDiscount d5(0.05);
	FixedDiscount d10(0.1);
	assertTrue(d5.discountFor(0)-0.05<0.001,"Assert failed fixed discount unchanged");
	assertTrue(d10.discountFor(0)-0.1<0.001,"Assert failed fixed discount unchanged");
	assertTrue(d5.discountFor(10)-0.05<0.001,"Assert failed fixed discount unchanged");
	assertTrue(d10.discountFor(10)-0.1<0.001,"Assert failed fixed discount unchanged");
	assertTrue(d5.discountFor(100)-0.05<0.001,"Assert failed fixed discount unchanged");
	assertTrue(d10.discountFor(100)-0.1<0.001,"Assert failed fixed discount unchanged");

	/*
	 * (3) Test QuantityDiscount by creating an instance for the
	 * following rules:
	 *   * A discount of 5% (0.05) starting with a quantity of 10
	 *   * A discount of 10% (0.1) starting with a quantity of 50
	 *   * A discount of 15% (0.15) starting with a quantity of 100
	 *
	 * Assert that that QuantityDiscount::discountFor returns the expected
	 * values for quantities 0, 9, 10, 11, 49, 50, 51, 99, 100 and 101.
	 * (8 points)
	 */
	// TODO
	QuantityDiscount qD;
	qD.addLimit(10,0.05);
	qD.addLimit(50,0.1);
	qD.addLimit(100,0.15);

	assertTrue(qD.discountFor(0)==0,"Assert failed wrong discount");
	assertTrue(qD.discountFor(9)==0,"Assert failed wrong discount");
	assertTrue(qD.discountFor(10)-0.05<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(11)-0.05<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(49)-0.05<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(50)-0.1<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(51)-0.1<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(99)-0.1<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(100)-0.15<0.001,"Assert failed wrong discount");
	assertTrue(qD.discountFor(101)-0.15<0.001,"Assert failed wrong discount");


	/*
	 * (4) Create a shop "Bakers4less" that sells bread at
	 * 5.6 per unit (kg). Assert that changing the base price
	 * (price per unit) for milk (!) at Bakers4less throws an
	 * invalid_argument exception (because they don't offer milk)
	 * (5 points)
	 */
	// TODO
	Shop shop("Bakers4less");
	shop.addProduct(Product("bread",5.6));
	try{
		shop.setBasePrice("milk",4);
	}
	catch(std::invalid_argument& e){
		assertTrue(std::string(e.what())=="The product is not available at shop"
				".","Assert failed they don't offer milk");
	}

}

void evalTests() {
	/*
	 * Create a shop db. Add the shop "Bakers4less" from the
	 * function shopDbTests. Add another shop "Foodie1" that
	 * sells "Milk" at 2.1 per unit, "Bread" at 5.8 per unit
	 * and "Butter" at 0.00996 per unit.
	 *
	 * Copy the shopping list from function shoppingListTests.
	 *
	 * (1) Assert that purchasing everything from the shopping
	 * list at Foodie1 costs 15.39 and that they have everything
	 * available.
	 *
	 * (2) Assert that the purchase at Bakers4less amounts to
	 * 8.40 only and that the method reports that the shop does not
	 * provide milk and butter.
	 *
	 * (19 points)
	 */
	// TODO
	ShopDb db;
	unique_ptr<Shop> shop1=make_unique<Shop>("Bakers4less");
	shop1->addProduct(Product("bread",5.6));
	unique_ptr<Shop> shop2=make_unique<Shop>("Foodie1");
	shop2->addProduct(Product("milk",2.1));
	shop2->addProduct(Product("bread",5.8));
	shop2->addProduct(Product("butter",0.00996));
	db.addShop(std::move(shop1));
	db.addShop(std::move(shop2));

	ShoppingList list;
	list.addItem("milk",2);
	list.addItem("butter",250);
	list.addItem("bread",1.5);

	std::set<const Item*> notAvailable;
	for(const auto shop:db.shops()){
		float total=shop->calculatePurchase(list,notAvailable);
		cout<<total<<endl;
		if(shop->getName()=="Foodie1"){
			assertTrue(total-15.39<0.001,"Assert failed purchasing everything at Foodie1 is 15.39");
			assertTrue(notAvailable.empty(),"Assert failed everything available");
		}
		else if(shop->getName()=="Bakers4less"){
			assertTrue(total-8.4<0.001,"Assert failed purchasing everything at Foodie1 is 8.4");
			assertTrue(!notAvailable.empty(),"Assert failed everything available");
		}
	}

}

void allTests() {
    shoppingListTests();
    shopDbTests();
    evalTests();
}
