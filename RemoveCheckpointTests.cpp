#include <iostream>
#include <cassert>

#include "RedBlackTree.h"


using namespace std;


void TestRemoveLeaf(){

	cout << "Testing Remove Leaf..." << endl;
	
	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(40);

	// removing root
	rbt.Remove(40);
	//cout << "rbt: " << rbt.ToPrefixString() << endl;
	assert(rbt.ToPrefixString() == "");
	//assert(rbt.root == nullptr);
	assert(rbt.Size() == 0);



	rbt.Insert(40);
	rbt.Insert(23);
	rbt.Remove(23);
	//cout << "rbt after: " << rbt.ToPrefixString() << endl;
	assert(rbt.ToPrefixString() == " B40 ");
	
	rbt.Insert(23);
	rbt.Insert(52);
	rbt.Remove(52);
	assert(rbt.ToPrefixString() == " B40 R23 ");


	rbt.Insert(52);
	rbt.Insert(15);
	rbt.Remove(15);
	cout << "rbt after: " << rbt.ToPrefixString() << endl;	
	//cout << "rbt after: " << rbt.ToInfixString() << endl;
	assert(rbt.ToPrefixString() == " B40 B23 B52 ");
	assert(rbt.Size() == 3);
	
	cout << "PASSED!" << endl << endl;
}


void SpecialTestOne(){
	cout << "Special Test One..." << endl;

	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(160);
	//cout << "rbt.Size(): " << to_string(rbt.Size()) << endl;
	assert(rbt->Size() == 1);
	rbt->Insert(388);
	assert(rbt->Size() == 2);
	rbt->Insert(434);
	assert(rbt->Size() == 3);
	rbt->Insert(88);
	assert(rbt->Size() == 4);
	rbt->Insert(79);
	assert(rbt->Size() == 5);
	assert(rbt->ToPrefixString() == " B388 B88 R79 R160 B434 ");

	//cout << "rbt: " << rbt.ToPrefixString() << endl;

	rbt->Remove(160);
	//cout << "\n\nrbt: " << rbt.ToPrefixString() << endl;
	rbt->Remove(388);
	//cout << "\n\nrbt: " << rbt.ToPrefixString() << endl;
	rbt->Remove(434);
	//cout << "\n\nrbt: " << rbt.ToPrefixString() << endl;
	rbt->Remove(88);
	//cout << "\n\nrbt: " << rbt.ToPrefixString() << endl;
	rbt->Remove(79);
	//cout << "\n\nrbt: " << rbt.ToPrefixString() << endl;

	assert(rbt->Size() == 0);
	delete rbt; // The supplied checkpoint allocates this tree with new.
	cout << "PASSED!" << endl << endl;
}



int main(){
	
	TestRemoveLeaf();
	SpecialTestOne();
	
	cout << "In Class Checkpoint PASSED!!" << endl;
	return 0;
}
