/**
 * @file cipher_error.h
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @copyright Учебный проект
 * @brief Заголовочный файл с классом исключения cipher_error
 */
#ifndef CIPHER_ERROR_H
#define CIPHER_ERROR_H
#include <stdexcept>
#include <string>
/**
 * @class cipher_error
 * @brief Класс исключения для ошибок шифрования и расшифрования
 * @details Наследуется от std::invalid_argument. Выбрасывается при
 *             недопустимом ключе, пустом тексте или недопустимых символах
 */
class cipher_error : public std::invalid_argument {
public:
      /**
       * @brief Конструктор от std::string
       * @param[in] what_arg Описание ошибки
       */
      explicit cipher_error(const std::string& what_arg)
            : std::invalid_argument(what_arg) {}
      /**
       * @brief Конструктор от C-строки
       * @param[in] what_arg Описание ошибки
       */
      explicit cipher_error(const char* what_arg)
            : std::invalid_argument(what_arg) {}
};
#endif
