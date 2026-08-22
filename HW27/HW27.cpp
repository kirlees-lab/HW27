#include <iostream>
using namespace std;

class Bankomat {
    int id;
    int money100;
    int money200;
    int money500;
    int money1000;
    int minSum;
    int maxSum;

public:
    Bankomat()
    {
        id = 0;
        money100 = 0;
        money200 = 0;
        money500 = 0;
        money1000 = 0;
        minSum = 100;
        maxSum = 10000;
    }

    void Init(int id, int minSum, int maxSum)
    {
        this->id = id;
        this->minSum = minSum;
        this->maxSum = maxSum;

        money100 = 0;
        money200 = 0;
        money500 = 0;
        money1000 = 0;
    }

    void Load(int n100, int n200, int n500, int n1000)
    {
        money100 += n100;
        money200 += n200;
        money500 += n500;
        money1000 += n1000;
    }

    bool Withdraw(int sum)
    {
        if (sum < minSum || sum > maxSum)
        {
            cout << "Incorrect sum!" << endl;
            return false;
        }

        int total = money100 * 100 + money200 * 200 + money500 * 500 + money1000 * 1000;

        if (sum > total)
        {
            cout << "Not enough money!" << endl;
            return false;
        }

        int n1000 = sum / 1000;

        if (n1000 > money1000)
            n1000 = money1000;

        sum -= n1000 * 1000;

        int n500 = sum / 500;

        if (n500 > money500)
            n500 = money500;

        sum -= n500 * 500;

        int n200 = sum / 200;

        if (n200 > money200)
            n200 = money200;

        sum -= n200 * 200;

        int n100 = sum / 100;

        if (n100 > money100)
            n100 = money100;

        sum -= n100 * 100;

        if (sum != 0)
        {
            cout << "Cannot give this sum!" << endl;
            return false;
        }

        money1000 -= n1000;
        money500 -= n500;
        money200 -= n200;
        money100 -= n100;

        return true;
    }

    char* toString()
    {
        int total = money100 * 100 +
            money200 * 200 +
            money500 * 500 +
            money1000 * 1000;

        char temp[20];
        int i = 0;

        if (total == 0)
        {
            temp[0] = '0';
            temp[1] = '\0';
        }
        else
        {
            while (total > 0)
            {
                temp[i] = total % 10 + '0';
                total /= 10;
                i++;
            }

            temp[i] = '\0';

            for (int j = 0; j < i / 2; j++)
            {
                char c = temp[j];
                temp[j] = temp[i - j - 1];
                temp[i - j - 1] = c;
            }
        }

        char* str = new char[i + 1];

        strcpy_s(str, i + 1, temp);

        return str;
    }
};

int main()
{
    Bankomat bankomat;

    bankomat.Init(1234, 100, 10000);

    bankomat.Load(10, 10, 10, 10);

    cout << "Money in bankomat: " << bankomat.toString() << endl;

    cout << "Withdraw 2700: ";

    if (bankomat.Withdraw(2700))
        cout << "Success" << endl;

    cout << "Money in bankomat: " << bankomat.toString() << endl;
}