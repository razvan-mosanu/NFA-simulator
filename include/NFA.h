#ifndef NFA_H
#define NFA_H
#include <unordered_map>
#include <vector>
#include <string>
#include <fstream>
#include <set>

class NFA
{
private:
    std::unordered_map<std::string, int> fr;
    std::unordered_map<int, int> f;
    std::vector<std::string> litere, cuvinte;
    std::vector<std::vector<std::pair<int, std::string>>> L;
    std::string s, aux;
    std::set<std::string> inceput;
    int nr_stari, nr_litere, nr_stari_finale;
    void Citire_stari(std::ifstream& fin);
    void Citire_stari_finale(std::ifstream& fin);
    void Citire_litere(std::ifstream& fin);
    void Citire_cuvinte(std::ifstream& fin);
    void Facere_Graf(std::ifstream& fin);
    void Citire_stare_initiala(std::ifstream& fin);
    std::string CelMaiLungSimbol(const std::string &cuv, int poz);
    std::vector<int> Gaseste_Toate(int x, std::string litera);
public:
    NFA();
    ~NFA() = default;
    void Citire(const std::string &fisier);
    void Prelucrare(const std::string &fisier);
};

#endif // NFA_H
