#include<iostream>
using namespace std;

class MyVector
{
	int* arr;
	int size;
public:
	MyVector() { arr = nullptr; size = 0; }
	
	MyVector(int s)
	{
		size = s;
		arr = new int[size] {0};
	}
	
	// Конструктор копирования
	MyVector(const MyVector& other)
	{
		size = other.size;
		arr = new int[size];
		for (int i = 0; i < size; i++)
		{
			arr[i] = other.arr[i];
		}
	}
	
	// Оператор присваивания
	MyVector& operator=(const MyVector& other)
	{
		if (this != &other)
		{
			delete[] arr;
			size = other.size;
			arr = new int[size];
			for (int i = 0; i < size; i++)
			{
				arr[i] = other.arr[i];
			}
		}
		return *this;
	}
	
	~MyVector()
	{
		delete[] arr;
		size = 0;
	}
	
	void Init()
	{
		for (int i = 0; i < size; i++)
		{
			arr[i] = rand() % 50;
		}
	}
	
	void Print()
	{
		for (int i = 0; i < size; i++)
		{
			cout << arr[i] << "\t";
		}
		cout << endl;
	}
	
	int GetSize() const
	{
		return size;
	}
	
	int operator[](int index) const
	{
		return arr[index];
	}
	
	// Оператор вызова функции
	void operator() ()
	{
		for (int i = 0; i < size; i++)
		{
			cout << arr[i] << "\t";
		}
		cout << endl;
	}
	
	void operator() (int a)
	{
		for (int i = 0; i < size; i++)
		{
			arr[i] += a;
		}
	}
	
	void Input()
	{
		cout << "Введите " << size << " элементов: " << endl;
		for (int i = 0; i < size; i++)
		{
			cout << "arr[" << i << "] = ";
			cin >> arr[i];
		}
	}
	
	void Reverse()
	{
		for(int i = size-1; i >= 0; i--)
		{
			cout << arr[i] << "\t";
		}
		cout << endl;
	}
	
	// Оператор сложения (число + вектор)
	friend MyVector operator+(int value, const MyVector& vec)
	{
		MyVector result(vec.size);
		for (int i = 0; i < vec.size; i++)
		{
			result.arr[i] = vec.arr[i] + value;
		}
		return result;
	}
	
	// Оператор декремента (префиксный) -- удаление первого элемента
	MyVector& operator--()
	{
		if (size > 0)
		{
			int* newArr = new int[size - 1];
			for (int i = 0; i < size - 1; i++)
			{
				newArr[i] = arr[i + 1];
			}
			delete[] arr;
			arr = newArr;
			size--;
		}
		return *this;
	}
	
	// Оператор декремента (постфиксный)
	MyVector operator--(int)
	{
		MyVector temp(*this);
		--(*this);
		return temp;
	}
};

int main()
{
	MyVector obj(10);
	
	cout << "Инициализация вектора:" << endl;
	for (int i = 0; i < obj.GetSize(); i++)
	{
		cout << obj[i] << "\t";
	}
	cout << endl;
	
	obj.Init();
	cout << "После Init():" << endl;
	obj();
	
	obj(10);
	cout << "После obj(10):" << endl;
	obj(); 

	MyVector obj2 = 5 + obj; 
	cout << "obj2 = 5 + obj:" << endl;
	obj2();
	--obj2; 
	cout << "После --obj2 (удален первый элемент):" << endl;
	obj2();
	cout << "Новый размер: " << obj2.GetSize() << endl;
	
	return 0;
}