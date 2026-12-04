#include "Persistencia.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

static std::vector<std::string> separar(const std::string& linha) {
    std::vector<std::string> campos;
    std::string campo;
    std::istringstream iss(linha);
    while (std::getline(iss, campo, ';')) {
        campos.push_back(campo);
    }
    if (!linha.empty() && linha[linha.size() - 1] == ';') {
        campos.push_back("");
    }
    return campos;
}

static int paraInteiro(const std::string& texto) {
    std::istringstream iss(texto);
    int valor = 0;
    std::string resto;
    if (!(iss >> valor) || (iss >> resto)) {
        throw std::runtime_error("Arquivo invalido.");
    }
    return valor;
}

bool Persistencia::carregar(const std::string& caminho, std::string& nomePersonagem,
                            int& limitePeso, std::list<Item>& itens) const {
    std::ifstream arquivo(caminho.c_str());
    if (!arquivo.is_open()) {
        return false;  // arquivo nao existe: o programa comeca vazio
    }

    std::string linha;
    if (!std::getline(arquivo, linha)) {
        throw std::runtime_error("Arquivo invalido.");
    }

    std::vector<std::string> campos = separar(linha);
    if (campos.size() != 2 || campos[0].empty()) {
        throw std::runtime_error("Arquivo invalido.");
    }
    std::string nome = campos[0];
    int limite = paraInteiro(campos[1]);
    if (limite <= 0) {
        throw std::runtime_error("Arquivo invalido.");
    }

    std::list<Item> lidos;
    while (std::getline(arquivo, linha)) {
        campos = separar(linha);
        if (campos.size() != 3 || campos[0].empty()) {
            throw std::runtime_error("Arquivo invalido.");
        }
        int peso = paraInteiro(campos[1]);
        int quantidade = paraInteiro(campos[2]);
        if (peso <= 0 || quantidade <= 0) {
            throw std::runtime_error("Arquivo invalido.");
        }
        lidos.push_back(Item(campos[0], peso, quantidade));
    }

    long long total = 0;
    std::list<Item>::const_iterator it;
    for (it = lidos.begin(); it != lidos.end(); ++it) {
        total += static_cast<long long>(it->getPeso()) * it->getQuantidade();
    }
    if (total > limite) {
        throw std::runtime_error("Arquivo invalido: peso acima do limite.");
    }

    nomePersonagem = nome;
    limitePeso = limite;
    itens = lidos;
    return true;
}

void Persistencia::salvar(const std::string& caminho, const std::string& nomePersonagem,
                          int limitePeso, const std::list<Item>& itens) const {
    std::ofstream arquivo(caminho.c_str());
    if (!arquivo.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para escrita.");
    }

    arquivo << nomePersonagem << ";" << limitePeso << "\n";
    std::list<Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        arquivo << it->getNome() << ";" << it->getPeso() << ";" << it->getQuantidade() << "\n";
    }

    if (!arquivo.good()) {
        throw std::runtime_error("Erro ao salvar o arquivo.");
    }
}
