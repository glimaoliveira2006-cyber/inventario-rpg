#include "Inventario.hpp"
#include <stdexcept>

Inventario::Inventario(const Personagem& dono) : dono(dono) {
}

void Inventario::coletar(const std::string& nome, int peso, int quantidade) {
    if (nome.find(';') != std::string::npos) {
        throw std::invalid_argument("Nome invalido.");
    }

    std::map<std::string, Item>::iterator it = itens.find(nome);

    int pesoAdicionado;
    if (it != itens.end()) {
        pesoAdicionado = it->second.getPeso() * quantidade;
    } else {
        pesoAdicionado = peso * quantidade;
    }

    if (pesoTotal() + pesoAdicionado > dono.getLimitePeso()) {
        throw std::invalid_argument("Peso acima do limite.");
    }

    if (it != itens.end()) {
        it->second.somarQuantidade(quantidade);
    } else {
        itens[nome] = Item(nome, peso, quantidade);
    }
}

void Inventario::usar(const std::string& nome) {
    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end()) {
        throw std::invalid_argument("Item nao encontrado.");
    }

    it->second.retirarQuantidade(1);
    if (it->second.getQuantidade() == 0) {
        itens.erase(it);
    }
}

void Inventario::descartar(const std::string& nome) {
    std::map<std::string, Item>::iterator it = itens.find(nome);
    if (it == itens.end()) {
        throw std::invalid_argument("Item nao encontrado.");
    }

    itens.erase(it);
}

bool Inventario::buscar(const std::string& nome, Item& resultado) const {
    std::map<std::string, Item>::const_iterator it = itens.find(nome);
    if (it == itens.end()) {
        return false;
    }

    resultado = it->second;
    return true;
}

std::list<Item> Inventario::listar() const {
    std::list<Item> copia;
    std::map<std::string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        copia.push_back(it->second);
    }
    copia.sort();
    return copia;
}

int Inventario::pesoTotal() const {
    int total = 0;
    std::map<std::string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        total = total + it->second.pesoTotal();
    }
    return total;
}

bool Inventario::vazio() const {
    return itens.empty();
}

void Inventario::definirItem(const std::string& nome, int peso, int quantidade) {
    if (nome.find(';') != std::string::npos) {
        throw std::invalid_argument("Nome invalido.");
    }
    itens[nome] = Item(nome, peso, quantidade);
}

const Personagem& Inventario::getDono() const {
    return dono;
}
