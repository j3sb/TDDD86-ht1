#include "MyVector.h"

using namespace std;

int main(){
	MyVector<int> test = MyVector<int>();

	test.push_back(1);
	test.push_back(2);
	test.push_back(3);
	test.push_back(4);
	test.push_back(5);
	test.push_back(6);
	test.push_back(7);
	test.push_back(8);
	test.push_back(9);
	test.push_back(0);
	test.push_back(10);
	test.push_back(211);
	test.push_back(322);
	test.push_back(23);
	
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	test.pop_back();
	return 0;
}