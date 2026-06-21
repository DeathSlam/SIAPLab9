#include <iostream>
#include <cstring>
#include <vector>
#include <string>

using namespace std;


template <class T>
void Sort(T array[], size_t size)
{
    for (size_t i = 0; i < size - 1; i++)
        for (size_t j = size - 1; i < j; j--)
            if (array[i] > array[j])
            {
                T tmp = array[j];
                array[j] = array[j - 1];
                array[j - 1] = tmp;
               
            }
}


class Money
{
    long dollars;
    int cents;
public:
    Money() {}
    Money(long d, int c) : dollars(d), cents(c) {}

    int operator>(const Money& amt) const
    {
        return (dollars > amt.dollars) ||
            ((dollars == amt.dollars) && (cents > amt.cents));
    }

    friend ostream& operator<<(ostream& os, const Money& amt)
    {
        os << "$" << amt.dollars << '.' << amt.cents;
        return os;
    }
};

void demoSortMoney()
{
    cout << "--- 1) Шаблон Sort, применённый к типу Money ---\n";
    Money mas[] = { Money(19, 10), Money(99, 99), Money(99, 95), Money(19, 95) };
    size_t n = sizeof(mas) / sizeof(mas[0]);
    Sort(mas, n);
    for (size_t i = 0; i < n; i++)
        cout << "mas[" << i << "] = " << mas[i] << '\n';
    cout << '\n';
}


template <class T>
T getmax(T t1, T t2)               
{
    return t1 > t2 ? t1 : t2;
}

template <class T>
T getmax(T t[], size_t size)       
{
    T retval = t[0];
    for (size_t i = 1; i < size; i++)
        if (t[i] > retval) retval = t[i];
    return retval;
}


char* getmax(char* s1, char* s2)
{
    return strcmp(s1, s2) > 0 ? s1 : s2;
}

void demoOverloadAndSpecialization()
{
    cout << "--- 2) Перегрузка и специализация шаблонов getmax ---\n";
    int i1 = 3, i2 = 5;
    int mas[] = { 3, 9, 5, 8 };
    cout << "max int(3,5) = " << getmax(i1, i2) << '\n';
    cout << "max int[]    = " << getmax(mas, sizeof(mas) / sizeof(mas[0])) << '\n';

    char s1[] = "строка1";
    char s2[] = "строка2";
    cout << "max str      = " << getmax(s1, s2)
        << "  (используется специализация для char*)\n\n";
}


template <class T>
class TStack
{
protected:
    int numItem;
    T* item;
    int capacity;
public:
    TStack(size_t size = 10) : numItem(0), capacity((int)size)
    {
        item = new T[size];
    }
    ~TStack() { delete[] item; }

    void push(T t) { item[numItem++] = t; }
    T pop() { return item[--numItem]; }
    bool empty() const { return numItem == 0; }
    T top() const { return item[numItem - 1]; }
};


bool sortRailwayCars(const vector<int>& in, const vector<int>& out, vector<string>& log)
{
    TStack<int> stack(in.size() + 1);
    size_t i = 0, j = 0;
    int safety = 0;
    int maxSteps = (int)(in.size() * 3 + 10);

    while (j < out.size())
    {
        if (safety++ > maxSteps) return false; 

        if (i < in.size() && in[i] == out[j])
        {
            log.push_back("Вагон " + to_string(in[i]) + ": вход -> выход (напрямую)");
            i++; j++;
        }
        else if (!stack.empty() && stack.top() == out[j])
        {
            log.push_back("Вагон " + to_string(stack.top()) + ": тупик -> выход");
            stack.pop();
            j++;
        }
        else if (i < in.size())
        {
            log.push_back("Вагон " + to_string(in[i]) + ": вход -> тупик");
            stack.push(in[i]);
            i++;
        }
        else
        {
            return false; 
        }
    }
    return true;
}

void demoRailwaySort()
{
    cout << "--- 3) Сортировка железнодорожного состава через тупик (TStack) ---\n";

    
    {
        vector<int> in = { 1, 5, 3 };
        vector<int> out = { 5, 3, 1 };
        vector<string> log;
        cout << "Вход:  ";
        for (int v : in) cout << v << ' ';
        cout << "\nЖелаемый выход: ";
        for (int v : out) cout << v << ' ';
        cout << '\n';

        if (sortRailwayCars(in, out, log))
        {
            cout << "Результат: ДОСТИЖИМО. Последовательность операций:\n";
            for (auto& s : log) cout << "  " << s << '\n';
        }
        else
        {
            cout << "Результат: порядок недостижим при помощи одного тупика.\n";
        }
        cout << '\n';
    }


    {
        vector<int> in = { 1, 2, 3 };
        vector<int> out = { 3, 1, 2 };
        vector<string> log;
        cout << "Вход:  ";
        for (int v : in) cout << v << ' ';
        cout << "\nЖелаемый выход: ";
        for (int v : out) cout << v << ' ';
        cout << '\n';

        if (sortRailwayCars(in, out, log))
        {
            cout << "Результат: ДОСТИЖИМО. Последовательность операций:\n";
            for (auto& s : log) cout << "  " << s << '\n';
        }
        else
        {
            cout << "Результат: порядок НЕДОСТИЖИМ при помощи одного тупика "
                "(подтверждает, что не любая перестановка реализуема стеком).\n";
        }
        cout << '\n';
    }
}

int main()
{
    cout << "===== Демонстрация: Лабораторная работа 9 =====\n\n";
    demoSortMoney();
    demoOverloadAndSpecialization();
    demoRailwaySort();
    return 0;
}
