#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

struct Employee 
{
    string fullName;
    int daysWorked;
    double dailyRate;
    double bonus;
};

double calculateSalary(const Employee& emp) 
{
    return emp.daysWorked*emp.dailyRate+emp.bonus;
}

void clearInput() 
{
    cin.clear();
    while (cin.get()!='\n') { }
}

int inputInt(const string& prompt) 
{
    int value;
    while(true) 
    {
        cout<<prompt;
        if(cin>>value && value>=0) 
        {
            clearInput();
            return value;
        }
        cout<<"Ошибка! Введите неотрицательное целое число.\n";
        clearInput();
    }
}

double inputDouble(const string& prompt) 
{
    double value;
    while(true) 
    {
        cout<<prompt;
        if(cin>>value && value>=0) 
        {
            clearInput();
            return value;
        }
        cout<<"Ошибка! Введите неотрицательное число.\n";
        clearInput();
    }
}

Employee inputEmployee(int index) 
{
    Employee emp;
    cout<<"\n--- Ввод данных работника #"<<index<<" ---\n";
    cout<<"ФИО: ";
    getline(cin, emp.fullName);
    emp.daysWorked=inputInt("Отработанные дни: ");
    emp.dailyRate=inputDouble("Оплата за день: ");
    emp.bonus=inputDouble("Премия: ");
    return emp;
}

void printHeader() 
{
    cout << "\n" << string(90, '=') << "\n";
    cout << left
         << setw(25) << "ФИО"
         << setw(10) << "Дней"
         << setw(12) << "Оплата/день"
         << setw(12) << "Премия"
         << setw(15) << "Зарплата" << "\n";
    cout << string(90, '-') << "\n";
}

void printRow(const Employee& emp) 
{
    cout << left
         << setw(25) << emp.fullName
         << setw(10) << emp.daysWorked
         << setw(12) << fixed << setprecision(2) << emp.dailyRate
         << setw(12) << emp.bonus
         << setw(15) << calculateSalary(emp) << "\n";
}

int main() 
{
    setlocale(LC_ALL, ".65001");

    cout<<"=== Программа расчета заработной платы ===\n";

    int count=inputInt("Введите количество работников: ");
    if(count<=0) 
    {
        cout<<"Нет данных для расчета.\n";
        return 0;
    }
    Employee* employees=new Employee[count];

    double total=0;

    for (int i=0; i<count; ++i)
    {
        employees[i]=inputEmployee(i+1);
    }

    printHeader();
    for(int i=0; i<count; ++i) 
    {
        printRow(employees[i]);
        total+=calculateSalary(employees[i]);
    }
    cout << string(90, '-') << "\n";
    cout << left << setw(59) << "ИТОГО:" << setw(15)
         << fixed << setprecision(2) << total << "\n";
    cout << string(90, '=') << "\n";

    cout << "\n=== Детальный расчет ===\n";
    for (int i=0; i<count; ++i) 
    {
        cout << employees[i].fullName << ": "
             << employees[i].daysWorked << " дн. * "
             << fixed << setprecision(2) << employees[i].dailyRate
             << " + " << employees[i].bonus
             << " = " << calculateSalary(employees[i]) << " руб.\n";
    }
    delete[] employees;
    return 0;
}