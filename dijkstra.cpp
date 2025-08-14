#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

struct Element
{
    int Waga;
    int Wierzchołek;

    // Odwrócone porównanie (min-heap) – mniejsza waga ma wyższy priorytet
    bool operator>(const Element &inny) const
    {
        return Waga > inny.Waga;
    }
};

void DIJ(vector<vector<Element>> tablicaPolaczen)
{
    priority_queue<Element, vector<Element>, greater<Element>> klelele;
    klelele.push({0, 0});
    vector<int> tablicaOdleglosci(tablicaPolaczen.size(), INT_MAX);
    vector<int> tablicaDrogi(tablicaPolaczen.size(), -1);
    tablicaOdleglosci[klelele.top().Wierzchołek] = 0;
    while (!klelele.empty())
    {
        Element obecny = klelele.top();
        klelele.pop();
        int temp = tablicaPolaczen[obecny.Wierzchołek].size();
        for (int i = 0; i < temp; i++)
        {
            Element sasiad = tablicaPolaczen[obecny.Wierzchołek][i];
            if (tablicaOdleglosci[sasiad.Wierzchołek] > tablicaOdleglosci[obecny.Wierzchołek] + sasiad.Waga)
            {
                klelele.push(sasiad);
                tablicaOdleglosci[sasiad.Wierzchołek] = tablicaOdleglosci[obecny.Wierzchołek] + sasiad.Waga;
                tablicaDrogi[sasiad.Wierzchołek] = obecny.Wierzchołek;
            }
        }
    }
    if (tablicaOdleglosci[tablicaPolaczen.size()-1] == INT_MAX)
    {
        cout << "NIE";
    }
    else
    {
        vector<int> droga;
        int obecnyWierzcholek = tablicaPolaczen.size() - 1;
        droga.push_back(obecnyWierzcholek);
        while (obecnyWierzcholek != 0)
        {
            obecnyWierzcholek = tablicaDrogi[obecnyWierzcholek];
            droga.push_back(obecnyWierzcholek);
        }
        cout << droga.size() - 1 << endl;
        for (int i = droga.size() - 1; i >= 0; i--)
        {
            cout << droga[i] + 1 << " ";
        }
    }
    return;
}

int main()
{
    int wierzcholki, krawedzie;
    cin >> wierzcholki >> krawedzie;
    vector<vector<Element>> tablicaPolaczen(wierzcholki);

    for (int i = 0; i < krawedzie; i++)
    {
        int temp1, temp2, temp3;
        cin >> temp1 >> temp2 >> temp3;
        temp1--;
        temp2--;
        tablicaPolaczen[temp1].push_back({temp3, temp2});
        tablicaPolaczen[temp2].push_back({temp3, temp1});
    }
    DIJ(tablicaPolaczen);
}