#include <iostream>
using namespace std;
int main()
{
    int n;
    int a[50][50];
    cin>>n;
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++) cin>>a[i][j];
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
        {
            if(j>i && (j+i)<(n-1)) a[i][j]=0;
            else a[i][j]=1;
        }
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++) cout<<a[i][j];
        cout<<endl;
    }
    return 0;
}