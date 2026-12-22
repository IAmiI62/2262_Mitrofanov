#include <iostream>
#include <vector>
#include <tuple>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<tuple<int, string, int, int>> cars;

    for (int i = 0; i < n; i++) {
        string brand;
        int year, mileage, price;

        getline(cin >> ws, brand);
        cin >> year >> mileage >> price;

        cars.push_back({price, brand, year, mileage});
    }

    sort(cars.begin(), cars.end());

    cout << n << '\n';
    for (int i = 0; i < n; i++) {
        cout << get<1>(cars[i]) << '\n';
        cout << get<2>(cars[i]) << ' ' << get<3>(cars[i]) << ' ' << get<0>(cars[i]) << '\n';
    }

    return 0;
}
