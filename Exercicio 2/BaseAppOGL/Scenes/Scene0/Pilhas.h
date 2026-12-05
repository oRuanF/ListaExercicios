#pragma once
#include <array>
#include <vector>
#include <random>
struct Cor {float r,g,b;};
struct Pilhas {
    std::array<std::vector<Cor>,5> colunas;
    std::mt19937 rng{std::random_device{}()};int ultima=-1;
    int total() const {int n=0;for(const auto& p:colunas)n+=int(p.size());return n;}
    void limpar(){for(auto& p:colunas)p.clear();ultima=-1;}
    void passo(){
        if(total()==50)limpar(); // reinicia no segundo seguinte, sem ultrapassar 10 por pilha
        std::vector<int> livres;for(int i=0;i<5;i++)if(colunas[i].size()<10)livres.push_back(i);
        std::uniform_int_distribution<int> escolha(0,int(livres.size())-1);ultima=livres[escolha(rng)];
        std::uniform_real_distribution<float> cor(.12f,1.f);colunas[ultima].push_back({cor(rng),cor(rng),cor(rng)});
    }
};
