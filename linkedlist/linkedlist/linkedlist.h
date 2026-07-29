#pragma once
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

struct Node {
	int data;
	Node* next;
	Node(int val) : data(val), next(nullptr) {}
};

class linkedlist {
	int size;
	Node* head;

public:
	linkedlist();
	
	~linkedlist();
	linkedlist(const linkedlist& other);
	int getsize() const;
	bool empty() const;
	int value_at(int index) const;
	void push_front(int x);
	int pop_front();
	void push_back(int x);
	int pop_back();
	int front() const;
	int back() const;
	void insert(int index,int value);
	void erase(int index);
	bool remove_value(int x);
	linkedlist& operator=(const linkedlist& other);
};


#endif