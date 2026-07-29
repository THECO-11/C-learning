#include"linkedlist.h"
#include <stdexcept>
linkedlist::linkedlist() {
	size = 0;
	head = nullptr;
};

linkedlist::~linkedlist() {
	Node* current = head;
	while (current != nullptr) {
		Node* next = current->next;
		delete current;
		current = next;
	}
};

linkedlist::linkedlist(const linkedlist& other) : head(nullptr), size(0) {
	Node* otherCur = other.head;
	while (otherCur != nullptr) {
		push_back(otherCur->data);
		otherCur = otherCur->next;
	}
}



int linkedlist::getsize() const {
	return size;
};

bool linkedlist::empty() const {
	return size == 0;
};

int linkedlist::value_at(int index) const {
	if (index < 0 || index>size-1) {
		throw std::out_of_range("out of range");

	}
	Node* current = head;
	for (int i = 0;i < index;i++) {
		current = current->next;
	}
	return current->data;
};

void linkedlist::push_front(int x) {
	if (head == nullptr) {
		head = new Node(x);
		size++;
		return;
	}
	Node* new_node = new Node(x);
	new_node->next = head;
	head = new_node;
	size++;
};

int linkedlist::pop_front() {
	if (empty()) {
		throw std::out_of_range("list is empty");

	}
	Node* temp = head;
	int value = head->data;
	head = head->next;
	size--;
	delete temp;
	return value;
};

void linkedlist::push_back(int x) {
	if (head==nullptr) {
		head = new Node(x);
		size++;
		return;
	}
	Node* current = head;
	for (int i = 0;i < size-1;i++) {
		current = current->next;
	}
	current->next = new Node(x);
	size++;
};

int linkedlist::pop_back() {
	if (empty()) {
		throw std::out_of_range("list is empty");

	}
	Node* current = head;
	if (size==1) {
		int value = head->data;	
		delete head;
		head = nullptr;
		size--;
		return value;
	}
	
	for (int i = 0;i < size-2;i++) {
		current = current->next;
	}
	int vaule = current->next->data;
	delete current->next;
	current->next = nullptr;
	size--;
	return vaule;
};

int linkedlist::front() const {
	if (empty()) {
		throw std::out_of_range("list is empty");

	}
	return head->data;
};

int linkedlist::back() const {
	if (empty()) {
		throw std::out_of_range("list is empty");

	}
	Node* current = head;
	for (int i = 0;i < size - 1;i++) {
		current = current->next;
	}
	return current->data;
};

void linkedlist::insert(int index, int value) {
	if (index < 0 || index > size ) {
		throw std::out_of_range("out of range");
		
	}
	if (size==0 || index == size) {
		push_back(value);
		return;
	}
	if (index==0) {
		push_front(value);
		return;
	}
	Node* current = head;
	for (int i = 0;i < index-1 ;i++) {
		current = current->next;
	}
	Node* new_node = new Node(value);
	new_node->next = current->next;
	current->next = new_node;
	size++;
};

void linkedlist::erase(int index) {
	if (index < 0 || index > size - 1) {
		throw std::out_of_range("out of range");

	}
	if(index==0){
		pop_front();
		return;
	}
	Node* current = head;
	for (int i = 0;i < index-1;i++) {
		current = current->next;
	}
	Node* temp = current->next;
	current->next = current->next->next;
	delete temp;
	size--;
};

bool linkedlist::remove_value(int x) {
	if (empty()) {
		return false;
	}
	Node* current = head;
	for (int i = 0;i < size ;i++) {
		
		if (current->data==x) {
			erase(i);
			return true;
		}
		current = current->next;
	}
	return false;
};

linkedlist& linkedlist::operator=(const linkedlist& other) {
	if (this == &other) return *this;

	Node* current = head;
	while (current != nullptr) {
		Node* next = current->next;
		delete current;
		current = next;
	}

	head = nullptr;
	size = 0;
	Node* otherCur = other.head;
	while (otherCur != nullptr) {
		push_back(otherCur->data);
		otherCur = otherCur->next;
	}

	return *this;
};


