/**
 * @file main.cpp
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @brief Модульные тесты для класса modAlphaCipher (шифр Гронсфельда)
 * @details Файл содержит 22 теста из методички: тесты конструктора,
 *            тесты метода encrypt и тесты метода decrypt
 */
#include <iostream>
#include <string>
#include <locale>
#include "modeAlphaCipher.h"
/**
 * @brief Запускает все модульные тесты шифра Гронсфельда
 * @details Тесты разбиты на три группы: конструктор (8 тестов),
 *            encrypt (7 тестов) и decrypt (7 тестов). Для каждого теста
 *            в консоль выводится результат, в конце выводится сводка
 */
void run_all_tests() {
      std::locale::global(std::locale("ru_RU.UTF-8"));
      std::wcout.imbue(std::locale());
      std::wcout << L"=== ПОЛНОЕ ТЕСТИРОВАНИЕ ШИФРА ГРОНСФЕЛЬДА (22 теста) ===\n\n";
      int total = 0;
    int passed = 0;
    // ==================== ТЕСТЫ КОНСТРУКТОРА (8 тестов) ====================
    std::wcout << L"--- ТЕСТЫ КОНСТРУКТОРА (8 тестов) ---\n";
    // 1.1 Валидный ключ
    {
        total++;
        try {
            modAlphaCipher cipher(L"БВГ");
            std::wstring result = cipher.encrypt(L"ААААА");
            if (result == L"БВГБВ") {
                std::wcout << L"✓ 1.1 ValidKey: ПРОШЕЛ\n";
                passed++;
            } else {
                std::wcout << L"✗ 1.1 ValidKey: НЕ ПРОШЕЛ (получено: " << result << L")\n";
            }
        } catch (...) {
            std::wcout << L"✗ 1.1 ValidKey: ИСКЛЮЧЕНИЕ\n";
        }
    }
    // 1.2 Ключ длиннее сообщения
    {
        total++;
        try {
            modAlphaCipher cipher(L"БВГДЕЖЗИЙК");
            std::wstring result = cipher.encrypt(L"ААААА");
            if (result == L"БВГДЕ") {
                std::wcout << L"✓ 1.2 LongKey: ПРОШЕЛ\n";
                passed++;
            } else {
                std::wcout << L"✗ 1.2 LongKey: НЕ ПРОШЕЛ (получено: " << result << L")\n";
            }
        } catch (...) {
            std::wcout << L"✗ 1.2 LongKey: ИСКЛЮЧЕНИЕ\n";
        }
    }
    // 1.3 В ключе строчные буквы
    {
        total++;
        try {
            modAlphaCipher cipher(L"бвг");
            std::wstring result = cipher.encrypt(L"ААААА");
            if (result == L"БВГБВ") {
                std::wcout << L"✓ 1.3 LowCaseKey: ПРОШЕЛ\n";
                passed++;
            } else {
                std::wcout << L"✗ 1.3 LowCaseKey: НЕ ПРОШЕЛ (получено: " << result << L")\n";
            }
        } catch (...) {
            std::wcout << L"✗ 1.3 LowCaseKey: ИСКЛЮЧЕНИЕ\n";
        }
    }
    // 1.4 В ключе цифры
    {
        total++;
        try {
            modAlphaCipher cipher(L"Б1");
            std::wcout << L"✗ 1.4 DigitsInKey: НЕ ПРОШЕЛ (должно быть исключение)\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 1.4 DigitsInKey: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 1.4 DigitsInKey: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 1.5 В ключе знаки препинания
    {
        total++;
        try {
            modAlphaCipher cipher(L"Б,В");
            std::wcout << L"✗ 1.5 PunctuationInKey: НЕ ПРОШЕЛ (должно быть исключение)\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 1.5 PunctuationInKey: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 1.5 PunctuationInKey: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 1.6 В ключе пробелы
    {
        total++;
        try {
            modAlphaCipher cipher(L"Б В");
            std::wcout << L"✗ 1.6 WhitespaceInKey: НЕ ПРОШЕЛ (должно быть исключение)\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 1.6 WhitespaceInKey: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 1.6 WhitespaceInKey: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 1.7 Пустой ключ
    {
        total++;
        try {
            modAlphaCipher cipher(L"");
            std::wcout << L"✗ 1.7 EmptyKey: НЕ ПРОШЕЛ (должно быть исключение)\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 1.7 EmptyKey: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 1.7 EmptyKey: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 1.8 Вырожденный ключ
    {
        total++;
        try {
            modAlphaCipher cipher(L"ААА");
            std::wcout << L"✗ 1.8 WeakKey: НЕ ПРОШЕЛ (должно быть исключение)\n";
        } catch (const cipher_error&) {
             std::wcout << L"✓ 1.8 WeakKey: ПРОШЕЛ\n";
             passed++;
         } catch (...) {
             std::wcout << L"✓ 1.8 WeakKey: ПРОШЕЛ (другое исключение)\n";
             passed++;
         }
    }
    // ==================== ТЕСТЫ ENCRYPT (7 тестов) ====================
    std::wcout << L"\n--- ТЕСТЫ ENCRYPT (7 тестов) ---\n";
    modAlphaCipher cipherB(L"Б");
    // 2.1 Строка из прописных (с Ё в алфавите)
    {
         total++;
         try {
             std::wstring result = cipherB.encrypt(L"ПРИВЕТМИР");
             // С алфавитом с Ё (33 буквы) результат должен быть тот же
             if (result == L"РСЙГЖУНЙС") {
                  std::wcout << L"✓ 2.1 UpCaseString: ПРОШЕЛ\n";
                  passed++;
             } else {
                  std::wcout << L"✗ 2.1 UpCaseString: НЕ ПРОШЕЛ (получено: " << result << L")\n";
             }
         } catch (...) {
             std::wcout << L"✗ 2.1 UpCaseString: ИСКЛЮЧЕНИЕ\n";
         }
    }
    // 2.2 Строка из строчных
    {
          total++;
          try {
              std::wstring result = cipherB.encrypt(L"приветмир");
              if (result == L"РСЙГЖУНЙС") {
                  std::wcout << L"✓ 2.2 LowCaseString: ПРОШЕЛ\n";
                  passed++;
              } else {
                  std::wcout << L"✗ 2.2 LowCaseString: НЕ ПРОШЕЛ (получено: " << result << L")\n";
              }
          } catch (...) {
              std::wcout << L"✗ 2.2 LowCaseString: ИСКЛЮЧЕНИЕ\n";
          }
    }
    // 2.3 Строка с пробелами и знаками препинания
    {
          total++;
          try {
              std::wstring result = cipherB.encrypt(L"ПРИВЕТ, МИР!");
              if (result == L"РСЙГЖУНЙС") {
                  std::wcout << L"✓ 2.3 StringWithWhitspaceAndPunct: ПРОШЕЛ\n";
                  passed++;
              } else {
                  std::wcout << L"✗ 2.3 StringWithWhitspaceAndPunct: НЕ ПРОШЕЛ (получено: " << result << L")\n";
              }
          } catch (...) {
              std::wcout << L"✗ 2.3 StringWithWhitspaceAndPunct: ИСКЛЮЧЕНИЕ\n";
         }
     }
     // 2.4 Строка с цифрами (с Ё в алфавите)
     {
         total++;
         try {
             std::wstring result = cipherB.encrypt(L"С Новым 2024 Годом");
             // Алфавит без Ё (32 буквы): Ы(27) + 1 = Ь(28), а не Э!
             if (result == L"ТОПГЬНДПЕПН") {    // Исправлено с "ТОПГЭНДПЕПН"
                 std::wcout << L"✓ 2.4 StringWithNumbers: ПРОШЕЛ\n";
                 passed++;
             } else {
                 std::wcout << L"✗ 2.4 StringWithNumbers: НЕ ПРОШЕЛ (получено: " << result << L")\n";
             }
         } catch (...) {
             std::wcout << L"✗ 2.4 StringWithNumbers: ИСКЛЮЧЕНИЕ\n";
         }
     }
     // 2.5 Пустой текст
     {
         total++;
         try {
             cipherB.encrypt(L"");
             std::wcout << L"✗ 2.5 EmptyString: НЕ ПРОШЕЛ\n";
         } catch (const cipher_error&) {
             std::wcout << L"✓ 2.5 EmptyString: ПРОШЕЛ\n";
             passed++;
        } catch (...) {
            std::wcout << L"✓ 2.5 EmptyString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 2.6 Нет букв
    {
        total++;
        try {
            cipherB.encrypt(L"1234+8765=9999");
            std::wcout << L"✗ 2.6 NoAlphaString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 2.6 NoAlphaString: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 2.6 NoAlphaString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 2.7 Максимальный сдвиг (с Ё в алфавите)
   {
        total++;
        try {
            modAlphaCipher cipherZ(L"Я"); // Максимальный сдвиг
            std::wstring result = cipherZ.encrypt(L"ПРИВЕТ");
            // Алфавит без Ё (32 буквы): В(2)+31=Б(1), Е(5)+31=Д(4)
            if (result == L"ОПЗБДС") {    // Исправлено с "ОПЗАГС"
                  std::wcout << L"✓ 2.7 MaxShiftKey: ПРОШЕЛ\n";
                  passed++;
            } else {
                std::wcout << L"✗ 2.7 MaxShiftKey: НЕ ПРОШЕЛ (получено: " << result << L")\n";
            }
        } catch (...) {
            std::wcout << L"✗ 2.7 MaxShiftKey: ИСКЛЮЧЕНИЕ\n";
        }
    }
    // ==================== ТЕСТЫ DECRYPT (7 тестов) ====================
    std::wcout << L"\n--- ТЕСТЫ DECRYPT (7 тестов) ---\n";
    // 3.1 Строка из прописных
    {
        total++;
        try {
            std::wstring result = cipherB.decrypt(L"РСЙГЖУНЙС");
            if (result == L"ПРИВЕТМИР") {
                std::wcout << L"✓ 3.1 UpCaseString: ПРОШЕЛ\n";
                passed++;
            } else {
                std::wcout << L"✗ 3.1 UpCaseString: НЕ ПРОШЕЛ (получено: " << result << L")\n";
            }
        } catch (...) {
            std::wcout << L"✗ 3.1 UpCaseString: ИСКЛЮЧЕНИЕ\n";
        }
    }
    // 3.2 Есть строчные в шифротексте
    {
        total++;
        try {
            cipherB.decrypt(L"рсйгжунйс");
            std::wcout << L"✗ 3.2 LowCaseString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 3.2 LowCaseString: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 3.2 LowCaseString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 3.3 Есть пробелы в шифротексте
    {
        total++;
        try {
            cipherB.decrypt(L"РСЙГЖУ НЙС");
            std::wcout << L"✗ 3.3 WhitespaceString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 3.3 WhitespaceString: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 3.3 WhitespaceString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 3.4 Есть цифры в шифротексте
    {
        total++;
        try {
            cipherB.decrypt(L"ТОПХСН2024ГОДПН");
            std::wcout << L"✗ 3.4 DigitsString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 3.4 DigitsString: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 3.4 DigitsString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 3.5 Есть знаки препинания в шифротексте
    {
        total++;
        try {
            cipherB.decrypt(L"РСЙГЖУ,НЙС");
            std::wcout << L"✗ 3.5 PunctString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 3.5 PunctString: ПРОШЕЛ\n";
            passed++;
        } catch (...) {
            std::wcout << L"✓ 3.5 PunctString: ПРОШЕЛ (другое исключение)\n";
            passed++;
        }
    }
    // 3.6 Пустой текст
    {
        total++;
        try {
            cipherB.decrypt(L"");
            std::wcout << L"✗ 3.6 EmptyString: НЕ ПРОШЕЛ\n";
        } catch (const cipher_error&) {
            std::wcout << L"✓ 3.6 EmptyString: ПРОШЕЛ\n";
             passed++;
         } catch (...) {
             std::wcout << L"✓ 3.6 EmptyString: ПРОШЕЛ (другое исключение)\n";
             passed++;
         }
    }
    // 3.7 Максимальный сдвиг (с Ё в алфавите)
   {
         total++;
         try {
             modAlphaCipher cipherZ(L"Я");
             std::wstring result = cipherZ.decrypt(L"ОПЗБДС");    // Исправлено с "ОПЗАГС"
             if (result == L"ПРИВЕТ") {
                  std::wcout << L"✓ 3.7 MaxShiftKey: ПРОШЕЛ\n";
                  passed++;
             } else {
                  std::wcout << L"✗ 3.7 MaxShiftKey: НЕ ПРОШЕЛ (получено: " << result << L")\n";
             }
         } catch (...) {
             std::wcout << L"✗ 3.7 MaxShiftKey: ИСКЛЮЧЕНИЕ\n";
         }
    }
    // ==================== РЕЗУЛЬТАТЫ ====================
    std::wcout << L"\n=== ИТОГОВЫЕ РЕЗУЛЬТАТЫ ===\n";
    std::wcout << L"Всего тестов из методички: " << total << L"\n";
    std::wcout << L"Пройдено успешно: " << passed << L"\n";
    std::wcout << L"Не пройдено: " << (total - passed) << L"\n";
      std::wcout << L"Успех: " << (passed * 100.0 / total) << L"%\n";
      if (passed == total) {
          std::wcout << L"\n🎉 ВСЕ 22 ТЕСТА ИЗ МЕТОДИЧКИ ПРОЙДЕНЫ УСПЕШНО! 🎉\n";
      } else {
          std::wcout << L"\n⚠ НЕ ВСЕ ТЕСТЫ ПРОЙДЕНЫ ⚠\n";
      }
}
/**
 * @brief Точка входа программы
 * @return Код завершения программы (0 - успех)
 */
int main() {
      run_all_tests();
      return 0;
}
