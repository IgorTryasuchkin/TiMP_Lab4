/**
 * @file modeAlphaCipher.cpp
 * @author Трясучкин И. А.
 * @version 1.0
 * @date 2026
 * @brief Реализация класса modAlphaCipher для шифрования методом Гронсфельда
 */
#include "modeAlphaCipher.h"
#include <locale>
#include <algorithm>
#include <cwctype>
modAlphaCipher::modAlphaCipher(const std::wstring& skey) {
      // Инициализация алфавита (32 буквы без Ё)
    for (unsigned i = 0; i < numAlpha.size(); i++) {
        alphaNum[numAlpha[i]] = i;
    }
    // Проверка пустого ключа
    if (skey.empty())
        throw cipher_error("Empty key");
    // Конвертируем ключ в верхний регистр и проверяем
    std::wstring upperKey;
    for (wchar_t c : skey) {
        wchar_t upperC = std::towupper(c);
        if (alphaNum.find(upperC) == alphaNum.end())
            throw cipher_error("Invalid key characters");
        upperKey.push_back(upperC);
    }
    // Проверка на слабый ключ
    if (upperKey.size() > 1) {
        bool allSame = true;
        for (size_t i = 1; i < upperKey.size(); i++) {
            if (upperKey[i] != upperKey[0]) {
                allSame = false;
                break;
            }
        }
        if (allSame)
            throw cipher_error("WeakKey");
    }
    key = convert(upperKey);
}
std::wstring modAlphaCipher::encrypt(const std::wstring& open_text) {
    if (open_text.empty())
        throw cipher_error("Empty text");
    // Конвертируем в верхний регистр и фильтруем
    std::wstring processed_text;
    for (wchar_t c : open_text) {
        wchar_t upperC = std::towupper(c);
        if (alphaNum.find(upperC) != alphaNum.end()) {
            processed_text.push_back(upperC);
        }
    }
    if (processed_text.empty())
        throw cipher_error("No valid characters in text");
    std::vector<int> work = convert(processed_text);
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}
std::wstring modAlphaCipher::decrypt(const std::wstring& cipher_text) {
    if (cipher_text.empty())
        throw cipher_error("Empty text");
    // Проверяем что все символы в верхнем регистре и валидны
    for (wchar_t c : cipher_text) {
        if (alphaNum.find(c) == alphaNum.end())
            throw cipher_error("Invalid cipher text characters");
    }
    std::vector<int> work = convert(cipher_text);
    for (unsigned i = 0; i < work.size(); i++) {
        work[i] = (work[i] + alphaNum.size() - key[i % key.size()]) % alphaNum.size();
    }
    return convert(work);
}
std::vector<int> modAlphaCipher::convert(const std::wstring& s) {
      std::vector<int> result;
      for (auto c : s) {
          result.push_back(alphaNum[c]);
      }
      return result;
}
std::wstring modAlphaCipher::convert(const std::vector<int>& v) {
      std::wstring result;
      for (auto i : v) {
          result.push_back(numAlpha[i]);
      }
      return result;
}
