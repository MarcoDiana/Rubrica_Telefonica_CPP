#include "ConsoleUI.hpp"
#include "DatabaseManager.hpp"
#include "PhoneBook.hpp"


// Codici tasti per la gestione dell'input
#define KEY_ESC 27
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_CTRL_A 1
#define KEY_CTRL_D 4
#define KEY_CTRL_E 5 // Ctrl+E code
#define KEY_BACKSPACE 8
#define KEY_ENTER 13

int main() {
  // Inizializzazione Database e Tabella
  DatabaseManager db("rubrica.db");
  if (!db.initTable())
    return -1;

  PhoneBook rubrica(db);
  ConsoleUI ui(80, 25);
  ui.init();

  // Stato dell'applicazione
  bool running = true;
  int selectedIndex = 0;
  int scrollOffset = 0;
  int rowsPerPage = 15;
  std::string currentSearch = "";

  // Loop principale
  while (running) {
    ui.clear();
    const auto &viewList = rubrica.getViewList();

    // Gestione limiti selezione e scroll
    if (viewList.empty()) {
      selectedIndex = 0;
      scrollOffset = 0;
    } else if (selectedIndex >= viewList.size())
      selectedIndex = viewList.size() - 1;

    ui.drawList(viewList, selectedIndex, scrollOffset, currentSearch);

    // Aggiungi un piccolo hint per i comandi nuovi nel footer
    ui.drawText(2, 24, "INVIO: Dettagli   CTRL+E: Modifica",
                FOREGROUND_INTENSITY);

    ui.render();

    // Gestione Input
    int key = ui.getInput();
    if (key == 0)
      continue;

    // Gestione tasti speciali (frecce direzionali)
    if (key == 224) {
      key = ui.getInput();
      if (key == KEY_UP) {
        if (selectedIndex > 0) {
          selectedIndex--;
          if (selectedIndex < scrollOffset)
            scrollOffset = selectedIndex;
        }
      } else if (key == KEY_DOWN) {
        if (selectedIndex < viewList.size() - 1) {
          selectedIndex++;
          if (selectedIndex >= scrollOffset + rowsPerPage)
            scrollOffset++;
        }
      }
    }
    // INVIO: Mostra Dettagli Contatto
    else if (key == KEY_ENTER) {
      if (!viewList.empty()) {
        const Contact &c = rubrica.getContact(selectedIndex);
        ui.showDetails(c); // Apre il box, aspetta invio, poi torna qui
        ui.clear();        // Pulisce al ritorno
      }
    }
    // CTRL+A: Aggiungi Nuovo Contatto
    else if (key == KEY_CTRL_A) {
      std::string n = ui.inputDialog("Nome:");
      if (n.empty())
        continue;
      std::string c = ui.inputDialog("Cognome:");
      std::string t = ui.inputDialog("Telefono:");
      std::string e = ui.inputDialog("Email:");
      std::string a = ui.inputDialog("Indirizzo:");

      rubrica.add(n, c, t, e, a);
      currentSearch = "";
      rubrica.filter(""); // Reset ricerca
    }
    // CTRL+E: Modifica Contatto Selezionato
    else if (key == KEY_CTRL_E) {
      if (!viewList.empty()) {
        const Contact &old = rubrica.getContact(selectedIndex);

        // Passiamo il valore vecchio come default, così l'utente lo corregge
        std::string n = ui.inputDialog("Nome:", old.getNome());
        if (n.empty())
          continue; // Se cancella tutto e preme ESC, annulla

        std::string c = ui.inputDialog("Cognome:", old.getCognome());
        std::string t = ui.inputDialog("Telefono:", old.getTelefono());
        std::string e = ui.inputDialog("Email:", old.getEmail());
        std::string a = ui.inputDialog("Indirizzo:", old.getIndirizzo());

        rubrica.edit(selectedIndex, n, c, t, e, a);
      }
    }
    // CTRL+D: Cancella Contatto
    else if (key == KEY_CTRL_D) {
      if (!viewList.empty())
        rubrica.remove(selectedIndex);
    }
    // ESC: Esci dall'applicazione
    else if (key == KEY_ESC) {
      running = false;
    }
    // Gestione Ricerca (Backspace e caratteri stampabili)
    else if (key == KEY_BACKSPACE) {
      if (!currentSearch.empty()) {
        currentSearch.pop_back();
        // Aggiorna il filtro in tempo reale
        rubrica.filter(currentSearch);
        selectedIndex = 0;
        scrollOffset = 0;
      }
    } else if (key >= 32 && key <= 126) {
      if (currentSearch.length() < 30) {
        currentSearch += (char)key;
        rubrica.filter(currentSearch);
        selectedIndex = 0;
        scrollOffset = 0;
      }
    }
  }

  ui.cleanup();
  return 0;
}
