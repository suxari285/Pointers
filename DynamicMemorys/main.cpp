//DynamicMemory
#include<iostream>
using std::cin;
using std::cout;
using std::endl;

#define tab "\t"

int** Allocate(const int rows, const int cols);
void Clear(int** arr, const int rows);

void FillRand(int arr[], const int n, int minRand = 0, int maxRand = 100);
void FillRand(int** arr, const int ROWS, const int COLS);

void Print(int arr[], const int n);
void Print(int** arr, const int ROWS, const int COLS);

int* push_back(int arr[], int& n, int value);
int* push_front(int arr[], int& n, int value);
int* insert(int arr[], int& n, int index, int value);

int* pop_back(int arr[], int& n);
int* pop_front(int arr[], int& n);
int* erase(int arr[], int& n, int index);

template<typename T>T** push_row_back(T** arr, int& rows, const int cols);
template<typename T>T** push_row_front(T** arr, int& rows, const int cols);
template<typename T>void insert_row(T**& arr, int row_index, int& rows, const int cols);

template<typename T>T** pop_row_back(T** arr, int& rows, const int cols);
template<typename T>T** pop_row_front(T** arr, int& rows, const int cols);
template<typename T>void erase_row(T**& arr, int row_index, int& rows, const int cols);

template<typename T>void push_col_back(T** arr, const int rows, int& cols);
template<typename T>void push_col_front(T** arr, const int rows, int& cols);
template<typename T>void insert_col(T** arr, int col_index, const int rows, int& cols);

void pop_col_back(int** arr, const int rows, int& cols);
void pop_col_front(int** arr, const int rows, int& cols);
template<typename T>void erase_col(T** arr, int col_index, const int rows, int& cols);

//#define DYNAMIC_MEMORY_1
#define DYNAMIC_MEMORY_2

void main()
{
	setlocale(LC_ALL, "");
#ifdef DYNAMIC_MEMORY_1
	int n;
	int value;
	int index;
	cout << "Введите размер массива: "; cin >> n;
	int* arr = new int[n];
	FillRand(arr, n);
	Print(arr, n);
	cout << "Введите добавляемое значение: "; cin >> value;
	arr = push_back(arr, n, value);
	Print(arr, n);
	cout << "Введите добавляемое значение: "; cin >> value;
	arr = push_front(arr, n, value);
	Print(arr, n);
	cout << "Введите добавляемое значение: "; cin >> value;
	cout << "Введите индекс: "; cin >> index;
	arr = insert(arr, n, index, value);
	Print(arr, n);
	arr = pop_back(arr, n);
	Print(arr, n);
	arr = pop_front(arr, n);
	Print(arr, n);
	arr = erase(arr, n, index);
	Print(arr, n);
	delete[] arr;
#endif

#ifdef DYNAMIC_MEMORY_2
	int col_index;
	int row_index;
	int rows;
	int cols;
	cout << "Введите количество строк: "; cin >> rows;
	cout << "Введите количество элементов строки: "; cin >> cols;

	int** arr = Allocate(rows, cols);

	FillRand(arr, rows, cols);
	Print(arr, rows, cols);
	//2DDA - Two-Dimensional Dynamic Array
	arr = push_row_back(arr, rows, cols);
	FillRand(arr[rows - 1], cols, 100, 1000);
	Print(arr, rows, cols);
	arr = push_row_front(arr, rows, cols);
	FillRand(arr[0], cols, 100, 1000);
	Print(arr, rows, cols);
	cout << "Введите индекс: "; cin >> row_index;
	insert_row(arr, row_index, rows, cols);
	Print(arr, rows, cols);

	arr = pop_row_back(arr, rows, cols);
	Print(arr, rows, cols);
	arr = pop_row_front(arr, rows, cols);
	Print(arr, rows, cols);
	cout << "Введите индекс: "; cin >> row_index;
	erase_row(arr, row_index, rows, cols);
	Print(arr, rows, cols);

	push_col_back(arr, rows, cols);
	Print(arr, rows, cols);
	push_col_front(arr, rows, cols);
	Print(arr, rows, cols);
	cout << "Введите индекс: "; cin >> col_index;
	insert_col(arr, col_index, rows, cols);
	pop_col_back(arr, rows, cols);
	Print(arr, rows, cols);
	pop_col_front(arr, rows, cols);
	Print(arr, rows, cols);
	Print(arr, rows, cols);
	cout << "Введите индекс: "; cin >> col_index;
	erase_col(arr, col_index, rows, cols);
	Print(arr, rows, cols);


	Clear(arr, rows);
#endif // DYNAMIC_MEMORY_2

}

int** Allocate(const int rows, const int cols)
{
	int** arr = new int* [rows];
	for (int i = 0; i < rows; i++)
	{
		arr[i] = new int[cols];
	}
	return arr;
}
void Clear(int** arr, const int rows)
{
	for (int i = 0; i < rows; i++)
	{
		delete[] arr[i];
	}
	delete[] arr;
}

void FillRand(int arr[], const int n, int minRand, int maxRand)
{
	for (int i = 0; i < n; i++)
	{
		arr[i] = rand() % (maxRand - minRand) + minRand;
	}
}
void FillRand(int** arr, const int ROWS, const int COLS)
{
	for (int i = 0; i < ROWS; i++)
	{
		for (int j = 0; j < COLS; j++)
		{
			arr[i][j] = rand() % 100;
		}
	}
}

void Print(int** arr, const int ROWS, const int COLS)
{
	for (int i = 0; i < ROWS; i++)
	{
		for (int j = 0; j < COLS; j++)
		{
			cout << arr[i][j] << tab;
		}
		cout << endl;
	}
	cout << endl;
}
void Print(int arr[], const int n)
{
	for (int i = 0; i < n; i++)
	{
		cout << *(arr + i) << tab;
	}
	cout << endl;
	cout << endl;
}

int* push_back(int arr[], int& n, int value)
{
	int* buffer = new int[n + 1];
	for (int i = 0; i < n; i++)
	{
		buffer[i] = arr[i];
	}
	delete[] arr;
	arr = buffer;
	arr[n] = value;
	n++;
	return arr;
}
int* push_front(int arr[], int& n, int value)
{
	int* buffer = new int[n + 1];
	buffer[0] = value;
	for (int i = 0; i < n; ++i)
	{
		buffer[i + 1] = arr[i];
	}
	delete[] arr;
	arr = buffer;
	n++;
	return arr;
}
int* insert(int arr[], int& n, int index, int value)
{
	int* buffer = new int[n + 1];
	for (int i = 0; i < index; ++i)
	{
		buffer[i] = arr[i];
	}
	buffer[index] = value;
	for (int i = index; i < n; ++i) {
		buffer[i + 1] = arr[i];
	}
	delete[] arr;
	arr = buffer;
	n++;
	return arr;
}

int* pop_back(int arr[], int& n)
{
	int* buffer = new int[n - 1];
	for (int i = 0; i < n - 1; ++i) {
		buffer[i] = arr[i];
	}
	delete[] arr;
	arr = buffer;
	--n;
	return arr;
}
int* pop_front(int arr[], int& n)
{
	int* buffer = new int[n - 1];
	for (int i = 0; i < n - 1; ++i) {
		buffer[i] = arr[i + 1];
	}
	delete[] arr;
	arr = buffer;
	--n;
	return arr;
}
int* erase(int arr[], int& n, int index)
{
	int* buffer = new int[n - 1];

	// Копируем элементы до удаляемого индекса
	for (int i = 0; i < index; ++i) {
		buffer[i] = arr[i];
	}

	// Сдвигаем все элементы после удаляемого на одну позицию
	for (int i = index + 1; i < n; ++i) {
		buffer[i - 1] = arr[i];
	}

	delete[] arr;           // Освобождаем память старого массива
	arr = buffer;           // Назначаем новый массив
	--n;                    // Уменьшаем размер массива

	return arr;
}

template<typename T>T** push_row_back(T** arr, int& rows, const int cols)
{
	//1) Создаем новый массив указателей:
	T** buffer = new T * [rows + 1];

	//2) Копируем адреса строк из исходного массива в новый массив указателей:
	for (T i = 0; i < rows; i++)buffer[i] = arr[i];

	//3) Удаляем исходный массив указателей:
	delete[] arr;

	//4) Выделяем память под добавляемую строку:
	buffer[rows] = new T[cols]{};

	//5) После добавления строки количество строк увелчивается на одну:
	rows++;

	//6) Вовращаем новый массив указателей:
	return buffer;
}
template<typename T>T** push_row_front(T** arr, int& rows, const int cols)
{
	T** buffer = new T * [rows + 1];
	for (T i = 0; i < rows; i++)buffer[i + 1] = arr[i];
	delete[] arr;
	buffer[0] = new T[cols]{};
	rows++;
	return buffer;
}
template<typename T>void insert_row(T**& arr, int row_index, int& rows, const int cols)
{
	T** buffer = new T * [rows + 1];

	for (int i = 0; i <= rows; ++i)
	{
		if (i < row_index)
		{
			buffer[i] = arr[i];
		}
		else if (i > row_index)
		{
			buffer[i] = arr[i - 1];
		}
		else
		{
			buffer[i] = new T[cols]{};
		}
	}

	delete[] arr;
	arr = buffer;
	rows++;
}

template<typename T>T** pop_row_back(T** arr, int& rows, const int cols)
{
	T** buffer = new T * [--rows];
	for (T i = 0; i < rows; i++)buffer[i] = arr[i];
	delete[] arr[rows];
	delete[] arr;
	return buffer;
}
template<typename T>T** pop_row_front(T** arr, int& rows, const int cols)
{
	T** buffer = new T * [--rows];
	for (int i = 0; i < rows; ++i)
	{
		buffer[i] = arr[i + 1];
	}
	delete[] arr[0];
	delete[] arr;
	return buffer;
}
template<typename T>void erase_row(T**& arr, int row_index, int& rows, const int cols)
{
	T** buffer = new T * [rows - 1];
	for (int i = 0; i < row_index; ++i)
	{
		buffer[i] = arr[i];
	}
	for (int i = row_index + 1; i < rows; ++i)
	{
		buffer[i - 1] = arr[i];
	}
	delete[] arr[row_index];
	delete[] arr;
	arr = buffer;
	--rows;
}

template<typename T>void push_col_back(T** arr, const int rows, int& cols)
{
	for (T i = 0; i < rows; i++)
	{
		T* buffer = new T[cols + 1]{};
		for (T j = 0; j < cols; j++)buffer[j] = arr[i][j];
		delete[] arr[i];
		arr[i] = buffer;
	}
	cols++;
}
template<typename T>void push_col_front(T** arr, const int rows, int& cols)
{
	cols++;
	for (int i = 0; i < rows; ++i)
	{
		T* buffer = new T[cols]{};
		buffer[0] = 0;
		for (int j = 0; j < cols - 1; ++j)
		{
			buffer[j + 1] = arr[i][j];
		}
		delete[] arr[i];
		arr[i] = buffer;
	}
}
template<typename T>void insert_col(T** arr, int col_index, const int rows, int& cols)
{
	for (int i = 0; i < rows; ++i)
	{
		T* buffer = new T[cols + 1]{};
		for (int j = 0; j < col_index; ++j)
		{
			buffer[j] = arr[i][j];
		}
		buffer[col_index] = {};
		for (int j = col_index; j < cols; ++j)
		{
			buffer[j + 1] = arr[i][j];
		}
		delete[] arr[i];
		arr[i] = buffer;
	}
	cols++;
}

void pop_col_back(int** arr, const int rows, int& cols)
{
	cols--;
	for (int i = 0; i < rows; i++)
	{
		int* buffer = new int[cols] {};
		for (int j = 0; j < cols; j++)buffer[j] = arr[i][j];
		delete[] arr[i];
		arr[i] = buffer;
	}
}
void pop_col_front(int** arr, const int rows, int& cols)
{
	cols--;
	for (int i = 0; i < rows; ++i)
	{
		int* buffer = new int[cols] {};
		for (int j = 0; j < cols; ++j)
		{
			buffer[j] = arr[i][j + 1];
		}
		delete[] arr[i];
		arr[i] = buffer;
	}
}
template<typename T>void erase_col(T** arr, int col_index, const int rows, int& cols)
{
	cols--;
	for (int i = 0; i < rows; ++i)
	{
		T* buffer = new T[cols]{};
		for (int j = 0; j < col_index; ++j)
		{
			buffer[j] = arr[i][j];
		}
		for (int j = col_index; j < cols; ++j)
		{
			buffer[j] = arr[i][j + 1];
		}
		delete[] arr[i];
		arr[i] = buffer;
	}
}