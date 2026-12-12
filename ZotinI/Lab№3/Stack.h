#pragma once

#include <iostream>
#include <stdexcept>

template <typename t>

class TStack {
private:
	t* pmem;
	size_t memsize;
	size_t datacount;
	int ind;
public:
	TStack(int size = 32) {
		if (size <= 0) {
			throw std::invalid_argument("Invalid size");
		}
		memsize = size;
		datacount = 0;
		ind = -1;
		pmem = new t[memsize];
		if (pmem == nullptr) {
			memsize = 0;
		}
	}

	TStack(const TStack<t>& other) {
		memsize = other.memsize;
		datacount = other.datacount;
		ind = other.ind;

		pmem = new t[memsize];
		if (pmem == nullptr) {
			memsize = 0;
			datacount = 0;
			ind = -1;
			std::cerr << "Memory allocation error";
		}
		for (size_t i = 0; i < datacount; ++i) {
			pmem[i] = other.pmem[i];
		}
	}

	TStack<t>& operator=(const TStack<t>& other) {
		if (this != &other) {
			memsize = other.memsize;
			datacount = other.datacount;
			ind = other.ind;

			t* nmem = new t[memsize];
			if (nmem == nullptr) {
				std::cerr << "Memory allocation error";
				return *this;
			}
			for (size_t i = 0; i < datacount; ++i) {
				nmem[i] = other.pmem[i];
			}

			delete[] pmem;
			pmem = nmem;
		}
		return *this;
	}

	bool empty() const {
		return (datacount == 0);
	}

	bool full() const {
		return (datacount == memsize);
	}

	size_t size() const {
		return datacount;
	}

	void push(const t& val) {
		if (full()) {
			memsize *= 2;
			t* nmem = new t[memsize];
			if (nmem == nullptr) {
				std::cerr << "Memory allocation error";
				return;
			}
			for (size_t i = 0; i < datacount; ++i) {
				nmem[i] = pmem[i];
			}
			delete[] pmem;
			pmem = nmem;
		}
		ind++;
		pmem[ind] = val;
		datacount++;
	}

	void pop() {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		ind--;
		datacount--;
	}

	t& top() {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		return pmem[ind];
	}
	const t& top() const {
		if (empty()) {
			throw std::out_of_range("Stack is empty");
		}
		return pmem[ind];
	}

	~TStack() {
		delete[] pmem;
	}
};