#include <iostream>

using namespace std;

int main()
{
    char m[31];

    for (int i = 0; i < 31; i++)
    {
        cin >> m[i];

        if (m[i] == '.')
        {
            break;
        }
    }

    for (int i = 0; i < 31; i++)
    {
        if (m[i] == '.')
        {
            break;
        }

        else
        {
            if (m[i] == '0' && m[i + 1] == '0')
            {
                cout << m[i];
                i++;

                for (int j = i; j < 30 ; j++)
                {
                    if (m[j + 1] == '0')
                    {
                        i++;
                    }

                    else
                    {
                        break;
                    }
                }
            }

            else
            {
                cout << m[i];
            }
        }
    }


    return 0;
}
