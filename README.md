# Лабораторная работа №4. Документирование программы

- `gronsfeld/` — шифр Гронсфельда и 22 теста
- `route/` — шифр маршрутной перестановки и 21 тест

## Сборка и тесты

Нужна локаль `ru_RU.UTF-8`.

    g++ -std=c++17 gronsfeld/*.cpp -o gronsfeld_test && ./gronsfeld_test
    g++ -std=c++17 route/*.cpp -o route_test && ./route_test

## Документация

Выполнить в папке `gronsfeld` или `route`:

    doxygen Doxyfile        # HTML: html/index.html
    make -C latex           # PDF: latex/refman.pdf

Для PDF нужен LaTeX с поддержкой русского языка.
