#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;


void CreateRow(int** M, int rowNo, int N, int min, int max, int colNo);
void CreateRows(int** M, int N, int min, int max, int rowNo);
void PrintRow(int** M, int rowNo, int N, int colNo);
void PrintRows(int** M, int N, int rowNo);
void FindUpRow(int** M, int rowNo, int N, int colNo, int& imaxOut, int& jmaxOut, int& maximal);
void FindUpRows(int** M, int N, int rowNo, int& imaxOut, int& jmaxOut, int& maximal);
void FindDownRow(int** M, int rowNo, int N, int colNo, int& iminOut, int& jminOut, int& minimal);
void FindDownRows(int** M, int N, int rowNo, int& iminOut, int& jminOut, int& minimal);
void change(int** M, int iminOut, int imaxOut, int jminOut, int jmaxOut);

int main() {
    srand((unsigned)time(NULL));
    const int max_value = 20;
    const int min_value = 1;
    int n;
    int imaxOut, jmaxOut, iminOut, jminOut;
    int maximal, minimal;

    cout << "n = "; cin >> n;

    int** M = new int* [n];
    for (int i = 0; i < n; i++) {
        M[i] = new int[n];
    }

    cout << "start matrix" << endl;
 
    CreateRows(M, n, min_value, max_value, 0);
    
    PrintRows(M, n, 0);

    imaxOut = 0; jmaxOut = 1; maximal = M[0][1];
    FindUpRows(M, n, 0, imaxOut, jmaxOut, maximal);


    iminOut = 1; jminOut = 0; minimal = M[1][0];
    FindDownRows(M, n, 1, iminOut, jminOut, minimal); 

    change(M, iminOut, imaxOut, jminOut, jmaxOut);

    cout << endl;
    cout << "max element in up = " << maximal  << endl;
    cout << "min element in down = " << minimal << endl;

    cout << endl;
    cout << "matrix after swap" << endl;
    PrintRows(M, n, 0);

    for (int i = 0; i < n; i++) {
        delete[] M[i];
    }
    delete[] M;
    return 0;
}

void CreateRow(int** M, int rowNo, int N, int min, int max, int colNo) {
    M[rowNo][colNo] = min + rand() % (max - min + 1);
    if (colNo < N - 1)
        CreateRow(M, rowNo, N, min, max, colNo + 1);
}

void CreateRows(int** M, int N, int min, int max, int rowNo) {
    CreateRow(M, rowNo, N, min, max, 0);
    if (rowNo < N - 1)
        CreateRows(M, N, min, max, rowNo + 1);
}

void PrintRow(int** M, int rowNo, int N, int colNo) {
    cout << setw(4) << M[rowNo][colNo];
    if (colNo < N - 1)
        PrintRow(M, rowNo, N, colNo + 1);
    else
        cout << endl; 
}

void PrintRows(int** M, int N, int rowNo) {
    PrintRow(M, rowNo, N, 0);
    if (rowNo < N - 1)
        PrintRows(M, N, rowNo + 1);
    else
        cout << endl;
}


void FindUpRow(int** M, int rowNo, int N, int colNo, int& imaxOut, int& jmaxOut, int& maximal) {
    if (M[rowNo][colNo] > maximal) {
        maximal = M[rowNo][colNo];
        imaxOut = rowNo;
        jmaxOut = colNo;
    }

    if (colNo < N - 1)
        FindUpRow(M, rowNo, N, colNo + 1, imaxOut, jmaxOut, maximal);
}


void FindUpRows(int** M, int N, int rowNo, int& imaxOut, int& jmaxOut, int& maximal) {
    
    if (rowNo < N - 1) {

        FindUpRow(M, rowNo, N, rowNo + 1, imaxOut, jmaxOut, maximal);

        FindUpRows(M, N, rowNo + 1, imaxOut, jmaxOut, maximal);
    }
}

void FindDownRow(int** M, int rowNo, int N, int colNo, int& iminOut, int& jminOut, int& minimal) {
    if (M[rowNo][colNo] < minimal) {
        minimal = M[rowNo][colNo];
        iminOut = rowNo;
        jminOut = colNo;
    }

    if (colNo < rowNo - 1)
        FindDownRow(M, rowNo, N, colNo + 1, iminOut, jminOut, minimal);
}

void FindDownRows(int** M, int N, int rowNo, int& iminOut, int& jminOut, int& minimal) {
    FindDownRow(M, rowNo, N, 0, iminOut, jminOut, minimal);

    if (rowNo < N - 1)
        FindDownRows(M, N, rowNo + 1, iminOut, jminOut, minimal);
}

void change(int** M, int iminOut, int imaxOut, int jminOut, int jmaxOut) {
    int temp = M[iminOut][jminOut];
    M[iminOut][jminOut] = M[imaxOut][jmaxOut];
    M[imaxOut][jmaxOut] = temp;
}