
#ifndef INIT_LIST_HPP
#define INIT_LIST_HPP

template<typename T>
class init_list{
private:
	const T* data;
	unsigned long len;

public:
	constexpr init_list(const T* ptr,unsigned long size)
		: data(ptr), len(size) {}

	constexpr const T* begin() const {
		return data;
	}

	constexpr const T* end() const {
		return data + len;
	}

	constexpr unsigned long size() const {
		return len;
	}

	constexpr const T& operator[](unsigned long index) const {
		return data[index];
	}
};

#endif