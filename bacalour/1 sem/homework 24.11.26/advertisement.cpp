#include <iostream>
#include <iomanip>
#include <locale>
using namespace std;

struct Advertising 
{
    int shown;
    double clickPercent;
    double avgPerClick;
};

double calculateIncome(const Advertising& ad) 
{
    double clicks=ad.shown*(ad.clickPercent/100.0);
    return clicks*ad.avgPerClick;
}

int main() 
{
    setlocale(LC_ALL, ".65001");
    Advertising ad;
    cout<<"Введите количество объявлений: ";
    cin>>ad.shown;

    cout<<"Введите процент посетителей, нажавших на объявление: ";
    cin>>ad.clickPercent;

    cout<<"Введите средний доход за одно нажатие (руб.): ";
    cin>>ad.avgPerClick;

    double income=calculateIncome(ad);

    cout<<fixed<<setprecision(2);
    cout<<"\n----- Отчет -----\n";
    cout<<"Показано объявлений:        "<<ad.shown<<endl;
    cout<<"Процент нажатий:            "<<ad.clickPercent<<" %\n";
    cout<<"Доход за одно нажатие:      "<<ad.avgPerClick<<" руб.\n";
    cout<<"Количество нажатий:         "<<ad.shown*ad.clickPercent/100.0 <<endl;
    cout<<"Общий доход:                "<<income<<" руб.\n";
    return 0;
}