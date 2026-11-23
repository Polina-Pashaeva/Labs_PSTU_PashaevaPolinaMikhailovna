#include <iostream>
#include <string>
using namespace std;

const int N=8;
bool board[N][N];

int sc=0;

void printBoard(const string& message) 
{
    cout<<"\n=== "<<message<<" ===\n";
    for(int i=0; i<N; ++i) 
    {
        for (int j=0; j<N; ++j) 
        {
            cout<<(board[i][j]?"!":"_")<<" ";
        }
        cout<<"\n";
    }
}
bool s(int row, int col) 
{
    for(int i=0; i<row; ++i) 
    {
        if(board[i][col]) return false;
    }
    for(int i=row-1, j=col-1; i>=0 && j>=0; --i, --j) 
    {
        if(board[i][j]) return false;
    }
    for(int i=row-1, j=col+1; i>=0 && j<N; --i, ++j) 
    {
        if(board[i][j]) return false;
    }
    return true;
}

void solve(int row) 
{
    if(row==N)
    {
        ++sc;
        printBoard("решение найдено");
        return;
    }

    for(int col=0; col<N; ++col) 
    {
        if(s(row, col)) 
        {
            board[row][col]=true;
            printBoard("Ставим ферзя в строку "+to_string(row+1)+", столбец "+to_string(col+1));
            solve(row+1);
            if(sc>=1) return;
            board[row][col]=false;
            printBoard("Убираем ферзя из строки "+to_string(row+1)+", столбца "+to_string(col+1)+" (backtracking)");
        }
    }
}

int main() 
{
    setlocale(LC_ALL,".65001");
    for(int i=0; i<N; ++i)
        for(int j=0; j<N; ++j)
            board[i][j]=false;

    int firstCol=1; 
    cout<<"Начальное условие: ферзь в 1-й строке, 2-м столбце"<<endl;
    board[0][firstCol]=true;
    cout<<"(ферзь в 1-й строке, 2-м столбце)"<<endl;
    solve(1);
    if (sc==0) 
    {
        cout<<"\nРешений не найдено!\n";
    }
    return 0;
}