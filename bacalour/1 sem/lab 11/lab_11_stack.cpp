#include <iostream>
using namespace std;

struct Stack{
    int* data;
    int x;
    int count; 

    Stack(int cap=8)
    {
        x=cap;
        data=new int[x];
        count=0;
    }

    ~Stack(){ delete[] data; }

    Stack(const Stack&)=delete;
    Stack& operator=(const Stack&)=delete;

    bool empty() const { return count==0; }
    int size() const { return count; }

    void grow(){
        int newCap=x*2;
        int* nd=new int[newCap];
        for(int i=0; i<count; ++i) nd[i]=data[i];
        delete[] data;
        data=nd;
        x=newCap;
    }

    void push(int n)
    {
        if(count==x) grow();
        data[count++]=n;
    }

    void pop()
    {
        if(empty()) return;
        --count;
    }

    int top() const 
    {
        return data[count-1];
    }

    int getAt(int k) const 
    {
        return data[k];
    }

    void couter() const 
    {
        for(int i=0; i<count; ++i)
            cout<<data[i]<<" ";
        cout<<endl;
    }

    void incert(int k, int n)
    {
        if(k<0 || k>count)
        {
            cout<<"Incorrect index"<<endl;
            return;
        }
        Stack tmp;                     
        for(int i=count-1; i>=k; --i)
        {
            tmp.push(data[i]);         
            pop();
        }
        push(n);                       
        while(!tmp.empty())
        {
            push(tmp.top());
            tmp.pop();
        }
    }

    void deleter(int col, int ind)
    {
        if(ind<0 || ind>count || col<=0)
        {
            cout<<"Incorrect parameters"<<endl;
            return;
        }
        if(ind+col>count) col=count-ind;

        Stack tmp;
        for(int i=count-1; i>ind; --i)
        {
            tmp.push(data[i]);
            pop();
        }
        for(int i=0; i<col; ++i) pop();
        while(!tmp.empty())
        {
            push(tmp.top());
            tmp.pop();
        }
    }

    void newelements(int k, int ind)
    {
        for(int i=0; i<k; ++i)
        {
            int n; cin>>n;
            incert(ind, n);
            ++ind;
        }
    }

    void sorter()
    {
        if(count < 2) return;
        for(int i=1; i<count; ++i)
        {
            int key=data[i];
            int j=i-1;
            while(j>=0 && data[j]>key)
            {
                data[j+1]=data[j];
                --j;
            }
            data[j+1]=key;
        }
        for(int i=0; i<count; ++i)
            cout<<data[i]<<" ";
        cout<<endl;
    }

    void del()
    {
        count=0;
    }
};

int main(){
    setlocale(LC_ALL,".65001");
    int k, ind, col; 
    cin>>k;
    Stack s;
    cout<<"Ввод: ";
    for(int i=0; i<k; ++i)
    {
        int n; cin>>n;
        s.push(n);
    }
    s.couter();
    cout << endl << "Добавление элемента в начало: "; cin >> k;
    s.incert(0, k);
    s.couter();
    cout << endl << "Добавление элемента в конец: "; cin >> k;
    s.push(k);
    s.couter();
    cout << endl << "Добавление элемента по индексу: "; cin >> ind >> k;
    s.incert(ind, k);
    s.couter();
    cout << endl << "Добавление элемента перед элементом с индексом: "; cin >> ind >> k;
    s.incert(ind, k);
    s.couter();
    cout << endl << "Добавление элемента после элемента с индексом: "; cin >> ind >> k;
    s.incert(ind + 1, k);
    s.couter();
    cout << endl << "Удаление k элементов: "; cin >> col >> ind;
    s.deleter(col, ind);
    s.couter();
    cout << endl << "Добавление k элементов: "; cin >> col >> ind;
    s.newelements(col, ind);
    s.couter();
    cout << endl << "Отсортированный список по возрастанию: ";
    s.sorter();
    s.del();
    return 0;
}