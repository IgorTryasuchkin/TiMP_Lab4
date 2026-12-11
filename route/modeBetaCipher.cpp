/**
 * @file modeBetaCipher.cpp
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @brief Реализация класса modeBetaCipher для шифрования методом маршрутной перестановки
 */
#include "modeBetaCipher.h"
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iostream> // для отладки
modeBetaCipher::modeBetaCipher(unsigned key) {
      if (key < 2)
          throw cipher_error("Key must be >= 2");
      cols = key;
}
// Шифрование: запись по строкам, чтение по столбцам СЛЕВА НАПРАВО
std::wstring modeBetaCipher::encrypt(const std::wstring& text) {
      if (text.empty())
          throw cipher_error("Empty text");
      unsigned n = text.size();
      unsigned rows = (n + cols - 1) / cols; // округление вверх
      std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, L'_'));
      // Заполнение таблицы по строкам слева направо
      unsigned k = 0;
      for (unsigned r = 0; r < rows; r++) {
          for (unsigned c = 0; c < cols; c++) {
              if (k < n)
                    table[r][c] = text[k++];
          }
      }
      // Чтение таблицы по столбцам СЛЕВА НАПРАВО, сверху вниз
    std::wstring result;
    for (unsigned c = 0; c < cols; c++) {
        for (unsigned r = 0; r < rows; r++) {
            if (table[r][c] != L'_')
                result.push_back(table[r][c]);
        }
    }
    return result;
}
// Дешифрование: обратный процесс
std::wstring modeBetaCipher::decrypt(const std::wstring& text) {
    if (text.empty())
        throw cipher_error("Empty text");
    unsigned n = text.size();
    unsigned rows = (n + cols - 1) / cols;
    // Вычисляем количество символов в каждом столбце
    // Полные столбцы: rows символов
    // Неполные: rows-1 символ
    unsigned fullCols = n % cols;
    if (fullCols == 0) fullCols = cols;
    unsigned shortCols = cols - fullCols;
    std::vector<unsigned> colHeights(cols, rows);
    // Неполные столбцы (с меньшим количеством символов)
    for (unsigned c = cols - shortCols; c < cols; c++) {
        colHeights[c] = rows - 1;
    }
    // Заполняем таблицу по столбцам слева направо
    std::vector<std::vector<wchar_t>> table(rows, std::vector<wchar_t>(cols, L'_'));
    unsigned k = 0;
      for (unsigned c = 0; c < cols; c++) {
          for (unsigned r = 0; r < colHeights[c]; r++) {
              if (k >= n)
                  throw cipher_error("Invalid cipher text");
              table[r][c] = text[k++];
          }
      }
      // Читаем таблицу по строкам слева направо
      std::wstring result;
      for (unsigned r = 0; r < rows; r++) {
          for (unsigned c = 0; c < cols; c++) {
              if (table[r][c] != L'_')
                  result.push_back(table[r][c]);
          }
      }
      return result;
}
