#include "dynamicarray.h"
#include<stdexcept>

remove_result::remove_result() {
	indices = nullptr;
	count = 0;
}

remove_result::~remove_result() {
	delete[] indices;
}

remove_result::remove_result(const remove_result& other) {
	count = other.count;

	if (count > 0) {
		indices = new int[count];

		for (int i = 0; i < count; i++) {
			*(indices + i) = *(other.indices + i);
		}
	}
	else {
		indices = nullptr;
	}
}

remove_result& remove_result::operator=(const remove_result& other) {
	if (this == &other) {
		return *this;
	}

	delete[] indices;

	count = other.count;

	if (count > 0) {
		indices = new int[count];

		for (int i = 0; i < count; i++) {
			*(indices + i) = *(other.indices + i);
		}
	}
	else {
		indices = nullptr;
	}

	return *this;
}

void DynamicArray::resize(int nc) {
	int* newdata = new int[nc];
	for (int i = 0;i < size;i++) {
		*(newdata + i) = *(data + i);
	}
	delete[] data;
	data = newdata;
	capacity = nc;
	
}

DynamicArray::DynamicArray() {
	data = new int[mincapacity];
	size = 0;
	capacity = mincapacity;
}

DynamicArray::DynamicArray(const DynamicArray& a) {
	data = new int[a.capacity];
	size = a.size;
	capacity = a.capacity;
	for (int i = 0;i < size;i++) {
		*(data + i) = *(a.data + i);
	}
}

DynamicArray::~DynamicArray() {
	delete[] data;
}

int DynamicArray::getsize() const {
	return size;
}

bool DynamicArray::is_empty() const {
	return size == 0;
}

int DynamicArray::getcapacity() const {
	return capacity;
}

int DynamicArray::at_index(int index) const {
	if (index >= size || index < 0) {
		throw std::out_of_range("Index out of range");
	}

	return *(data + index);
}

void DynamicArray::push(int x) {
	if (capacity<=size) {
		this->resize(capacity*2);
	}
	*(data + size) = x;
	size++;

}

void DynamicArray::insert(int index,int x) {
	if (index >size || index < 0) {
		throw std::out_of_range("Index out of range");
	}
	if (capacity <= size ) {
		this->resize(capacity * 2);
	}
	for (int i = size;i >index;i--) {
		*(data + i) = *(data + i - 1);
	}
	*(data + index) = x;
	size++;
}

void DynamicArray::prepend(int x) {
	this->insert(0, x);
}

int DynamicArray::pop() {
	if (this->is_empty()) {
		throw std::out_of_range("Array is empty");
	}
	int temp;
	temp = *(data + size - 1);
	size--;
	if (capacity>=4*size && capacity>=32) {
		this->resize(capacity / 2);
	}
	return temp;
}

void DynamicArray::del(int index) {
	if (index >= size || index < 0) {
		throw std::out_of_range("Index out of range");
	}
	for (int i = index;i < size-1;i++ ) {
		*(data + i) = *(data + i + 1);
	}
	size--;
	if (capacity >= 4 * size && capacity >= 32) {
		this->resize(capacity / 2);
	}
}

remove_result DynamicArray::remove(int x) {
	remove_result result;
	for (int i = 0;i < size;i++) {
		if (*(data + i) == x) {
			result.count++;
		}
	}
	if (result.count == 0) {
		return result;
	}

	result.indices = new int[result.count];
	int indexcount = 0;
	int write = 0;
	for (int read = 0;read < size;read++) {
		if (*(data + read) == x) {
			*(result.indices + indexcount) = read;
			indexcount++;
		}
		else {
			*(data + write) = *(data + read);
			write++;
		}
	}
	size = write;
	if (capacity >= 4 * size && capacity >= 32) {
		this->resize(capacity / 2);
	}
	return result;
}

int DynamicArray::find(int x) const{
	for (int i = 0;i < size;i++) {
		if (*(data+i)==x) {
			return i;
		}
	}
	return -1;
}

DynamicArray& DynamicArray::operator=(const DynamicArray& a) {
	if (this == &a) return *this;
	int* newdata = new int[a.capacity];
	for (int i = 0; i < a.size; i++) {
		*(newdata + i) = *(a.data + i);
	}
	delete[] this->data;
	this->data = newdata;
	this->size = a.size;
	this->capacity = a.capacity;
	return *this;
}
