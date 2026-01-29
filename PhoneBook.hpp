#pragma once
#include <vector>
#include <string>
#include "Contact.hpp"
#include "DatabaseManager.hpp"

class PhoneBook {
private:
    std::vector<Contact> allContacts;      // Tutti i dati
    std::vector<Contact> filteredContacts; // Quelli visibili ora
    DatabaseManager& db;

public:
    PhoneBook(DatabaseManager& dbRef);

    void load(); // Ricarica dal DB
    void add(const std::string& n, const std::string& c, const std::string& t, const std::string& e, const std::string& a);
    void edit(int index, const std::string& n, const std::string& c, const std::string& t, const std::string& e, const std::string& a);
    // Rimuove l'elemento all'indice VISIVO specificato
    void remove(int index);
    void filter(const std::string& query); // Logica di ricerca

    // Helper per ottenere un contatto specifico (per la visualizzazione dettagli)
    const Contact& getContact(int index) const;

    // Restituisce la lista da disegnare (filtrata)
    const std::vector<Contact>& getViewList() const;
};