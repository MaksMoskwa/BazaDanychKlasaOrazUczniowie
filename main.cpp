
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
using namespace std;


//------------------------------------------------


class Uczen
{
public:
    string imie;
    string nazwisko;
    string nazwaKlasy;
    int numer;

    bool Wczytaj(ifstream &plik);
    void Zapisz(ofstream &plik);
    void Wypisz();
};

bool Uczen::Wczytaj(ifstream &plik)
{
    if(plik >> imie >> nazwisko >> nazwaKlasy >> numer)
    {
        return true;
    }

    return false;
}

void Uczen::Zapisz(ofstream &plik)
{
    plik << imie << " " << nazwisko << " "
         << nazwaKlasy << " " << numer << endl;
}

void Uczen::Wypisz()
{
    cout << imie << " " << nazwisko << " "
         << nazwaKlasy << " " << numer << endl;
}


//------------------------------------------------


class Klasa
{
public:
    string nazwa;
    vector<Uczen> uczniowie;
    int rozmiar = 0;

    void SortujNazwiska();
    void Wypisz();
    void Wczytaj(string nazwaKlasy);
    void ZapiszDoPliku(ofstream &plik);
};

void Klasa::SortujNazwiska()
{
    for(int i = 0; i < rozmiar; i++)
    {
        for(int j = i + 1; j < rozmiar; j++)
        {
            if(uczniowie[i].nazwisko > uczniowie[j].nazwisko)
            {
                Uczen pomoc;
                pomoc = uczniowie[i];
                uczniowie[i] = uczniowie[j];
                uczniowie[j] = pomoc;
            }
        }
    }
}

void Klasa::Wypisz()
{
    for(int i = 0; i < rozmiar; i++)
    {
        uczniowie[i].Wypisz();
    }
}

void Klasa::Wczytaj(string nazwaKlasy)
{
    nazwa = nazwaKlasy;

    uczniowie.clear();
    rozmiar = 0;

    ifstream plik("odczyt.txt");

    if(!plik)
    {
        return;
    }

    Uczen u;

    while(u.Wczytaj(plik))
    {
        if(u.nazwaKlasy == nazwa)
        {
            uczniowie.push_back(u);
            rozmiar++;
        }
    }

    plik.close();
}

void Klasa::ZapiszDoPliku(ofstream &plik)
{
    for(int i = 0; i < rozmiar; i++)
    {
        uczniowie[i].Zapisz(plik);
    }
}


//------------------------------------------------


class Szkola
{
public:
    vector<Klasa> klasy;
    int rozmiar = 0;

    void SortujKlasy();
    void Wypisz();
    bool Wczytaj();
    bool Zapisz();
};

void Szkola::SortujKlasy()
{
    for(int i = 0; i < rozmiar; i++)
    {
        for(int j = i + 1; j < rozmiar; j++)
        {
            if(klasy[i].nazwa > klasy[j].nazwa)
            {
                Klasa pomoc;
                pomoc = klasy[i];
                klasy[i] = klasy[j];
                klasy[j] = pomoc;
            }
        }
    }
}

void Szkola::Wypisz()
{
    for(int i = 0; i < rozmiar; i++)
    {
        klasy[i].Wypisz();
    }
}

bool Szkola::Wczytaj()
{
    klasy.clear();
    rozmiar = 0;

    vector<string> nazwyKlas;

    ifstream plik("odczyt.txt");

    if(!plik)
    {
        return false;
    }

    Uczen u;

    // Wczytanie nazw klas

    while(u.Wczytaj(plik))
    {
        bool znaleziono = false;

        for(int i = 0; i < nazwyKlas.size(); i++)
        {
            if(nazwyKlas[i] == u.nazwaKlasy)
            {
                znaleziono = true;
            }
        }

        if(znaleziono == false)
        {
            nazwyKlas.push_back(u.nazwaKlasy);
        }
    }

    plik.close();

    // Wczytanie uczniow do klas

    for(int i = 0; i < nazwyKlas.size(); i++)
    {
        Klasa k;

        k.Wczytaj(nazwyKlas[i]);

        if(k.rozmiar > 0)
        {
            klasy.push_back(k);
            rozmiar++;
        }
    }

    if(rozmiar > 0)
    {
        return true;
    }

    return false;
}

bool Szkola::Zapisz()
{
    ofstream plik("zapis.txt");

    if(!plik)
    {
        return false;
    }

    for(int i = 0; i < rozmiar; i++)
    {
        klasy[i].ZapiszDoPliku(plik);
    }

    plik.close();

    if(!plik.fail())
    {
        return true;
    }

    return false;
}


//------------------------------------------------


int main()
{
    Szkola s;

    int wybor;
    bool wczytano = false;

    do
    {
        cout << endl;
        cout << "========== MENU ==========" << endl;
        cout << "1. Sortuj uczniow wedlug nazwisk" << endl;
        cout << "2. Sortuj klasy wedlug nazw" << endl;
        cout << "3. Sortuj wszystko (tak wszystko )" << endl;
        cout << "4. Wypisz dane" << endl;
        cout << "5. Zapisz dane do pliku" << endl;
        cout << "6. Wczytaj dane z pliku" << endl;
        cout << "0. Zmykaj z programu" << endl;
        cout << "==========================" << endl;

        cout << "Wybierz opcje: ";

        if(!(cin >> wybor))
        {
            cout << "Wpisz poprawny , dobry , aktualnie dostepny , wlasciwy , jedyny sluszny numer" << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            wybor = -1;
        }

        // Sortowanie uczniow

        else if(wybor == 1)
        {
            if(wczytano == false)
            {
                cout << "wjaNeirp tyjczwa enda" << endl;
            }
            else
            {
                for(int i = 0; i < s.rozmiar; i++)
                {
                    s.klasy[i].SortujNazwiska();
                }

                cout << "Posortowano uczniow wedlug nazwisk" << endl;
            }
        }

        // Sortowanie klas

        else if(wybor == 2)
        {
            if(wczytano == false)
            {
                cout << "hmmm , dane wczytaj najpierw" << endl;
            }
            else
            {
                s.SortujKlasy();

                cout << "Posortowano klasy" << endl;
            }
        }

        // Sortowanie wszystkiego

        else if(wybor == 3)
        {
            if(wczytano == false)
            {
                cout << "NaJpIeRw WcZyTaJ dAnE" << endl;
            }
            else
            {
                for(int i = 0; i < s.rozmiar; i++)
                {
                    s.klasy[i].SortujNazwiska();
                }

                s.SortujKlasy();

                cout << "Posortowano " << endl;
            }
        }

        // Wypisywanie danych

        else if(wybor == 4)
        {
            if(wczytano == false)
            {
                cout << "Najpierw wczytaj -=D-=A-=N-=E" << endl;
            }
            else
            {
                cout << endl;
                s.Wypisz();
            }
        }

        // Zapisywanie danych

        else if(wybor == 5)
        {
            if(wczytano == false)
            {
                cout << "Brak danych do zapisania" << endl;
            }
            else
            {
                if(s.Zapisz())
                {
                    cout << "Zapisano dane do pliku" << endl;
                }
                else
                {
                    cout << "Blad zapisu " << endl;
                }
            }
        }

        // Wczytywanie danych

        else if(wybor == 6)
        {
            if(s.Wczytaj())
            {
                wczytano = true;

                cout << "Wczytano dane" << endl;
                cout << "Liczba klas: " << s.rozmiar << endl;
            }
            else
            {
                wczytano = false;

                cout << "NIE NIE NIE NIE NIE NIE NIE" << endl;
                cout << "Sprawdz plik odczyt.txt" << endl;
            }
        }

        // Koniec programu

        else if(wybor == 0)
        {
            cout << "Koniec" << endl;
        }

        else
        {
            cout << "Nie ma takiej o.p.c.j.i." << endl;
        }

    }while(wybor != 0);

    return 0;
}
