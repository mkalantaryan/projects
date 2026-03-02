#include <iostream>
#include <exception>

template <typename T>
class Vector {
public:
	Vector()
		: m_data(nullptr)
		, m_size(0)
		, m_capacity(0) {}
	Vector(int a) : m_size(a), m_capacity(a) {
		m_data = new T[m_capacity]{};
	}
	Vector(const Vector& other) : m_size(other.m_size), m_capacity(other.m_capacity) {
		m_data = new T[m_capacity];
		for (int i = 0; i < m_size; i++) {
			m_data[i] = other.m_data[i];
		}
	}
	Vector& operator=(const Vector& other) {
		if (this != &other) {
			delete[] m_data;
			m_size = other.m_size;
			m_capacity = other.m_capacity;
			m_data = new T[m_capacity];
			for (int i = 0; i < m_size; i++) {
				m_data[i] = other.m_data[i];
			}
		}
		return *this;
	}
	Vector(Vector&& other) noexcept
		: m_data(other.m_data)
		, m_size(other.m_size)
		, m_capacity(other.m_capacity) {

		other.m_data = nullptr;
		other.m_size = 0;
		other.m_capacity = 0;
	}
	Vector& operator=(Vector&& other) noexcept {
		if (this != &other) {
			delete[] m_data;

			m_data = other.m_data;
			m_size = other.m_size;
			m_capacity = other.m_capacity;

			other.m_data = nullptr;
			other.m_size = 0;
			other.m_capacity = 0;
		}
		return *this;
	}
	~Vector() {
		delete[] m_data;
	}

	void push_back(const T& value) {
		if (m_size == m_capacity) {
			int newCapacity;
			if (m_capacity == 0) {
				newCapacity = 1;
			}
			else {
				newCapacity = m_capacity * 2;
			}
			T* newData = new T[newCapacity];
			for (int i = 0; i < m_size; i++) {
				newData[i] = m_data[i];
			}
			delete[] m_data;
			m_data = newData;
			m_capacity = newCapacity;
		}
		m_data[m_size] = value;
		m_size++;
	}
	void push_back(T&& value) {
		if (m_size == m_capacity) {
			int newCap;
			if (m_capacity == 0) {
				newCap = 1;
			}
			else {
				newCap = m_capacity * 2;
			}
			T* newData = new T[newCap];
			for (int i = 0; i < m_size; i++) {
				newData[i] = std::move(m_data[i]);
			}
			delete[] m_data;
			m_data = newData;
			m_capacity = newCap;
		}
		m_data[m_size] = std::move(value);
		m_size++;
	}
	void resize(int newSize) {
		if (newSize == m_size) return;
		if (newSize < 0) {
			throw std::invalid_argument("negative size");
		}
		if (newSize < m_size) {
			m_size = newSize;
		}
		else if (newSize > m_size) {
			if (newSize > m_capacity) {
				reserve(newSize);
			}
			for (int i = m_size; i < newSize; i++) {
				m_data[i] = T();
			}
			m_size = newSize;
		}
	}
	void resize(int newSize, const T& value) {
		if (newSize == m_size) return;
		if (newSize < 0) {
			throw std::invalid_argument("negative size");
		}
		if (newSize < m_size) {
			m_size = newSize;
		}
		else if (newSize > m_size) {
			if (newSize > m_capacity) {
				reserve(newSize);
			}
			for (int i = m_size; i < newSize; i++) {
				m_data[i] = value;
			}
			m_size = newSize;
		}
	}
	void pop_back() {
		if (m_size == 0) {
			throw std::out_of_range("vector is empty");
		}
		m_size--;
	}
	int size() const noexcept {
		return m_size;
	}
	int capacity() const noexcept{
		return m_capacity;
	}
	T& operator[](int index) {
		return m_data[index];
	}

	const T& operator[](int index) const {
		return m_data[index];
	}
	T& at(int index) {
		if (index < 0 || index >= m_size) {
			throw std::out_of_range("error: index is out of range");
		}
		return m_data[index];
	}

	const T& at(int index) const {
		if (index < 0 || index >= m_size) {
			throw std::out_of_range("error: index is out of range");
		}
		return m_data[index];
	}
	T& front() {
		if (m_size == 0) {
			throw std::out_of_range("Vector is empty");
		}
		return m_data[0];
	}

	const T& front() const {
		if (m_size == 0) {
			throw std::out_of_range("Vector is empty");
		}
		return m_data[0];
	}

	T& back() {
		if (m_size == 0) {
			throw std::out_of_range("Vector is empty");
		}
		return m_data[m_size - 1];
	}

	const T& back() const {
		if (m_size == 0) {
			throw std::out_of_range("Vector is empty");
		}
		return m_data[m_size - 1];
	}
	T* data() noexcept {
		return m_data;
	}
	const T* data() const noexcept {
		return m_data;
	}

	void clear() noexcept {
		m_size = 0;
	}
	bool empty() const noexcept{
		return m_size == 0;
	}
	void reserve(int newCap) {
		if (newCap <= m_capacity) return;
		if (newCap < 0) {
			throw std::invalid_argument("error: negative capacity");
		}
		T* newData = new T[newCap];
		for (int i = 0; i < m_size; i++) {
			newData[i] = m_data[i];
		}
		delete[] m_data;
		m_data = newData;
		m_capacity = newCap;
	}

	void shrink_to_fit() {
		if (m_capacity == m_size) return;
		if (m_size == 0) {
			delete[] m_data;
			m_data = nullptr;
			m_capacity = 0;
			return;
		}
		T* newData = new T[m_size];
		for (int i = 0; i < m_size; i++) {
			newData[i] = m_data[i];
		}
		delete[] m_data;
		m_data = newData;
		m_capacity = m_size;
	}
	void swap(Vector& other) noexcept {
		std::swap(m_size, other.m_size);
		std::swap(m_capacity, other.m_capacity);
		std::swap(m_data, other.m_data);
	}
private:
	T* m_data;
	int m_size;
	int m_capacity;
};

int main() {
	Vector<int> v;

	v.push_back(1);
	v.push_back(5);

}
