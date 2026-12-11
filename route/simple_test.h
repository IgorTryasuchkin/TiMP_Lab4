/**
 * @file simple_test.h
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @brief Простая библиотека для модульного тестирования
 */
#ifndef SIMPLE_TEST_H
#define SIMPLE_TEST_H
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <locale>
#include <sstream>
#include <codecvt>
// Объявляем функцию ДО её использования в макросе
std::string ws2s(const std::wstring& wstr);
/**
 * @class SimpleTest
 * @brief Простой менеджер модульных тестов (одиночка)
 * @details Хранит список тестов, запускает их и выводит сводку результатов
 */
class SimpleTest {
private:
      struct TestCase {
           std::string name;
           std::function<bool()> test;
           bool passed;
           std::string error;
      };
      std::vector<TestCase> tests;
      std::string currentSuite;
      int totalTests = 0;
      int passedTests = 0;
public:
      static SimpleTest& instance() {
           static SimpleTest inst;
           return inst;
      }
      void addTest(const std::string& name, std::function<bool()> test) {
           tests.push_back({currentSuite + "::" + name, test, false, ""});
      }
      void setSuite(const std::string& suite) {
           currentSuite = suite;
      }
    TestCase& getLastTest() {
         return tests.back();
    }
    int runAll() {
         std::locale::global(std::locale("ru_RU.UTF-8"));
         std::wcout.imbue(std::locale());
         std::wcout << L"\n=== ЗАПУСК МОДУЛЬНЫХ ТЕСТОВ ===\n\n";
         passedTests = 0;
         totalTests = tests.size();
         for (auto& test : tests) {
            std::wcout << L"[TEST] " << test.name.c_str() <<
L" ... ";
            try {
                test.passed = test.test();
                if (test.passed) {
                      std::wcout << L"ПРОШЕЛ ✓\n";
                      passedTests++;
                } else {
                      std::wcout << L"НЕ ПРОШЕЛ ✗";
                      if (!test.error.empty()) {
                          std::wcout << L" - " << test.error.c_str();
                      }
                      std::wcout << L"\n";
                }
            } catch (const std::exception& e) {
                std::wcout << L"ИСКЛЮЧЕНИЕ ✗: " << e.what() << L"\n";
                test.passed = false;
                test.error = e.what();
            } catch (...) {
                  std::wcout << L"НЕИЗВЕСТНОЕ ИСКЛЮЧЕНИЕ ✗\n";
                  test.passed = false;
                  test.error = "Unknown exception";
              }
          }
          std::wcout << L"\n=== РЕЗУЛЬТАТЫ ===\n";
          std::wcout << L"Всего тестов: " << totalTests << L"\n";
          std::wcout << L"Пройдено: " << passedTests << L"\n";
          std::wcout << L"Не пройдено: " << (totalTests - passedTests) << L"\n";
          std::wcout << L"Успех: " << (passedTests * 100.0 / totalTests) << L"%\n";
          return (passedTests == totalTests) ? 0 : 1;
     }
};
// Реализация функции для конвертации wstring в string
std::string ws2s(const std::wstring& wstr) {
     // Используем codecvt для правильной конвертации UTF-16/UTF-32 в UTF-8
     std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> converter;
     return converter.to_bytes(wstr);
}
// Упрощенная версия для компиляции без codecvt
/*
std::string ws2s(const std::wstring& wstr) {
     std::string result;
     for (wchar_t c : wstr) {
          if (c < 128) {
              result.push_back(static_cast<char>(c));
          } else {
              // Простая замена для русских букв
                result.push_back('?');
          }
     }
     return result;
}
*/
// Макросы для тестов
#define TEST_SUITE(name) SimpleTest::instance().setSuite(name)
// Улучшенный макрос TEST
#define TEST(name, code) \
     SimpleTest::instance().addTest(name, [&]() -> bool { \
          code; \
          return true; \
     })
#define CHECK(condition) \
     do { \
          if (!(condition)) { \
                SimpleTest::instance().getLastTest().error = \
                    std::string("Проверка не прошла: ") + #condition; \
                return false; \
          } \
     } while(0)
#define CHECK_EQUAL(expected, actual) \
     do { \
          auto exp_str = (expected); \
          auto act_str = (actual); \
          if (exp_str != act_str) { \
                std::string exp_utf8 = ws2s(exp_str); \
                std::string act_utf8 = ws2s(act_str); \
                SimpleTest::instance().getLastTest().error = \
                    std::string("Ожидалось: '") + exp_utf8 + \
                    "', получено: '" + act_utf8 + "'"; \
                return false; \
          } \
      } while(0)
#define CHECK_THROW(code, exception_type) \
      do { \
          try { \
                code; \
                SimpleTest::instance().getLastTest().error = \
                    std::string("Ожидалось исключение ") + #exception_type; \
                return false; \
          } catch (const exception_type&) { \
                /* OK */ \
          } catch (...) { \
                SimpleTest::instance().getLastTest().error = \
                    std::string("Ожидалось ") + #exception_type + \
                    ", но поймано другое исключение"; \
                return false; \
          } \
      } while(0)
#endif
