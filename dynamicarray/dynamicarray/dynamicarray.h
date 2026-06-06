#pragma once
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include<stdexcept>


struct remove_result {
	int* indices = nullptr;
	int count = 0;

	remove_result();
	~remove_result();
	remove_result(const remove_result& other);
	remove_result& operator=(const remove_result& other);
};


class DynamicArray {
	int size;
	int* data;
	int capacity;
	static const int mincapacity = 16;

	void resize(int nc);
public:
	DynamicArray();
	DynamicArray(const DynamicArray& a);

	~DynamicArray();


	int getsize() const;
	bool is_empty() const;
	int getcapacity() const;
	int at_index(int index) const;
	void push(int x);
	void insert(int index, int x);
	void prepend(int x);
	int pop();
	void del(int index);
	remove_result remove(int x);
	int find(int x) const;

	DynamicArray& operator=(const DynamicArray& a);
};


#endif
