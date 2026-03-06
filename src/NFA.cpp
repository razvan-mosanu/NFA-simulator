#include "NFA.h"
#include <fstream>
#include <algorithm>
#include <iostream>

NFA::NFA()
{
    s = aux = "";
    nr_litere = nr_stari = nr_stari_finale = 0;
}

void NFA::Citire_stari(std::ifstream& fin)
{
    getline(fin, s);
    size_t i, n;
    n = s.size();
    for(i=0; i<n; i++)
    {
        if(s[i] == ' ') continue;
        if(s[i] == 'q')
        {
            aux = s[i];
            int nr = 0;
            i++;
            while(i < n && s[i] <= '9' && s[i] >= '0')
            {
                aux += s[i];
                nr = nr * 10 + (s[i] - '0');
                i++;
            }
            i--;
            if(fr.find(aux) == fr.end()) nr_stari = std::max(nr_stari, nr);
            fr[aux] = nr;
        }
    }
}


void NFA::Citire_stari_finale(std::ifstream &fin)
{
    getline(fin, s);
    size_t i, n;
    n = s.size();
    for(i=0; i<n; i++)
    {
        if(s[i] == ' ') continue;
        if(s[i] == 'q')
        {
            aux = s[i];
            int nr = 0;
            i++;
            while(i < n && s[i] <= '9' && s[i] >= '0')
            {
                aux += s[i];
                nr = nr * 10 + (s[i] - '0');
                i++;
            }
            i--;
            if(f.find(nr) == f.end()) nr_stari_finale++;
            f[nr] = 1;
        }
    }
}

void NFA::Citire_litere(std::ifstream &fin)
{
    size_t i, n;
    getline(fin, s);
    n = s.size();
    for(i=0; i<n; i++)
    {
        if(s[i] == ' ') continue;
        aux = s[i];
        i++;
        while(i < n && s[i] != ' ')
        {
            aux += s[i];
            i++;
        }
        i--;
        litere.push_back(aux);
    }
}

void NFA::Citire_cuvinte(std::ifstream &fin)
{
    size_t i, n;
    getline(fin, s);
    n = s.size();
    for(i=0; i<n; i++)
    {
        if(s[i] == ' ') continue;
        aux = s[i];
        i++;
        while(i < n && s[i] != ' ')
        {
            aux += s[i];
            i++;
        }
        i--;
        cuvinte.push_back(aux);
    }
}

void NFA::Facere_Graf(std::ifstream &fin)
{
    L.resize(nr_stari+1, std::vector<std::pair<int, std::string>>());
    std::string x, y, lit;
    while(fin >> x >> y >> lit)
        L[fr[x]].push_back({fr[y], lit});
}

void NFA::Citire_stare_initiala(std::ifstream &fin)
{
    fin >> aux;
    inceput.insert(aux);
    fin.ignore(1000, '\n');
}

std::string NFA::CelMaiLungSimbol(const std::string &cuv, int poz)
{
    std::string best = "";
    for(auto &lit : litere)
    {
        if(poz + lit.size() <= cuv.size() && cuv.substr(poz, lit.size()) == lit)
        {
            if(lit.size() > best.size()) best = lit;
        }
    }
    return best;
}

std::vector<int> NFA::Gaseste_Toate(int x, std::string litera)
{
    std::vector<int> destinatii;
    for (auto &tranzitie : L[x])
        if (tranzitie.second == litera)
            destinatii.push_back(tranzitie.first);
    return destinatii;
}

void NFA::Prelucrare(const std::string &fisier)
{
    std::ofstream fout(fisier);
    size_t i, j, n = cuvinte.size();
    for(i = 0; i < n; i++)
    {
        std::set<int> stari_curente;
        for(auto const& nume : inceput)
            stari_curente.insert(fr[nume]);
        bool blocat = false;
        if(cuvinte[i] == "!")
        {
            fout << "Cuvant vid (!): ";
            bool ok = false;
            for(int s : stari_curente)
                if(f.find(s) != f.end()) ok = true;
            if(ok) fout << "true\n\n";
            else fout << "false\n\n";
            continue;
        }
        for(j = 0; j < cuvinte[i].size();)
        {
            fout << "Suntem in starile: { ";
            for(int s : stari_curente)
                fout << "q" << s << " ";
            fout << "}\n";
            std::string lit = CelMaiLungSimbol(cuvinte[i], j);
            fout << "Citim simbolul: " << lit << "\n";
            if(lit == "")
            {
                blocat = true;
                break;
            }
            std::set<int> stari_urmatoare;
            for(int s : stari_curente)
            {
                std::vector<int> destinatii = Gaseste_Toate(s, lit);
                for(int d : destinatii)
                    stari_urmatoare.insert(d);
            }
            if(stari_urmatoare.empty())
            {
                fout << "Blocaj: Nu mai exista tranzitii posibile.\n";
                blocat = true;
                break;
            }
            stari_curente = stari_urmatoare;
            j += lit.size();
        }
        bool acceptat = false;
        if(!blocat)
        {
            for(int s : stari_curente)
                if(f.find(s) != f.end())
                {
                    acceptat = true;
                    break;
                }
        }
        if(acceptat) fout << "Cuvant acceptat\ntrue\n\n";
        else fout << "Cuvant respins\nfalse\n\n";
    }
    fout.close();
}

void NFA::Citire(const std::string &fisier)
{
    std::ifstream fin(fisier);
    Citire_stari(fin);
    Citire_stari_finale(fin);
    Citire_stare_initiala(fin);
    Citire_litere(fin);
    Citire_cuvinte(fin);
    Facere_Graf(fin);
    fin.close();
}
