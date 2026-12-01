#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <clocale>

using namespace std;

int countWords(const string& line) 
{
    istringstream iss(line);
    string word;
    int count=0;
    while(iss>>word) count++;
    return count;
}

int main() 
{
    setlocale(LC_ALL,".65001");
    const string nameF1="F1.txt";
    const string nameF2="F2.txt";

    string lines[]={
        "A hard day's night",
        "Yellow Submarine",
        "A night at the opera",
        "Night begins to shine",
        "A kind of magic",
        "Please please me",
        "A day at the races",
        "Sgt Pepper's lonely hearts club band",
        "Abbey road",
        "Let it be",
        "News of the world",
        "Sheer heart attack"
    };
    const int x=sizeof(lines)/sizeof(lines[0]);

    {
        ofstream f1(nameF1);
        if(!f1) {cerr<<"Не удалось создать F1\n"; return 1;}
        for (int i=0; i<x; i++) f1<<lines[i]<<"\n";
    }
    cout<<"Файл F1 создан ("<<x<<" строк).\n";

    int N1, N2;
    cout<<"Введите N1 и N2 (1 <= N1 < N2 <= "<<x<<"): ";
    cin>>N1>>N2;
    if(N1<1 || N2>x || N1>=N2) 
    {
        cerr<<"Некорректные N1, N2\n";
        return 1;
    }

    ifstream fin(nameF1);
    ofstream fout(nameF2);
    if(!fin || !fout) {cerr<<"Ошибка открытия файлов\n"; return 1;}

    string line;
    int ln=0;
    while(getline(fin, line)) 
    {
        ln++;
        bool sa=!line.empty() && (line[0]=='A' || line[0]=='a');
        if(ln>N1 && ln<N2 && sa) fout<<line<<"\n";
        if(ln>=N2+3) fout<<line<<"\n";
    }
    fin.close();
    fout.close();
    cout<<"Данные скопированы в файл F2.\n";

    ifstream f2(nameF2);
    if(!f2) {cerr<<"Ошибка открытия F2\n"; return 1;}

    string l, cur;
    while(getline(f2, cur)) if(!cur.empty()) l=cur;
    f2.close();

    cout<<"Последняя строка файла F2: \""<<l<<"\"\n";
    cout<<"Количество слов в ней: "<<countWords(l)<<"\n";

    return 0;
}