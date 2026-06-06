#include "dynamicarray.h"
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

void check_bool(const string& name, bool actual, bool expected) {
	cout << (actual == expected ? "PASS: " : "FAIL: ") << name
		<< " | expected=" << expected
		<< ", actual=" << actual << endl;
}

void check_int(const string& name, int actual, int expected) {
	cout << (actual == expected ? "PASS: " : "FAIL: ") << name
		<< " | expected=" << expected
		<< ", actual=" << actual << endl;
}

void check_throw_at(const string& name, const DynamicArray& arr, int index) {
	try {
		arr.at_index(index);
		cout << "FAIL: " << name << " | expected exception" << endl;
	}
	catch (const out_of_range&) {
		cout << "PASS: " << name << " | caught out_of_range" << endl;
	}
}

void check_throw_pop(const string& name, DynamicArray& arr) {
	try {
		arr.pop();
		cout << "FAIL: " << name << " | expected exception" << endl;
	}
	catch (const out_of_range&) {
		cout << "PASS: " << name << " | caught out_of_range" << endl;
	}
}

void check_throw_del(const string& name, DynamicArray& arr, int index) {
	try {
		arr.del(index);
		cout << "FAIL: " << name << " | expected exception" << endl;
	}
	catch (const out_of_range&) {
		cout << "PASS: " << name << " | caught out_of_range" << endl;
	}
}

void check_throw_insert(const string& name, DynamicArray& arr, int index, int value) {
	try {
		arr.insert(index, value);
		cout << "FAIL: " << name << " | expected exception" << endl;
	}
	catch (const out_of_range&) {
		cout << "PASS: " << name << " | caught out_of_range" << endl;
	}
}

void print_array(const string& name, const DynamicArray& arr) {
	cout << name << ": ";
	for (int i = 0; i < arr.getsize(); i++) {
		cout << arr.at_index(i);
		if (i + 1 < arr.getsize()) {
			cout << " ";
		}
	}
	cout << endl;
}

int main() {
	cout << "===== DynamicArray tests =====" << endl;

	// Test initial state.
	DynamicArray empty;
	check_int("initial size", empty.getsize(), 0);
	check_int("initial capacity", empty.getcapacity(), 16);
	check_bool("initial is_empty", empty.is_empty(), true);
	check_int("find in empty array", empty.find(10), -1);

	// Test exception paths on an empty array and invalid indexes.
	check_throw_at("at_index(0) on empty array", empty, 0);
	check_throw_at("at_index(-1) on empty array", empty, -1);
	check_throw_pop("pop on empty array", empty);
	check_throw_del("del(0) on empty array", empty, 0);
	check_throw_insert("insert(-1, 10)", empty, -1, 10);
	check_throw_insert("insert(1, 10) on empty array", empty, 1, 10);

	// Test push, at_index, size, capacity, and automatic growth.
	DynamicArray arr;
	for (int i = 0; i < 16; i++) {
		arr.push(i);
	}
	check_int("size after pushing 16 items", arr.getsize(), 16);
	check_int("capacity before overflow", arr.getcapacity(), 16);
	check_int("at_index(0)", arr.at_index(0), 0);
	check_int("at_index(15)", arr.at_index(15), 15);

	arr.push(16);
	check_int("size after pushing 17th item", arr.getsize(), 17);
	check_int("capacity after growing", arr.getcapacity(), 32);
	check_int("at_index(16)", arr.at_index(16), 16);
	check_throw_at("at_index(size)", arr, arr.getsize());

	// Test insert in the middle, at the front, and at the end.
	DynamicArray ins;
	for (int i = 0; i < 5; i++) {
		ins.push(i);
	}
	ins.insert(2, 99);
	ins.prepend(-1);
	ins.insert(ins.getsize(), 100);
	print_array("insert/prepend result", ins);
	check_int("insert result size", ins.getsize(), 8);
	check_int("insert middle value", ins.at_index(3), 99);
	check_int("prepend value", ins.at_index(0), -1);
	check_int("insert at end value", ins.at_index(7), 100);

	// Test pop return value and size update.
	check_int("pop returns last value", ins.pop(), 100);
	check_int("size after pop", ins.getsize(), 7);
	check_int("last value after pop", ins.at_index(ins.getsize() - 1), 4);

	// Test delete at front, middle, and end.
	DynamicArray deltest;
	for (int i = 0; i < 6; i++) {
		deltest.push(i);
	}
	deltest.del(0);
	deltest.del(2);
	deltest.del(deltest.getsize() - 1);
	print_array("delete result", deltest);
	check_int("delete result size", deltest.getsize(), 3);
	check_int("delete result index 0", deltest.at_index(0), 1);
	check_int("delete result index 1", deltest.at_index(1), 2);
	check_int("delete result index 2", deltest.at_index(2), 4);
	check_throw_del("del(size)", deltest, deltest.getsize());
	check_throw_del("del(-1)", deltest, -1);

	// Test find returns the first match, or -1 when missing.
	DynamicArray findtest;
	findtest.push(3);
	findtest.push(7);
	findtest.push(3);
	findtest.push(9);
	check_int("find existing value", findtest.find(3), 0);
	check_int("find another existing value", findtest.find(9), 3);
	check_int("find missing value", findtest.find(100), -1);

	// Test remove deletes all matching values and returns original indexes.
	DynamicArray rem;
	rem.push(5);
	rem.push(1);
	rem.push(5);
	rem.push(5);
	rem.push(2);
	rem.push(5);
	remove_result removed = rem.remove(5);
	check_int("remove count", removed.count, 4);
	check_int("remove index 0", *(removed.indices + 0), 0);
	check_int("remove index 1", *(removed.indices + 1), 2);
	check_int("remove index 2", *(removed.indices + 2), 3);
	check_int("remove index 3", *(removed.indices + 3), 5);
	print_array("array after remove(5)", rem);
	check_int("size after remove(5)", rem.getsize(), 2);
	check_int("remaining value 0", rem.at_index(0), 1);
	check_int("remaining value 1", rem.at_index(1), 2);

	remove_result not_found = rem.remove(123);
	check_int("remove missing count", not_found.count, 0);
	check_bool("remove missing indices is nullptr", not_found.indices == nullptr, true);

	// Test shrinking from capacity 32 back to 16.
	DynamicArray shrink;
	for (int i = 0; i < 17; i++) {
		shrink.push(i);
	}
	check_int("capacity before shrinking", shrink.getcapacity(), 32);
	while (shrink.getsize() > 8) {
		shrink.pop();
	}
	check_int("size after shrinking pops", shrink.getsize(), 8);
	check_int("capacity after shrinking", shrink.getcapacity(), 16);

	// Test copy constructor creates an independent copy.
	DynamicArray original;
	original.push(10);
	original.push(20);
	DynamicArray copied = original;
	original.push(30);
	check_int("copy size remains independent", copied.getsize(), 2);
	check_int("copy value 0", copied.at_index(0), 10);
	check_int("copy value 1", copied.at_index(1), 20);
	check_int("original size after push", original.getsize(), 3);

	// Test assignment operator and self-assignment.
	DynamicArray assigned;
	assigned.push(1);
	assigned = original;
	original.del(0);
	check_int("assigned size remains independent", assigned.getsize(), 3);
	check_int("assigned value 0", assigned.at_index(0), 10);
	check_int("assigned value 2", assigned.at_index(2), 30);
	assigned = assigned;
	check_int("self assignment keeps size", assigned.getsize(), 3);
	check_int("self assignment keeps value", assigned.at_index(1), 20);

	cout << "===== Tests finished =====" << endl;
	return 0;
}
