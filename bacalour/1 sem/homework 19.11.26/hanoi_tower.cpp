#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAXN = 10;

int rods[4][MAXN];
int top[4];
int t;

void drawTower()
{
    int maxWidth=t*2+1;

    cout <<endl;
    for(int i=t-1; i>=0; --i)
    {
        for(int r=1; r<=3; ++r)
        {
            cout<<" ";
            if(i<top[r])
            {
                int size=rods[r][i];
                int stars=size*2-1;
                int pad=(maxWidth-stars)/2;
                cout << string(pad, ' ') << string(stars, '*') << string(pad, ' ');
            }
            else
            {
                cout << string(maxWidth, ' ');
            }
            cout << " ";
        }
        cout <<endl;
    }

    for(int r=1; r<=3; ++r)
        cout << " " << string(maxWidth, '-') << " ";
    cout <<endl;

    for(int r=1; r<=3; ++r)
        cout << " " << setw(maxWidth / 2 + 1) << r
             << setw(maxWidth - maxWidth / 2) << ' ';
    cout << "\n\n";
}

void han(int n, int start, int point, int temp)
{
    if(n<=0)
        return;

    han(n-1, start, temp, point);
    int disk=rods[start][top[start]-1];
    --top[start];
    rods[point][top[point]]=disk;
    ++top[point];

    cout << "Move disk " << disk << ": " << start << " => " << point << endl;
    drawTower();

    han(n-1, temp, point, start);
}

int main()
{
    int n;
    cout << "Enter the number of disks: ";
    cin >> n;
    if (n<=0 || n>MAXN)
    {
        cout << "Number of disks must be between 1 and " << MAXN << ".\n";
        return 1;
    }

    t=n;

    top[1] = top[2] = top[3] = 0;
    for (int i=n; i>=1; --i)
        rods[1][top[1]++]=i;

    cout << "\nInitial state:\n";
    drawTower();

    han(n, 1, 3, 2);

    cout << "Done!\n";
    return 0;
}
