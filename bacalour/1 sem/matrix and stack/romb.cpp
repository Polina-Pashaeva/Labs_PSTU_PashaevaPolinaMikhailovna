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
            if(i==j-n/2 || j==i-n/2 || i==n-j-1-n/2 || j==n-i-1-n/2 || (i+j==3*(n-1)/2)) a[i][j]=1;
            else a[i][j]=0;
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++) cout<<a[i][j];
        cout<<endl;
    }
    return 0;
}