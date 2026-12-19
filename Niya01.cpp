#include <iostream>

using namespace std;

int main()
{
    int a, b, c, d, e, counter = 1, e1;
    cin >> a >> b >> c >> d >> e;

    e1 = e - a;
    if (e1 < b || e1 == 0) {

        counter++;
        e1 = e;
    }
    e1 = e1 - b;
    if (e1 < c || e1 == 0) {

        counter++;
        e1 = e;
    }
    e1 = e1 - c;
    if (e1 < d || e1 == 0) {

        counter++;
        e1 = e;
    }
    e1 = e1 - d;

    cout << counter << endl;

    return 0;
}