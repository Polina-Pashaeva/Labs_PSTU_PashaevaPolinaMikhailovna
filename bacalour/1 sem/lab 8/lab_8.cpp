#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <clocale>
using namespace std;

const char* FILENAME="films.bin";

struct Film 
{
    char title[50];
    char director[50];
    int year;
    double cost;
};

void createFile(const char* filename);
void printFile(const char* filename);
void removeExpensive(const char* filename, double maxCost);
void addToStart(const char* filename);
void findFilm(const char* filename, const char* searchTitle);

void clearInput() 
{
    cin.clear();
    while(cin.get()!='\n');
}

bool inputInt(int& value) 
{
    cin>>value;
    if(cin.fail()) 
    {
        clearInput();
        return false;
    }
    return true;
}

bool inputDouble(double& value) 
{
    cin>>value;
    if(cin.fail()) 
    {
        clearInput();
        return false;
    }
    return true;
}

void createFile(const char* filename) 
{
    ofstream fout(filename, ios::binary | ios::trunc);
    if(!fout) 
    {
        cout<<"Ошибка: не удалось открыть файл для записи!\n";
        return;
    }

    int n;
    cout<<"Введите количество фильмов: ";
    if(!inputInt(n) || n<=0) 
    {
        cout<<"Ошибка ввода количества!\n";
        fout.close();
        return;
    }

    for(int i=0; i<n; i++)
    {
        Film f;
        cout<<"\n--- Фильм #"<<i+1<<" ---\n";
        cout<<"Название: ";
        cin.ignore(10000, '\n');
        cin.getline(f.title, 50);
        cout<<"Режиссер: ";
        cin.getline(f.director, 50);
        cout<<"Год выпуска: ";
        if(!inputInt(f.year)) 
        {
            cout<<"Ошибка ввода года! Установлено 0.\n";
            f.year=0;
        }
        cout<<"Стоимость: ";
        if(!inputDouble(f.cost)) 
        {
            cout<<"Ошибка ввода стоимости! Установлено 0.\n";
            f.cost=0;
        }
        fout.write(reinterpret_cast<char*>(&f), sizeof(Film));
        if(!fout) 
        {
            cout<<"Ошибка записи в файл!\n";
            fout.close();
            return;
        }
    }
    fout.close();
    cout<<"Файл успешно сформирован.\n";
}

void printFile(const char* filename) 
{
    ifstream fin(filename, ios::binary);
    if(!fin) 
    {
        cout<<"Ошибка: не удалось открыть файл для чтения!\n";
        return;
    }

    Film f;
    int count=0;
    cout<<"\n========== Содержимое файла ==========\n";

    while(fin.read(reinterpret_cast<char*>(&f), sizeof(Film))) 
    {
        cout<<"----------------------------------------\n";
        cout<<"Название:   "<<f.title<<endl;
        cout<<"Режиссер:   "<<f.director<<endl;
        cout<<"Год:        "<<f.year<<endl;
        cout<<"Стоимость:  "<<f.cost<<endl;
        count++;
    }

    if (count == 0) cout << "Файл пуст.\n";
    else 
    {
        cout<<"----------------------------------------\n";
        cout<<"Всего записей: "<<count<<endl;
    }
    fin.close();
}

void findFilm(const char* filename, const char* searchTitle) 
{
    ifstream fin(filename, ios::binary);
    if(!fin) 
    {
        cout<<"не удалось открыть файл для чтения!\n";
        return;
    }

    Film f;
    int index=0;
    bool found=false;
    while(fin.read(reinterpret_cast<char*>(&f), sizeof(Film))) 
    {
        if(strcmp(f.title, searchTitle)==0) 
        {
            cout<<"Найден фильм (позиция "<<index<<"):\n";
            cout<<"  Название: "<<f.title<<endl;
            cout<<"  Режиссер: "<<f.director<<endl;
            cout<<"  Год: "<<f.year<<endl;
            cout<<"  Стоимость: "<<f.cost<<endl;
            found=true;
        }
        index++;
    }
    if(!found)cout<<"Фильм с названием \""<<searchTitle<<"\" не найден.\n";
    fin.close();
}

void removeExpensive(const char* filename, double maxCost) 
{
    ifstream fin(filename, ios::binary);
    if (!fin) 
    {
        cout<<"Ошибка: не удалось открыть файл для чтения!\n";
        return;
    }

    const char* tempFile="temp.bin";
    ofstream fout(tempFile, ios::binary | ios::trunc);
    if(!fout) 
    {
        cout<<"не удалось создать временный файл!\n";
        fin.close();
        return;
    }

    Film f;
    int removed=0, kept=0;
    while(fin.read(reinterpret_cast<char*>(&f), sizeof(Film))) 
    {
        if(f.cost>maxCost) 
        {
            cout<<"Удален фильм: "<<f.title<<" (стоимость "<<f.cost<<")\n";
            removed++;
        } 
        else 
        {
            fout.write(reinterpret_cast<char*>(&f), sizeof(Film));
            kept++;
        }
    }
    fin.close();
    fout.close();

    remove(filename);
    if(rename(tempFile, filename)!=0) 
    {
        cout<<"не удалось переименовать временный файл!\n";
        return;
    }

    cout<<"Удалено записей: "<<removed<<", осталось: "<<kept<<endl;
}

void addToStart(const char* filename) 
{
    Film newFilm;
    cout<<"\nДобавление фильма в начало\n";
    cout<<"Название: ";
    cin.ignore(10000, '\n');
    cin.getline(newFilm.title, 50);
    cout<<"Режиссер: ";
    cin.getline(newFilm.director, 50);
    cout<<"Год выпуска: ";
    if(!inputInt(newFilm.year)) 
    {
        cout<<"Ошибка ввода года! Установлено 0.\n";
        newFilm.year=0;
    }
    cout<<"Стоимость: ";
    if(!inputDouble(newFilm.cost)) 
    {
        cout<<"Ошибка ввода стоимости!\n";
        newFilm.cost=0;
    }

    ifstream checkFile(filename, ios::binary);
    bool exists=checkFile.good();
    checkFile.close();

    if(!exists) 
    {
        ofstream fout(filename, ios::binary);
        if(!fout) 
        {
            cout<<"не удалось создать файл!\n";
            return;
        }
        fout.write(reinterpret_cast<char*>(&newFilm), sizeof(Film));
        fout.close();
        cout<<"Файл создан и запись добавлена.\n";
        return;
    }

    const char* tempFile="temp_add.bin";
    ifstream fin(filename, ios::binary);
    ofstream fout(tempFile, ios::binary | ios::trunc);
    if(!fout) 
    {
        cout<<"не удалось создать временный файл!\n";
        fin.close();
        return;
    }

    fout.write(reinterpret_cast<char*>(&newFilm), sizeof(Film));

    Film f;
    while(fin.read(reinterpret_cast<char*>(&f), sizeof(Film))) 
    {
        fout.write(reinterpret_cast<char*>(&f), sizeof(Film));
    }
    fin.close();
    fout.close();

    remove(filename);
    if(rename(tempFile, filename)!=0) 
    {
        cout<<"Ошибка: не удалось переименовать временный файл!\n";
        return;
    }
    cout<<"Элемент успешно добавлен в начало файла.\n";
}

int main() 
{
    setlocale(LC_ALL, ".65001");
    int choice;

    do 
    {
        cout<<"\n========== МЕНЮ ==========\n";
        cout<<"1. Сформировать файл\n";
        cout<<"2. Распечатать содержимое\n";
        cout<<"3. Удалить фильмы дороже заданной стоимости\n";
        cout<<"4. Добавить фильм в начало файла\n";
        cout<<"5. Поиск фильма по названию\n";
        cout<<"0. Конец\n";
        cout<<"Выбор: ";

        if(!inputInt(choice)) 
        {
            cout<<"Ошибка ввода!\n";
            continue;
        }

        switch(choice) 
        {
            case 1: createFile(FILENAME); break;
            case 2: printFile(FILENAME); break;
            case 3: 
            {
                double maxCost;
                cout<<"Введите максимальную стоимость: ";
                if(!inputDouble(maxCost)) 
                {
                    cout<<"Ошибка ввода!\n";
                    break;
                }
                removeExpensive(FILENAME, maxCost);
                break;
            }
            case 4: addToStart(FILENAME); break;
            case 5: 
            {
                char title[50];
                cout<<"Введите название для поиска: ";
                cin.ignore(10000, '\n');
                cin.getline(title, 50);
                findFilm(FILENAME, title);
                break;
            }
            case 0: cout<<"Выход.\n"; break;
            default: cout<<"Неверный пункт меню!\n";
        }
    } 
    while (choice!=0);

    return 0;
}