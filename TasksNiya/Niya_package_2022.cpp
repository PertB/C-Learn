#include <iostream>

using namespace std;

int main()
{
    int a, b, c, d, e;
    cin >> a >> b >> c >> d >> e;

    if ((a + b) > e) {

        cout << 4 << endl;
        return 0;
    }

    // a + b  <= e
    if ((b + c) > e){

       cout << 3 << endl;
       return 0;
    }

    // b + c <= e
    if ((c + d) > e){

        cout << 2 << endl;
        return 0;
    }

    cout << 1 << endl;

    return 0;
}