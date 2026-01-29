#include "PhoneBook.hpp"
#include <algorithm>
#include <cctype>

PhoneBook::PhoneBook(DatabaseManager &dbRef) : db(dbRef) { load(); }

void PhoneBook::load() {
  // Recupera tutti i contatti dal DB
  allContacts = db.getAllContacts();
  // Ordina alfabeticamente per cognome e poi nome
  std::sort(allContacts.begin(), allContacts.end(),
            [](const Contact &a, const Contact &b) {
              if (a.getCognome() != b.getCognome())
                return a.getCognome() < b.getCognome();
              return a.getNome() < b.getNome();
            });
  // Inizialmente i contatti filtrati sono tutti i contatti
  filteredContacts = allContacts;
}

void PhoneBook::add(const std::string &n, const std::string &c,
                    const std::string &t, const std::string &e,
                    const std::string &a) {
  if (db.insertContact(n, c, t, e, a)) {
    load();
  }
}

void PhoneBook::edit(int index, const std::string &n, const std::string &c,
                     const std::string &t, const std::string &e,
                     const std::string &a) {
  if (index < 0 || index >= filteredContacts.size())
    return;
  int idReale = filteredContacts[index].getId();

  if (db.updateContact(idReale, n, c, t, e, a)) {
    load();
  }
}

const Contact &PhoneBook::getContact(int index) const {
  // Restituisce il contatto dalla lista filtrata (quella visibile a schermo)
  return filteredContacts[index]; // Assumiamo indice valido controllato dal
                                  // main
}

void PhoneBook::remove(int index) {
  if (index < 0 || index >= filteredContacts.size())
    return;

  // Recupera l'ID reale dal contatto visualizzato
  // È importante usare l'ID del DB, non l'indice della lista
  int idReale = filteredContacts[index].getId();

  if (db.deleteContact(idReale)) {
    load();
  }
}

// Funzione Helper per convertire stringa in minuscolo
std::string toLower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(),
                 [](unsigned char c) { return std::tolower(c); });
  return s;
}

void PhoneBook::filter(const std::string &query) {
  // Se la query è vuota, mostra tutto
  if (query.empty()) {
    filteredContacts = allContacts;
    return;
  }

  filteredContacts.clear();
  std::string q = toLower(query);

  // Itera su tutti i contatti e mantiene solo quelli che matchano la query
  for (const auto &contact : allContacts) {
    // Cerca la query dentro Nome, Cognome o Telefono
    // std::string::npos significa "non trovato"
    if (toLower(contact.getNome()).find(q) != std::string::npos ||
        toLower(contact.getCognome()).find(q) != std::string::npos ||
        toLower(contact.getTelefono()).find(q) != std::string::npos) {

      filteredContacts.push_back(contact);
    }
  }
}

const std::vector<Contact> &PhoneBook::getViewList() const {
  return filteredContacts;
}
