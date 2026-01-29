#pragma once
#include <string>
#include <vector>
#include "sqlite3.h"
#include "Contact.hpp"

class DatabaseManager {
private:
    sqlite3* db;
    bool isOpen;

public:
    DatabaseManager(const std::string& dbPath);
    ~DatabaseManager();

    bool initTable();
    bool insertContact(const std::string& nome, const std::string& cognome, const std::string& tel, const std::string& email, const std::string& addr);

    // Modifica contatto esistente
    bool updateContact(int id, const std::string& nome, const std::string& cognome, const std::string& tel, const std::string& email, const std::string& addr);

    bool deleteContact(int id);
    std::vector<Contact> getAllContacts();
};