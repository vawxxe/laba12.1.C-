#include <iostream>
#include <fstream>
#include "Functions.h"

using namespace std;

// Створення бінарного файлу з цілими числами
void CreateBIN(char* fname)
{
    ofstream fout(fname, ios::binary);

    if (!fout)
    {
        cout << "Cannot create file!" << endl;
        return;
    }

    int n, x;

    cout << "Enter number of integers: ";
    cin >> n;

    while (n <= 0)
    {
        cout << "Enter a positive number: ";
        cin >> n;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter number " << i + 1 << ": ";
        cin >> x;

        fout.write((char*)&x, sizeof(x));
    }

    fout.close();
}

// Пошук максимальної непарної та мінімальної парної компонент
// і запис їх в інший бінарний файл
void ProcessBIN(char* fname, char* gname)
{
    ifstream fin(fname, ios::binary);
    ofstream fout(gname, ios::binary);

    if (!fin || !fout)
    {
        cout << "Cannot open file!" << endl;
        return;
    }

    int x;
    int maxOdd = 0;
    int minEven = 0;

    bool foundOdd = false;
    bool foundEven = false;

    while (fin.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)
        {
            if (!foundOdd || x > maxOdd)
            {
                maxOdd = x;
                foundOdd = true;
            }
        }
        else
        {
            if (!foundEven || x < minEven)
            {
                minEven = x;
                foundEven = true;
            }
        }
    }

    if (foundOdd)
        fout.write((char*)&maxOdd, sizeof(maxOdd));

    if (foundEven)
        fout.write((char*)&minEven, sizeof(minEven));

    fin.close();
    fout.close();
}

// Виведення вмісту бінарного файлу на екран
void PrintBIN(char* fname)
{
    ifstream fin(fname, ios::binary);

    if (!fin)
    {
        cout << "Cannot open file!" << endl;
        return;
    }

    int x;
    bool empty = true;

    while (fin.read((char*)&x, sizeof(x)))
    {
        cout << x << " ";
        empty = false;
    }

    if (empty)
        cout << "File is empty!";

    cout << endl;

    fin.close();
}