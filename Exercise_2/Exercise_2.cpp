#include <iostream>
#include <cstdlib>  
#include <time.h>    
using namespace std;

void printArray(int** array, int rows, int cols);
void deleteColumn(int**& array, int rows, int& cols, int position);
int** createArray(int rows, int cols);

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    int rows, cols;
    cout << "Введите количество строк и столбцов: ";
    cin >> rows >> cols;


    int** array = createArray(rows, cols);

    printArray(array, rows, cols);

    int delPos;
    cout << "Введите номер столбца для удаления (от 0 до " << cols - 1 << "): ";
    cin >> delPos;

    deleteColumn(array, rows, cols, delPos);

    cout << "Массив после удаления столбца:\n";
    printArray(array, rows, cols);


    for (int i = 0; i < rows; ++i)
    {
        delete[] array[i];
    }
    delete[] array;

    return 0;
}

void printArray(int** array, int rows, int cols) 
{
    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < cols; ++j) 
        {
            cout << array[i][j] << " ";
        }
        cout << "\n";
    }
}

void deleteColumn(int**& array, int rows, int& cols, int position) 
{
    if (position < 0 || position >= cols) 
    {
        cout << "Некорректная позиция для удаления столбца.\n";
        return;
    }

    for (int i = 0; i < rows; ++i) 
    {
        int* newRow = new int[cols - 1];
        for (int j = 0; j < position; ++j) 
        {
            newRow[j] = array[i][j];
        }
        for (int j = position + 1; j < cols; ++j) 
        {
            newRow[j - 1] = array[i][j];
        }

        delete[] array[i];
        array[i] = newRow;
    }

    cols--;
}

int** createArray(int rows, int cols) 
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