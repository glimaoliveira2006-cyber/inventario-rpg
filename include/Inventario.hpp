#ifndef INVENTARIO_HPP
#define INVENTARIO_HPP

#include <map>
#include <list>
#include <string>
#include "Item.hpp"
#include "Personagem.hpp"

class Inventario {
private:
    Personagem dono;
    std::map<std::string, Item> itens;

public:
    Inventario(const Personagem& dono);
    void coletar(const std::string& nome, int peso, int quantidade);
    void usar(const std::string& nome);
    void descartar(const std::string& nome);
    bool buscar(const std::string& nome, Item& resultado) const;
    std::list<Item> listar() const;
    int pesoTotal() const;
    bool vazio() const;
    void definirItem(const std::string& nome, int peso, int quantidade);
    const Personagem& getDono() const;
};

#endif
