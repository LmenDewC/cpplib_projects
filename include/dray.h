
#ifndef DRAY_HPP
#define DRAY_HPP

#include "type_shit"

template<typename T>
class dray {
private:
	T* buffer;
	unsigned long len;
	unsigned long cap;

public:

	// DEFAULT CONSTRUCTOR
	dray()
		: buffer(nullptr), len(0), cap(0) {}

	// VARIADIC CONSTRUCTOR
	template<typename... Args>
	dray(Args... values)
		: buffer(nullptr), len(0), cap(0) {

		static_assert(
			sizeof...(Args) > 0,
			"dray: empty initializer"
		);

		static_assert(
	(ts::is_conv<Args, T>{} && ...),
	"dray: incompatible element type"
 );

		reserve(sizeof...(Args));
		(push(values), ...);
	}

	// COPY CONSTRUCTOR
	dray(const dray& other)
		: buffer(nullptr), len(0), cap(0) {

		reserve(other.cap);

		for (unsigned long i = 0; i < other.len; i++)
			push(other.buffer[i]);
	}

	// MOVE CONSTRUCTOR
	dray(dray&& other)
		: buffer(other.buffer),
		  len(other.len),
		  cap(other.cap) {

		other.buffer = nullptr;
		other.len = 0;
		other.cap = 0;
	}

	// COPY ASSIGNMENT
	dray& operator=(const dray& other) {
		if (this == &other)
			return *this;

		dray temp(other);
		swap(temp);

		return *this;
	}

	// MOVE ASSIGNMENT
	dray& operator=(dray&& other) {
		if (this == &other)
			return *this;

		delete[] buffer;

		buffer = other.buffer;
		len = other.len;
		cap = other.cap;

		other.buffer = nullptr;
		other.len = 0;
		other.cap = 0;

		return *this;
	}

	// DESTRUCTOR
	~dray() {
		delete[] buffer;
	}

	// SWAP
	void swap(dray& other) {
		T* temp_buffer = buffer;
		unsigned long temp_len = len;
		unsigned long temp_cap = cap;

		buffer = other.buffer;
		len = other.len;
		cap = other.cap;

		other.buffer = temp_buffer;
		other.len = temp_len;
		other.cap = temp_cap;
	}

	// MEMORY ALLOCATION
	void reserve(unsigned long new_cap) {
		if (new_cap <= cap)
			return;

		T* new_buffer = new T[new_cap];

		for (unsigned long i = 0; i < len; i++)
			new_buffer[i] = buffer[i];

		delete[] buffer;

		buffer = new_buffer;
		cap = new_cap;
	}

	void resize(unsigned long new_size) {
		if (new_size > cap) {
			unsigned long new_cap = cap ? cap : 1;

			while (new_cap < new_size)
				new_cap *= 2;

			reserve(new_cap);
		}

		if (new_size > len) {
			for (unsigned long i = len; i < new_size; i++)
				buffer[i] = T();
		}

		len = new_size;
	}

	// INSERTION
	void push(T value) {
		if (len == cap)
			reserve(cap ? cap * 2 : 1);

		buffer[len++] = value;
	}

	void insert(unsigned long index, T value) {
		if (index > len)
			return;

		if (len == cap)
			reserve(cap ? cap * 2 : 1);

		for (unsigned long i = len; i > index; i--)
			buffer[i] = buffer[i - 1];

		buffer[index] = value;
		len++;
	}

	// REMOVAL
	bool pop() {
		if (!len)
			return false;

		--len;
		return true;
	}

	bool erase(unsigned long index) {
		if (index >= len)
			return false;

		for (unsigned long i = index; i + 1 < len; i++)
			buffer[i] = buffer[i + 1];

		--len;
		return true;
	}

	void clear() {
		len = 0;
	}

	// ELEMENT ACCESS
	T& operator[](unsigned long index) {
		return buffer[index];
	}

	const T& operator[](unsigned long index) const {
		return buffer[index];
	}

	T& front() {
		return buffer[0];
	}

	T& back() {
		return buffer[len - 1];
	}

	T* data() {
		return buffer;
	}

	const T* data() const {
		return buffer;
	}

	// INFORMATION
	unsigned long size() const {
		return len;
	}

	unsigned long capacity() const {
		return cap;
	}

	bool empty() const {
		return len == 0;
	}
};

#endif
