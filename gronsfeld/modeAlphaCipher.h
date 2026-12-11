/**
 * @file modeAlphaCipher.h
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @copyright Учебный проект
 * @brief Заголовочный файл для класса modAlphaCipher, реализующего шифрование методом Гронсфельда
 * @warning Реализация предназначена только для русского языка
 */
#ifndef MODALPHACIPHER_H
#define MODALPHACIPHER_H
#include <string>
#include <vector>
#include <map>
#include <locale>
#include "cipher_error.h"
/**
 * @class modAlphaCipher
 * @brief Класс, реализующий шифрование и расшифрование методом Гронсфельда
 * @details Шифр Гронсфельда является усложнённым вариантом шифра Цезаря с переменным
 *            сдвигом, определяемым ключевым словом. Данная реализация работает только
 *            с русским алфавитом (32 прописные буквы от А до Я, без буквы Ё).
 */
class modAlphaCipher {
private:
      std::wstring numAlpha = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"; ///< Алфавит для преобразования
      std::map<wchar_t, int> alphaNum; ///< Соответствие буква→число
      std::vector<int> key; ///< Ключ в числовом представлении
      /**
       * @brief Преобразует строку в вектор чисел
       * @param[in] s Строка для преобразования
       * @return Вектор числовых представлений символов
       */
      std::vector<int> convert(const std::wstring& s);
      /**
       * @brief Преобразует вектор чисел в строку
       * @param[in] v Вектор числовых представлений символов
       * @return Строка, собранная из символов алфавита
       */
      std::wstring convert(const std::vector<int>& v);
      /**
     * @brief Приводит символ к верхнему регистру
     * @param[in] c Исходный символ
     * @return Символ в верхнем регистре
     */
    wchar_t toUpper(wchar_t c);
public:
    /**
     * @brief Конструктор класса modAlphaCipher
     * @param[in] skey Ключевая строка для шифрования
     * @throw cipher_error Если ключ пустой, содержит недопустимые символы или состоит из одинаковых букв
     * @details Ключ приводится к верхнему регистру и преобразуется в числовую форму
     */
    modAlphaCipher(const std::wstring& skey);
    /**
     * @brief Шифрует открытый текст
     * @param[in] open_text Открытый текст для шифрования
     * @return Зашифрованная строка
     * @throw cipher_error Если текст пустой или не содержит букв алфавита
     * @details Текст приводится к верхнему регистру, символы вне алфавита отбрасываются
     */
    std::wstring encrypt(const std::wstring& open_text);
    /**
     * @brief Расшифровывает текст
     * @param[in] cipher_text Зашифрованный текст для расшифрования
     * @return Расшифрованная строка
       * @throw cipher_error Если текст пустой или содержит недопустимые символы
       */
      std::wstring decrypt(const std::wstring& cipher_text);
};
#endif
