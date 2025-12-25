#include <iostream>
#include <cstdlib>  
#include <ctime>
using namespace std;

void printArray(int** array, int rows, int cols);
void addColumn(int**& array, int rows, int& cols, int position, int* newCol);
int** createRandomArray(int rows, int cols);

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    int rows, cols;
    cout << "Введите количество строк и столбцов: ";
    cin >> rows >> cols;


    int** array = createRandomArray(rows, cols);

    printArray(array, rows, cols);


    int* newCol = new int[rows];
    cout << "Новый столбец (сгенерирован случайно):\n";
    for (int i = 0; i < rows; ++i)
    {
        newCol[i] = rand() % 100;
        cout << newCol[i] << " ";
    }
    cout << "\n";

    int position;
    cout << "Введите позицию для вставки нового столбца (от 0 до " << cols << "): ";
    cin >> position;

    addColumn(array, rows, cols, position, newCol);

    printArray(array, rows, cols);


    for (int i = 0; i < rows; ++i)
    {
        delete[] array[i];
    }
    delete[] array;
    delete[] newCol;

    return 0;
}

void printArray(int** array, int rows, int cols) 
{
    cout << "Массив:\n";
    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < cols; ++j)
            cout << array[i][j] << " ";
        cout << "\n";
    }
}


void addColumn(int**& array, int rows, int& cols, int position, int* newCol) 
{
    if (position < 0 || position > cols) 
    {
        cout << "Некорректная позиция для вставки столбца.\n";
        return;
    }

    for (int i = 0; i < rows; ++i) 
    {
        int* newRow = new int[cols + 1];
        for (int j = 0; j < position; ++j) 
        {
            newRow[j] = array[i][j];
        }
        newRow[position] = newCol[i];
        for (int j = position; j < cols; ++j) 
        {
            newRow[j + 1] = array[i][j];
        }

        delete[] array[i];
        array[i] = newRow;
    }

    cols++;
}


int** createRandomArray(int rows, int cols) 
{
    int** array = new int* [rows];
    for (int i = 0; i < rows; ++i) 
    {
        array[i] = new int[cols];
        for (int j = 0; j < cols; ++j) 
        {
            array[i][j] = rand() % 100;
        }
    }
    return array;
}