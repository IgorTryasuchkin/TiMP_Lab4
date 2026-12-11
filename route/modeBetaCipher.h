/**
 * @file modeBetaCipher.h
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @copyright Учебный проект
 * @brief Заголовочный файл для класса modeBetaCipher, реализующего шифрование методом маршрутной перестановки
 */
#ifndef MODEBETACIPHER_H
#define MODEBETACIPHER_H
#include <string>
#include "cipher_error.h"
/**
 * @class modeBetaCipher
 * @brief Класс, реализующий шифрование и расшифрование методом маршрутной перестановки
 * @details Алгоритм маршрутной перестановки:
 *            1. Текст записывается в таблицу по строкам слева направо
 *            2. Шифртекст считывается из таблицы по столбцам слева направо сверху вниз
 *            3. Ключом является количество столбцов в таблице
 */
class modeBetaCipher {
private:
      unsigned cols; ///< Количество столбцов таблицы (ключ шифрования)
public:
      /**
       * @brief Конструктор класса modeBetaCipher
       * @param[in] key Количество столбцов таблицы
       * @throw cipher_error Если ключ меньше 2
       */
      modeBetaCipher(unsigned key);
      /**
       * @brief Шифрует открытый текст методом маршрутной перестановки
       * @param[in] text Открытый текст для шифрования
       * @return Зашифрованная строка
       * @throw cipher_error Если текст пустой
       * @details Текст записывается в таблицу по строкам, считывается по столбцам
       */
      std::wstring encrypt(const std::wstring& text);
      /**
       * @brief Расшифровывает текст, зашифрованный методом маршрутной перестановки
       * @param[in] text Зашифрованный текст для расшифрования
       * @return Расшифрованная строка
       * @throw cipher_error Если текст пустой или некорректен
       * @details Выполняет обратную операцию по отношению к шифрованию
       */
      std::wstring decrypt(const std::wstring& text);
};
#endif
