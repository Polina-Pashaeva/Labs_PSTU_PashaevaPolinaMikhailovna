#include <iostream>
using namespace std;

struct Queue{
    int* data;
    int x;
    int count;   
    int front;   
    int r;    

    Queue(int cap=8)
    {
        x=cap;
        data=new int[x];
        count=0;
        front=0;
        r=0;
    }

    ~Queue(){ delete[] data; }

    bool empty() const { return count == 0; }
    int size() const { return count; }

    void grow()
    {
        int newCap=x*2;
        int* nd=new int[newCap];
        for(int i=0; i<count; ++i)
            nd[i]=data[(front + i)%x];
        delete[] data;
        data=nd;
        x=newCap;
        front=0;
        r=count;
    }

    void push(int n)
    {
        if(count==x) grow();
        data[r]=n;
        r=(r+1)%x;
        ++count;
    }

    void pop()
    {
        if(empty()) return;
        front=(front+1)%x;
        --count;
    }

    int& at(int k)
    {
        return data[(front+k)%x];
    }
    int getAt(int k) const 
    {
        return data[(front+k)%x];
    }

    void couter()
    {
        for(int i=0; i<count; ++i)
            cout<<getAt(i)<<" ";
        cout<<endl;
    }

    void incert(int k, int n)
    {
        if(k<0 || k>count)
        {
            cout << "Incorrect index" << endl;
            return;
        }
        if(count==x) grow();
        for(int i=count; i>k; --i)
            at(i%x)=at((i-1)%x);
        at(k)=n;
        r=(r+1)%x;
        ++count;
    }

    void deleter(int col, int ind)
    {
        if(ind<0 || ind>count || col<=0)
        {
            cout<<"Incorrect parameters"<<endl;
            return;
        }
        if(ind+col>count) col=count-ind;
        for(int i=ind; i+col<count; ++i)
            at(i)=at(i+col);
        for(int i=0; i<col; ++i)
        {
            r=(r-1+x)%x;
            --count;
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
        if(count<2) return;
        for(int i=1; i<count; ++i)
        {
            int key=getAt(i);
            int j=i-1;
            while(j>=0 && getAt(j)>key)
            {
                at(j+1)=getAt(j);
                --j;
            }
            at(j+1)=key;
        }
        for(int i=0; i<count; ++i)
            cout<<getAt(i)<<" ";
        cout<<endl;
    }

    void del()
    {
        count=0;
        front=0;
        r=0;
    }
};

int main()
{
    setlocale(LC_ALL,".65001");
    int k, ind, col; 
    cin>>k;
    Queue q;
    cout<<"Ввод: ";
    for(int i=0; i<k; ++i)
    {
        int n; cin>>n;
        q.push(n);
    }
    q.couter();
    cout << endl << "Добавление элемента в начало: "; cin >> k;
    q.incert(0, k);
    q.couter();
    cout << endl << "Добавление элемента в конец: "; cin >> k;
    q.push(k);
    q.couter();
    cout << endl << "Добавление элемента по индексу: "; cin >> ind >> k;
    q.incert(ind, k);
    q.couter();
    cout << endl << "Добавление элемента перед элементом с индексом: "; cin >> ind >> k;
    q.incert(ind, k);
    q.couter();
    cout << endl << "Добавление элемента после элемента с индексом: "; cin >> ind >> k;
    q.incert(ind + 1, k);
    q.couter();
    cout << endl << "Удаление k элементов: "; cin >> col >> ind;
    q.deleter(col, ind);
    q.couter();
    cout << endl << "Добавление k элементов: "; cin >> col >> ind;
    q.newelements(col, ind);
    q.couter();
    cout << endl << "Отсортированный список по возрастанию: ";
    q.sorter();
    q.del();
    return 0;
}