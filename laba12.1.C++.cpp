#include <iostream>
#include "Functions.h"

using namespace std;

int main()
{
    char fname[100];
    char gname[100];

    cout << "Enter input file name: ";
    cin >> fname;

    CreateBIN(fname);

    cout << "\nOriginal file contents:" << endl;
    PrintBIN(fname);

    cout << "\nEnter result file name: ";
    cin >> gname;

    ProcessBIN(fname, gname);

    cout << "\nResult file contents:" << endl;
    PrintBIN(gname);

    return 0;
}