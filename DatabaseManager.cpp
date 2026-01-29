#include "DatabaseManager.hpp"
#include <iostream>

DatabaseManager::DatabaseManager(const std::string &dbPath) {
  // Apre la connessione al database SQLite
  if (sqlite3_open(dbPath.c_str(), &db) == SQLITE_OK) {
    isOpen = true;
  } else {
    isOpen = false;
    std::cerr << "Errore DB: " << sqlite3_errmsg(db) << std::endl;
  }
}

DatabaseManager::~DatabaseManager() {
  // Chiude la connessione alla distruzione dell'oggetto
  if (isOpen)
    sqlite3_close(db);
}

bool DatabaseManager::initTable() {
  if (!isOpen)
    return false;
  // Crea la tabella 'contacts' se non esiste già
  // Tabella aggiornata con email e indirizzo
  const char *sql =
      "CREATE TABLE IF NOT EXISTS contacts ("
      "id INTEGER PRIMARY KEY AUTOINCREMENT, "
      "nome TEXT, cognome TEXT, telefono TEXT, email TEXT, indirizzo TEXT);";
  char *err = nullptr;
  if (sqlite3_exec(db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
    sqlite3_free(err);
    return false;
  }
  return true;
}

bool DatabaseManager::insertContact(const std::string &nome,
                                    const std::string &cognome,
                                    const std::string &tel,
                                    const std::string &email,
                                    const std::string &addr) {
  if (!isOpen)
    return false;
  // Usa prepared statement per evitare SQL Injection e gestire caratteri
  // speciali
  const char *sql = "INSERT INTO contacts (nome, cognome, telefono, email, "
                    "indirizzo) VALUES (?, ?, ?, ?, ?);";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
  sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, cognome.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 3, tel.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 4, email.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 5, addr.c_str(), -1, SQLITE_STATIC);
  int rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);
  return rc == SQLITE_DONE;
}

bool DatabaseManager::updateContact(int id, const std::string &nome,
                                    const std::string &cognome,
                                    const std::string &tel,
                                    const std::string &email,
                                    const std::string &addr) {
  if (!isOpen)
    return false;
  // Aggiorna un contatto esistente basandosi sull'ID
  const char *sql = "UPDATE contacts SET nome=?, cognome=?, telefono=?, "
                    "email=?, indirizzo=? WHERE id=?;";
  sqlite3_stmt *stmt;
  sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
  sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 2, cognome.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 3, tel.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 4, email.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_text(stmt, 5, addr.c_str(), -1, SQLITE_STATIC);
  sqlite3_bind_int(stmt, 6, id);
  int rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);
  return rc == SQLITE_DONE;
}

bool DatabaseManager::deleteContact(int id) {
  if (!isOpen)
    return false;

  // Elimina fisicamente il record dal database
  const char *sql = "DELETE FROM contacts WHERE id = ?;";
  sqlite3_stmt *stmt;

  // Prepara la query
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
    return false;
  }

  // Collega l'ID al punto interrogativo
  sqlite3_bind_int(stmt, 1, id);

  // Esegui
  int rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt);

  return rc == SQLITE_DONE;
}

std::vector<Contact> DatabaseManager::getAllContacts() {
  std::vector<Contact> list;
  if (!isOpen)
    return list;
  // Seleziona tutti i campi necessari per costruire gli oggetti Contact
  const char *sql =
      "SELECT id, nome, cognome, telefono, email, indirizzo FROM contacts;";
  sqlite3_stmt *stmt;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
    while (sqlite3_step(stmt) == SQLITE_ROW) {
      int id = sqlite3_column_int(stmt, 0);
      const char *n = (const char *)sqlite3_column_text(stmt, 1);
      const char *c = (const char *)sqlite3_column_text(stmt, 2);
      const char *t = (const char *)sqlite3_column_text(stmt, 3);
      const char *e = (const char *)sqlite3_column_text(stmt, 4); // Nuovo
      const char *a = (const char *)sqlite3_column_text(stmt, 5); // Nuovo

      list.emplace_back(id, n ? n : "", c ? c : "", t ? t : "", e ? e : "",
                        a ? a : "");
    }
  }
  sqlite3_finalize(stmt);
  return list;
}
