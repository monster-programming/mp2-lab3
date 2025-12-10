#pragma once

template<class T>
class stack {
	size_t sz;
	T* pMem;
	int curr;

public:
	stack(size_t _sz) : sz(_sz), curr(-1) {
		pMem = new T[sz];
	}

	stack(const stack& s) {
		sz = s.sz;
		curr = s.curr;
		pMem = new T[sz];

		for (size_t i = 0; i <= curr; i++) {
			pMem[i] = s.pMem[i];
		}
	}

	~stack() {
		delete[] pMem;
	}

	void push(const T& val) {
		if (curr == sz - 1) throw - 1;
		pMem[++curr] = val;
	}

	T pop() {
		if (curr < 0) throw - 1;

		return pMem[curr--];
	}

	T& top() {
		if (curr < 0) throw - 1;

		return pMem[curr];
	}

	bool isEmpty() {
		return curr < 0;
	}

	stack& operator=(const stack& s) {
		if (this == &s) return *this;

		delete[] pMem;

		sz = s.sz;
		curr = s.curr;
		pMem = new T[sz];

		for (size_t i = 0; i <= curr; i++) {
			pMem[i] = s.pMem[i];
		}

		return *this;
	}

};
