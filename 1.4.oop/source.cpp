#include <iostream>
#include "array.h"

using namespace std;

void menu()
{
    cout << "MENU:\n";
    cout << "1. Enter first array\n";
    cout << "2. Enter second array\n";
    cout << "3. Display arrays\n";
    cout << "4. Element-wise concatenation\n";
    cout << "5. Merge unique\n";
    cout << "6. Display element by index\n";
    cout << "7. Demonstrate array of objects\n";
    cout << "0. Exit\n";
}

int main()
{
    StringArray arr1(10);
    StringArray arr2(10);

    int choice;

    do
    {
        menu();
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            arr1.Read();
            break;

        case 2:
            arr2.Read();
            break;

        case 3:
            cout << "Array 1: " << arr1.toString() << endl;
            cout << "Array 2: " << arr2.toString() << endl;
            break;

        case 4:
        {
            StringArray result = arr1.elementWiseConcat(arr2);
            cout << result.toString() << endl;
            break;
        }

        case 5:
        {
            StringArray result = arr1.mergeUnique(arr2);
            cout << result.toString() << endl;
            break;
        }

        case 6:
        {
            int index;
            cout << "Index: ";
            cin >> index;
            arr1.DisplayAt(index);
            break;
        }

        case 7:
        {
            cout << "Static array demo:\n";
            StringArray staticArr[2] = { StringArray(5), StringArray(5) };
            staticArr[0].Read();
            staticArr[1].Read();

            staticArr[0].Display();
            staticArr[1].Display();

            cout << "\nDynamic array demo:\n";
            StringArray* dynArr = new StringArray[2];
            dynArr[0].Init(5);
            dynArr[1].Init(5);

            dynArr[0].Read();
            dynArr[1].Read();

            dynArr[0].Display();
            dynArr[1].Display();

            delete[] dynArr;
            break;
        }

        }

    } while (choice != 0);

    return 0;
}