#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* prev;
    Node* next;
    Node(int v){ data=v; prev=nullptr; next=nullptr;}
};

struct List
{
    Node* head;
    Node* tail;
    int size=0;

    List(){head=nullptr; tail=nullptr;}

    void pushfront(int n)
    {
        Node* temp=new Node(n);
        if(head==nullptr)
        {
            head = temp;
            tail = temp;
        } 
        else 
        {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
        ++size;
    }

    void pushback(int n)
    {
        Node* temp=new Node(n);
        if(head==nullptr)
        {
            head = temp;
            tail = temp;
        } 
        else 
        {
            temp->prev = tail;
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void popback()
    {
        if(head==nullptr) return;
        if(head==tail)
        {
            delete head;
            head = nullptr;
            tail = nullptr;
        } 
        else 
        {
            Node* temp=tail;
            tail=tail->prev;
            tail->next=nullptr;
            delete temp;
        }
        --size;
    }

    void popfront()
    {
        if(head==nullptr) return;
        if(head==tail)
        {
            delete head;
            head = nullptr;
            tail = nullptr;
        } 
        else 
        {
            Node* temp = head;
            head = head->next;
            head->prev = nullptr;
            delete temp;
        }
        --size;
    }

    Node* getAt(int k)
    {
        if(k<0 || k>=size) return nullptr;
        Node* temp;
        if(k<=size/2)
        {
            temp = head;
            for(int i=0; i<k; ++i) temp=temp->next;
        } 
        else 
        {
            temp = tail;
            for(int i=size-1; i>k; --i) temp=temp->prev;
        }
        return temp;
    }

    void incert(int k, int n)
    {
        if(k<0 || k>size)
        {
            cout<<"Incorrect index"<<endl;
            return;
        }
        if(k==0){pushfront(n); return;}
        if(k==size){pushback(n); return;}
        Node* element=getAt(k);
        Node* temp=new Node(n);
        Node* p=element->prev;
        temp->prev=p;
        temp->next=element;
        p->next=temp;
        element->prev=temp;
        ++size;
    }

    void postincert(int k, int n)
    {
        if(k<0 || k>=size)
        {
            cout << "Incorrect index" << endl;
            return;
        }
        if(k==size-1){pushback(n); return;}
        Node* element=getAt(k);
        Node* temp=new Node(n);
        Node* nx=element->next;
        temp->prev=element;
        temp->next=nx;
        element->next=temp;
        nx->prev=temp;
        ++size;
    }

    void previncert(int k, int n)
    {
        incert(k, n);
    }

    void couter()
    {
        for(Node* i=head; i!=nullptr; i=i->next)
        {
            cout<<i->data<<" ";
        }
        cout<<endl;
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
        if(head==nullptr || head->next==nullptr) return;
        int* m=new int[size];
        int j=0;
        for(Node* i=head; i!=nullptr; i=i->next, ++j) m[j]=i->data;

        for(int i=0; i<size; ++i)
        {
            int min=m[i], k=i;
            for(int j=i; j<size; ++j) if(m[j]<min){ min=m[j]; k=j; }
            m[k] = m[i];
            m[i] = min;
        }

        j=0;
        for(Node* i=head; i!=nullptr; i=i->next, ++j){
            i->data=m[j];
            cout<<i->data<<" ";
        }
        cout<<endl;
        delete[] m;
    }

    void del()
    {
        while(head!=nullptr) popfront();
    }

    void deleter(int col, int ind)
    {
        if(ind<0 || ind>size || col<=0)
        {
            cout << "Incorrect parameters" << endl;
            return;
        }
        for(int i=0; i<col; ++i)
        {
            Node* element=getAt(ind);
            if(element == nullptr) break;
            if(element == head) popfront();
            else if(element == tail) popback();
            else {
                Node* p=element->prev;
                Node* nx=element->next;
                p->next=nx;
                nx->prev=p;
                delete element;
                --size;
            }
        }
    }
};

int main()
{
    setlocale(LC_ALL,".65001");
    int k, ind, col; 
    cin>>k;
    List list;
    cout<<"Ввод: ";
    for(int i=0; i<k; ++i)
    {
        int n; cin>>n;
        list.pushback(n);
    }
    list.couter();
    cout << endl << "Добавление элемента в начало: "; cin >> k;
    list.pushfront(k);
    list.couter();
    cout << endl << "Добавление элемента в конец: "; cin >> k;
    list.pushback(k);
    list.couter();
    cout << endl << "Добавление элемента по индексу: "; cin >> ind >> k;
    list.incert(ind, k);
    list.couter();
    cout << endl << "Добавление элемента перед элементом с индексом: "; cin >> ind >> k;
    list.previncert(ind, k);
    list.couter();
    cout << endl << "Добавление элемента после элемента с индексом: "; cin >> ind >> k;
    list.postincert(ind, k);
    list.couter();
    cout << endl << "Удаление k элементов: "; cin >> col >> ind;
    list.deleter(col, ind);
    list.couter();
    cout << endl << "Добавление k элементов: "; cin >> col >> ind;
    list.newelements(col, ind);
    list.couter();
    cout << endl << "Отсортированный список по возрастанию: ";
    list.sorter();
    list.del();
    return 0;
}