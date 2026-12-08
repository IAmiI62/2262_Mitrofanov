#include <iostream>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <iomanip>

#include <iostream>
#include "matrix.hpp"
using namespace std;

int main() {
    matrix A(2), B(2);

    A[0][0] = 1; A[0][1] = 2;
    A[1][0] = 3; A[1][1] = 4;

    B[0][0] = 5; B[0][1] = 6;
    B[1][0] = 7; B[1][1] = 8;

    cout << "A =\n"; A.print();
    cout << "B =\n"; B.print();

    cout << "\nA + B =\n";
    (A + B).print();

    cout << "\nA * B =\n";
    (A * B).print();

    cout << "\nA * 2 =\n";
    (A * 2).print();

    cout << "\n2 * A =\n";
    (2.0 * A).print();

    cout << "\ndet(A) = " << A.determinant() << "\n";
    cout << "det(B) = " << B.determinant() << "\n";

    return 0;
}