#pragma once
#include <string>

class Contact {
private:
    int id;
    std::string nome;
    std::string cognome;
    std::string telefono;
    std::string email;     // NUOVO
    std::string indirizzo; // NUOVO

public:
    Contact(int id, std::string n, std::string c, std::string t, std::string e = "", std::string i = "");

    int getId() const { return id; }
    std::string getNome() const { return nome; }
    std::string getCognome() const { return cognome; }
    std::string getTelefono() const { return telefono; }
    std::string getEmail() const { return email; }       // NUOVO
    std::string getIndirizzo() const { return indirizzo; } // NUOVO
};