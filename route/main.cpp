/**
 * @file main.cpp
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @brief Модульные тесты для класса modeBetaCipher (маршрутная перестановка)
 * @details Тесты разбиты на группы: конструктор, encrypt, decrypt
 *            и дополнительные тесты цикла шифрование-расшифрование
 */
#include <iostream>
#include <string>
#include <locale>
#include "modeBetaCipher.h"
#include "simple_test.h"
/**
 * @brief Точка входа программы
 * @return 0 если все тесты пройдены, иначе 1
 * @details Регистрирует тесты в SimpleTest и запускает их
 */
int main() {
      setlocale(LC_ALL, "ru_RU.UTF-8");
      std::locale::global(std::locale("ru_RU.UTF-8"));
      std::wcout.imbue(std::locale());
      // ==================== ТЕСТЫ КОНСТРУКТОРА ====================
      TEST_SUITE("KeyTest");
      TEST("ValidKey", {
            modeBetaCipher cipher(3);
            CHECK(true);
      });
      TEST("KeyEqualsOne", {
            CHECK_THROW(modeBetaCipher cipher(1), cipher_error);
      });
      TEST("KeyEqualsZero", {
            CHECK_THROW(modeBetaCipher cipher(0), cipher_error);
      });
      TEST("BigKey", {
            modeBetaCipher cipher(1000);
            CHECK(true);
      });
      // ==================== ТЕСТЫ ENCRYPT ====================
      TEST_SUITE("EncryptTest");
// Сценарий 2.1: Полное заполнение таблицы 3x3
TEST("FullTable3x3", {
      modeBetaCipher cipher(3);
      std::wstring result = cipher.encrypt(L"ПРИВЕТМИР");
      CHECK_EQUAL(L"ПВМРЕИИТР", result);
});
// Сценарий 2.2: Неполное заполнение таблицы 4 колонки
TEST("PartialTable4cols", {
      modeBetaCipher cipher(4);
      std::wstring result = cipher.encrypt(L"ПРИВЕТМИР");
      CHECK_EQUAL(L"ПЕРРТИМВИ", result);
});
// Сценарий 2.3: Одна строка таблицы
TEST("SingleRow", {
      modeBetaCipher cipher(5);
      std::wstring result = cipher.encrypt(L"АБВГД");
      CHECK_EQUAL(L"АБВГД", result);
});
// Сценарий 2.4: Минимальный текст
TEST("MinimalText", {
      modeBetaCipher cipher(2);
      std::wstring result = cipher.encrypt(L"АБ");
      CHECK_EQUAL(L"АБ", result);
});
// Сценарий 2.5: Длинный текст (проверка цикла)
TEST("LongText", {
      modeBetaCipher cipher(3);
      std::wstring text = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
      std::wstring encrypted = cipher.encrypt(text);
      std::wstring decrypted = cipher.decrypt(encrypted);
      CHECK_EQUAL(text, decrypted);
});
// Сценарий 2.6: Пустой текст
TEST("EmptyText", {
      modeBetaCipher cipher(3);
      CHECK_THROW(cipher.encrypt(L""), cipher_error);
});
// Сценарий 2.7: Текст из одной буквы
TEST("SingleChar", {
      modeBetaCipher cipher(3);
      std::wstring result = cipher.encrypt(L"А");
      CHECK_EQUAL(L"А", result);
});
// ==================== ТЕСТЫ DECRYPT ====================
TEST_SUITE("DecryptTest");
// Обратный к сценарию 2.1
TEST("FullTable3x3_Decrypt", {
      modeBetaCipher cipher(3);
      std::wstring result = cipher.decrypt(L"ПВМРЕИИТР");
      CHECK_EQUAL(L"ПРИВЕТМИР", result);
});
// Обратный к сценарию 2.2
TEST("PartialTable4cols_Decrypt", {
      modeBetaCipher cipher(4);
      std::wstring result = cipher.decrypt(L"ПЕРРТИМВИ");
      CHECK_EQUAL(L"ПРИВЕТМИР", result);
});
// Обратный к сценарию 2.3
TEST("SingleRow_Decrypt", {
      modeBetaCipher cipher(5);
      std::wstring result = cipher.decrypt(L"АБВГД");
      CHECK_EQUAL(L"АБВГД", result);
});
// Обратный к сценарию 2.4
TEST("MinimalText_Decrypt", {
      modeBetaCipher cipher(2);
      std::wstring result = cipher.decrypt(L"АБ");
      CHECK_EQUAL(L"АБ", result);
});
// Проверка цикла для длинного текста
TEST("LongText_Decrypt", {
      modeBetaCipher cipher(3);
      std::wstring text = L"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
      std::wstring encrypted = cipher.encrypt(text);
      std::wstring decrypted = cipher.decrypt(encrypted);
      CHECK_EQUAL(text, decrypted);
});
// Сценарий 3.6: Пустой шифротекст
TEST("EmptyText_Decrypt", {
      modeBetaCipher cipher(3);
      CHECK_THROW(cipher.decrypt(L""), cipher_error);
});
// Дополнительный тест: некорректный шифротекст
TEST("InvalidCipherText", {
      modeBetaCipher cipher(3);
      std::wstring result = cipher.decrypt(L"АБВ");
      CHECK(true);
});
    // ==================== ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ====================
    TEST_SUITE("AdditionalTests");
    // Цикл шифрование-дешифрование для разных ключей
    TEST("EncryptDecryptCycle_Key3", {
          modeBetaCipher cipher(3);
          std::wstring original = L"ШИФРОВАНИЕ";
          std::wstring encrypted = cipher.encrypt(original);
          std::wstring decrypted = cipher.decrypt(encrypted);
          CHECK_EQUAL(original, decrypted);
    });
    TEST("EncryptDecryptCycle_Key4", {
          modeBetaCipher cipher(4);
          std::wstring original = L"КРИПТОГРАФИЯ";
          std::wstring encrypted = cipher.encrypt(original);
          std::wstring decrypted = cipher.decrypt(encrypted);
          CHECK_EQUAL(original, decrypted);
    });
    TEST("VariousLengths", {
          modeBetaCipher cipher(3);
          for (int len = 1; len <= 10; len++) {
             std::wstring text;
             for (int i = 0; i < len; i++) {
                 text += L'А' + i;
             }
             std::wstring encrypted = cipher.encrypt(text);
             std::wstring decrypted = cipher.decrypt(encrypted);
                if (text != decrypted) {
                    SimpleTest::instance().getLastTest().error =
                        "Не совпадает для длины " + std::to_string(len);
                    return false;
                }
            }
            return true;
      });
      // ==================== ЗАПУСК ТЕСТОВ ====================
      return SimpleTest::instance().runAll();
}
