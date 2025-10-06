#include<iostream>;
using namespace std;

void main()
{
	setlocale(LC_ALL, "");
	cout << "Hello pointers" << endl;
	int a = 2;
	int* pa = &a;
	cout << a << endl;
	cout << &a << endl;
}