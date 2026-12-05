#pragma once
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <cmath>
struct Vertice {float x,y,z,u,v;};
inline std::vector<Vertice> carregarCasa(const char* nome){
    std::ifstream arquivo(nome);if(!arquivo)throw std::runtime_error(std::string("Arquivo nao encontrado: ")+nome);
    std::string linha;std::vector<Vertice> vertices;std::vector<float> pos;
    // Cada vertice tem uma linha XYZ e outra linha UV; 3 vertices por triangulo.
    while(std::getline(arquivo,linha)){
        std::replace(linha.begin(),linha.end(),',',' ');std::istringstream dados(linha);std::vector<float> v;float n;
        while(dados>>n){if(!std::isfinite(n))throw std::runtime_error("Valor invalido");v.push_back(n);}
        if(!dados.eof())throw std::runtime_error("Valor nao numerico no modelo");
        if(v.empty())continue;
        if(pos.empty()){if(v.size()!=3)throw std::runtime_error("Esperado XYZ");pos=v;}
        else{if(v.size()!=2)throw std::runtime_error("Esperado UV");vertices.push_back({pos[0],pos[1],pos[2],v[0],v[1]});pos.clear();}
    }
    if(!pos.empty()||vertices.empty()||vertices.size()%3!=0)throw std::runtime_error("Modelo com triangulo incompleto");
    return vertices;
}
