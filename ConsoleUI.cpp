#include "ConsoleUI.hpp"
#include <conio.h>

// --- FIX PER I COLORI ---
#ifndef FOREGROUND_WHITE
#define FOREGROUND_WHITE (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)
#endif

// Palette "Professional Dark"
#define COL_BG          0
#define COL_TEXT        (FOREGROUND_WHITE)
#define COL_SELECT      (BACKGROUND_INTENSITY | FOREGROUND_WHITE | FOREGROUND_INTENSITY)
#define COL_HEADER      (FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY)
#define COL_ACCENT      (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY)
#define COL_MUTED       (FOREGROUND_INTENSITY)
#define COL_BOX_BORDER  (FOREGROUND_WHITE | FOREGROUND_INTENSITY)
#define COL_BOX_BG      0

ConsoleUI::ConsoleUI(int w, int h) : width(w), height(h) {
  hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  hInput = GetStdHandle(STD_INPUT_HANDLE);
  buffer.resize((size_t)w * h);
    screenRect = { 0, 0, (short)(w - 1), (short)(h - 1) };
}

void ConsoleUI::init() {
    // Non serve più forzare CP437 perché useremo Unicode diretto
  CONSOLE_CURSOR_INFO cursorInfo;
  GetConsoleCursorInfo(hConsole, &cursorInfo);
  cursorInfo.bVisible = FALSE;
  SetConsoleCursorInfo(hConsole, &cursorInfo);
  SetConsoleWindowInfo(hConsole, TRUE, &screenRect);
}

void ConsoleUI::cleanup() {
  SetConsoleTextAttribute(hConsole, FOREGROUND_WHITE);
  CONSOLE_CURSOR_INFO cursorInfo;
  GetConsoleCursorInfo(hConsole, &cursorInfo);
  cursorInfo.bVisible = TRUE;
  SetConsoleCursorInfo(hConsole, &cursorInfo);
  system("cls");
}

void ConsoleUI::clear() {
    for (auto& cell : buffer) {
    cell.Char.UnicodeChar = L' '; // Nota la 'L' per Wide Char
    cell.Attributes = COL_BG;
  }
}

void ConsoleUI::drawBox(int x, int y, int w, int h, WORD color, bool doubleLine) {
    // Usiamo i codici UNICODE esatti per i bordi (Box Drawing Characters)
    // Nessuna ambiguità con 'Ä'
  wchar_t hLine = doubleLine ? 0x2550 : 0x2500; // ═ o ─
  wchar_t vLine = doubleLine ? 0x2551 : 0x2502; // ║ o │
    wchar_t tl = doubleLine ? 0x2554 : 0x250C; // ╔ o ┌
    wchar_t tr = doubleLine ? 0x2557 : 0x2510; // ╗ o ┐
    wchar_t bl = doubleLine ? 0x255A : 0x2514; // ╚ o └
    wchar_t br = doubleLine ? 0x255D : 0x2518; // ╝ o ┘

  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int idx = (y + i) * width + (x + j);
            if (idx < 0 || (size_t)idx >= buffer.size()) continue;

            buffer[idx].Attributes = color;

                if (i == 0 && j == 0) buffer[idx].Char.UnicodeChar = tl;
                else if (i == 0 && j == w - 1) buffer[idx].Char.UnicodeChar = tr;
                else if (i == h - 1 && j == 0) buffer[idx].Char.UnicodeChar = bl;
                else if (i == h - 1 && j == w - 1) buffer[idx].Char.UnicodeChar = br;
                else if (i == 0 || i == h - 1) buffer[idx].Char.UnicodeChar = hLine;
                else if (j == 0 || j == w - 1) buffer[idx].Char.UnicodeChar = vLine;
                else {
        buffer[idx].Char.UnicodeChar = L' ';
        buffer[idx].Attributes = COL_BOX_BG;
      }
    }
  }
}

void ConsoleUI::drawText(int x, int y, const std::string& text, WORD color) {
    if (y < 0 || y >= height) return;
  for (size_t i = 0; i < text.size(); ++i) {
        if (x + (int)i >= width) break;
    int idx = y * width + (x + (int)i);
    if (idx >= 0 && (size_t)idx < buffer.size()) {
      // Conversione semplice da char a wchar_t
      buffer[idx].Char.UnicodeChar = (wchar_t)text[i];
      buffer[idx].Attributes = color;
    }
  }
}

void ConsoleUI::drawList(const std::vector<Contact>& list, int selectedIdx, int scrollOffset, const std::string& searchQuery) {

  // 1. HEADER E BARRA DI RICERCA
  std::string title = " RUBRICA CONTATTI C++ ";
  int titleX = (width - (int)title.length()) / 2;
  drawText(titleX, 1, title, COL_HEADER);

  // Disegniamo la barra di ricerca
  std::string searchLabel = " CERCA: ";
  drawText(2, 3, searchLabel, COL_ACCENT);

  // Sfondo della barra di ricerca
  for (int x = 10; x < width - 4; x++) {
    int idx = 3 * width + x;
    if (idx >= 0 && (size_t)idx < buffer.size()) {
      buffer[idx].Char.UnicodeChar = '_';
      buffer[idx].Attributes = COL_MUTED;
    }
  }
  // Testo della ricerca (ciò che l'utente sta scrivendo)
  if (!searchQuery.empty()) {
    drawText(10, 3, searchQuery, COL_TEXT | FOREGROUND_INTENSITY);
    } else {
    drawText(10, 3, "Digita per filtrare...", COL_MUTED);
  }

  // Linea separatrice
  for (int x = 2; x < width - 2; x++) {
    int idx = 5 * width + x; // Spostato più in basso
    if (idx >= 0 && (size_t)idx < buffer.size()) {
      buffer[idx].Char.UnicodeChar = 0x2500;
      buffer[idx].Attributes = COL_MUTED;
    }
  }

  // Intestazioni Colonne
  drawText(4, 6, "#", COL_MUTED);
  drawText(10, 6, "NOME COMPLETO", COL_MUTED);
  drawText(50, 6, "TELEFONO", COL_MUTED);

  int rowsPerPage = height - 10; // Meno spazio perché c'è la ricerca
  int yStart = 8;

    // 2. LOOP LISTA (Identico a prima, cambia solo yStart)
  for (int i = 0; i < rowsPerPage; ++i) {
    int realIdx = scrollOffset + i;

    // Pulizia riga
    for (int x = 2; x < width - 2; x++) {
      int idx = (yStart + i) * width + x;
      if (idx >= 0 && (size_t)idx < buffer.size()) {
        buffer[idx].Char.UnicodeChar = L' ';
        buffer[idx].Attributes = COL_BG;
      }
    }

    if (realIdx < 0 || (size_t)realIdx >= list.size())
      continue;

    const auto &c = list[realIdx];
    WORD color = COL_TEXT;

    // Evidenzia la riga selezionata
    if (realIdx == selectedIdx) {
      color = COL_SELECT;
      for (int x = 2; x < width - 2; x++) {
        int idx = (yStart + i) * width + x;
        if (idx >= 0 && (size_t)idx < buffer.size()) {
          buffer[idx].Attributes = COL_SELECT;
        }
      }
      drawText(2, yStart + i, " >", COL_ACCENT | BACKGROUND_INTENSITY);
    }

    std::string idStr = std::to_string(realIdx + 1);
    if (realIdx + 1 < 10)
      idStr = "0" + idStr;

    std::string nameStr = c.getNome() + " " + c.getCognome();
    std::string telStr = c.getTelefono();

    // Tronca il nome se troppo lungo per evitare overflow grafico
    if (nameStr.length() > 38)
      nameStr = nameStr.substr(0, 35) + "...";

    drawText(4, yStart + i, idStr, color);
    drawText(10, yStart + i, nameStr, color);
    drawText(50, yStart + i, telStr, color);
  }

  // Footer con i comandi disponibili
  std::string cmds = "CTRL+A: Nuovo   CTRL+D: Elimina   ESC: Esci";
  int cmdX = (width - (int)cmds.length()) / 2;
  drawText(cmdX, height - 2, cmds, COL_MUTED);
}

std::string ConsoleUI::inputDialog(const std::string &label,
                                   const std::string &defaultValue) {
  // Mostra una finestra di dialogo modale per l'inserimento di testo
  std::string input = defaultValue; // Partiamo col valore esistente
  int boxW = 60;                    // Più largo per email/indirizzi
  int boxH = 5;
  int startX = (width - boxW) / 2;
  int startY = (height - boxH) / 2;

  bool typing = true;
  while (typing) {
    // Disegna un'ombra per dare profondità al box
    for (int y = startY + 1; y < startY + boxH + 1; y++) {
      for (int x = startX + 1; x < startX + boxW + 1; x++) {
        if (x < width && y < height &&
            (x > startX + boxW - 1 || y > startY + boxH - 1)) {
          int idx = y * width + x;
          buffer[idx].Char.UnicodeChar = 0x2591;
          buffer[idx].Attributes = COL_MUTED;
        }
      }
    }
    drawBox(startX, startY, boxW, boxH, COL_BOX_BORDER, false);
    drawText(startX + 2, startY + 1, label, COL_ACCENT);
    drawText(startX + 2, startY + 3, "> " + input + "_", COL_TEXT);
    render();

    // Gestione input tastiera per la casella di testo
    int key = _getch();
    if (key == 13)
      typing = false;
    else if (key == 8 && !input.empty())
      input.pop_back();
    else if (key == 27)
      return ""; // Annulla
    else if (key >= 32 && key <= 126 && (int)input.length() < boxW - 6)
      input += (char)key;
  }
  return input;
}

void ConsoleUI::showDetails(const Contact &c) {
  // Mostra una finestra modale con tutti i dettagli del contatto
  int boxW = 60;
  int boxH = 12; // Più alto
  int startX = (width - boxW) / 2;
  int startY = (height - boxH) / 2;

  // Disegna l'ombra
  for (int y = startY + 1; y < startY + boxH + 1; y++) {
    for (int x = startX + 1; x < startX + boxW + 1; x++) {
      if (x < width && y < height &&
          (x > startX + boxW - 1 || y > startY + boxH - 1)) {
        int idx = y * width + x;
        buffer[idx].Char.UnicodeChar = 0x2591;
        buffer[idx].Attributes = COL_MUTED;
      }
    }
  }

  // Box Scheda
  drawBox(startX, startY, boxW, boxH, COL_BOX_BORDER,
          true); // Doppia linea per importanza

  // Titolo centrato nel bordo alto
  std::string title = " SCHEDA CONTATTO ";
  drawText(startX + (boxW - (int)title.length()) / 2, startY, title,
           COL_HEADER);

  // Contenuto
  int y = startY + 2;
  int xLbl = startX + 4;
  int xVal = startX + 20;

  auto printField = [&](std::string lbl, std::string val) {
    drawText(xLbl, y, lbl, COL_MUTED);
    drawText(xVal, y, val, COL_TEXT);
    y += 2; // Salta una riga
  };

  printField("NOME:", c.getNome());
  printField("COGNOME:", c.getCognome());
  printField("TELEFONO:", c.getTelefono());
  printField("EMAIL:", c.getEmail());
  printField("INDIRIZZO:", c.getIndirizzo());

  std::string footer = "[INVIO] Chiudi";
  drawText(startX + (boxW - (int)footer.length()) / 2, startY + boxH - 1,
           footer, COL_ACCENT);

  render();

  // Aspetta INVIO o ESC
  while (true) {
    int k = _getch();
    if (k == 13 || k == 27)
      break;
  }
}

void ConsoleUI::render() {
  // Copia il buffer interno sulla console reale (Double Buffering per evitare
  // sfarfallio)
  COORD bufSize = {(short)width, (short)height};
  COORD bufCoord = {0, 0};
  // IMPORTANTE: WriteConsoleOutputW è la versione UNICODE che supporta i
  // caratteri speciali corretti
  WriteConsoleOutputW(hConsole, buffer.data(), bufSize, bufCoord, &screenRect);
}

int ConsoleUI::getInput() {
  // Ritorna il tasto premuto se disponibile, altrimenti 0 (non bloccante)
  if (_kbhit())
    return _getch();
  return 0;
}
