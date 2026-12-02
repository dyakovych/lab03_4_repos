#include <iostream>
using namespace std;

int main()
{
    int Rmn[15] = { 1, 2, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0 };

    int m[15] = { 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 4, 4, 5 };
    int n[15] = { 2, 3, 4, 5, 6, 3, 4, 5, 6, 4, 5, 6, 5, 6, 6 };

    int contiguity[6][6] = {};
    int incidence[6][15] = {};

    int k = 0;
    int edgeCount = 0;

    // Побудова матриці суміжності
    for (int i = 0; i < 6; i++)
    {
        for (int j = i + 1; j < 6; j++)
        {
            contiguity[i][j] = Rmn[k];
            contiguity[j][i] = Rmn[k];
            k++;
        }
    }

    cout << "Matrix of contiguity:\n";

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
            cout << contiguity[i][j] << " ";

        cout << endl;
    }

    // Побудова матриці інцидентності
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < Rmn[i]; j++)
        {
            incidence[m[i] - 1][edgeCount] = 1;
            incidence[n[i] - 1][edgeCount] = 1;
            edgeCount++;
        }
    }

    cout << "\nMatrix of incidence:\n";

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < edgeCount; j++)
            cout << incidence[i][j] << " ";

        cout << endl;
    }

    return 0;
}
