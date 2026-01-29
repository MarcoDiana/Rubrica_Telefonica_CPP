#include "contact.hpp"

// Costruttore: inizializza un oggetto Contact.
// Utilizza std::move per evitare copie inutili delle stringhe.
Contact::Contact(int id, std::string n, std::string c, std::string t,
                 std::string e, std::string i)
    : id(id), nome(std::move(n)), cognome(std::move(c)), telefono(std::move(t)),
      email(std::move(e)), indirizzo(std::move(i)) {}
