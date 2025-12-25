#include <iostream>
#include <cstdlib>  
#include <time.h>
using namespace std;

int** createMatrix(int rows, int cols);
void printMatrix(int** matrix, int rows, int cols);
void shiftLeft(int* row, int cols);
void shiftRight(int* row, int cols);
void shiftMatrixRows(int** matrix, int rows, int cols, string direction, int count);

int main()
{
	setlocale(LC_ALL, "Russian");

	srand(time(NULL));

	int rows, cols;
	cout << "Введите количество строк и столбцов: ";
	cin >> rows >> cols;

	int** matrix = createMatrix(rows, cols);

	cout << "\nИсходная матрица:\n";
	printMatrix(matrix, rows, cols);

	string direction;
	int count;
	cout << "\nВведите направление сдвига (left/right): ";
	cin >> direction;
	cout << "Введите количество шагов сдвига: ";
	cin >> count;

	shiftMatrixRows(matrix, rows, cols, direction, count);

	cout << "\nМатрица после сдвига строк:\n";
	printMatrix(matrix, rows, cols);

	for (int i = 0; i < rows; ++i)
	{
		delete[] matrix[i];
	}
	delete[] matrix;

	return 0;
}

int** createMatrix(int rows, int cols) 
{
	int** matrix = new int* [rows];
	for (int i = 0; i < rows; ++i) 
	{
		matrix[i] = new int[cols];
		for (int j = 0; j < cols; ++j) 
		{
			matrix[i][j] = rand() % 100;
		}
	}
	return matrix;
}


void printMatrix(int** matrix, int rows, int cols) 
{
	for (int i = 0; i < rows; ++i) 
	{
		for (int j = 0; j < cols; ++j) 
		{
			cout << matrix[i][j] << "\t";
		}
		cout << "\n";
	}
}

void shiftLeft(int* row, int cols) 
{
	int temp = row[0];
	for (int j = 0; j < cols - 1; ++j) 
	{
		row[j] = row[j + 1];
	}
	row[cols - 1] = temp;
}


void shiftRight(int* row, int cols) 
{
	int temp = row[cols - 1];
	for (int j = cols - 1; j > 0; --j) 
	{
		row[j] = row[j - 1];
	}
	row[0] = temp;
}


void shiftMatrixRows(int** matrix, int rows, int cols, string direction, int count) 
{
	for (int i = 0; i < rows; ++i) 
	{
		for (int k = 0; k < count; ++k) 
		{
			if (direction == "left")
				shiftLeft(matrix[i], cols);
			else if (direction == "right")
				shiftRight(matrix[i], cols);
		}
	}
}