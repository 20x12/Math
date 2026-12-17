#include <iostream>
#include <string>
#include <windows.h>

bool checkRule1(const bool electronic[], const bool discount[], int size, int index = 0)
{
    if (index >= size) return true;
    if (electronic[index] && !discount[index]) return false;
    return checkRule1(electronic, discount, size, index + 1);
}

bool checkRule2(const bool stock[], const bool bestseller[], int size, int index = 0)
{
    if (index >= size) return false;
    if (stock[index] && bestseller[index]) return true;
    return checkRule2(stock, bestseller, size, index + 1);
}

bool checkRule3(const bool noStock[], const bool sale[], int size, int index = 0)
{
    if (index >= size) return true;
    if (noStock[index] && sale[index]) return false;
    return checkRule3(noStock, sale, size, index + 1);
}

bool checkRule4(const bool archive[], int size, int index = 0)
{
    if (index >= size) return false;
    if (!archive[index]) return true;
    return checkRule4(archive, size, index + 1);
}

bool checkCatalog(const bool electronic[], const bool discount[], const bool stock[], const bool bestseller[],
    const bool noStock[], const bool sale[], const bool archive[], int size)
{
    return checkRule1(electronic, discount, size) && checkRule2(stock, bestseller, size) && checkRule3(noStock, sale, size) && checkRule4(archive, size);
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "Тест 1 (Пустая коллекция): " << (checkCatalog(nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, 0) ? "true" : "false") << "\n";

    std::string name2[] = { "Смартфон", "Книга" };
    bool electronic2[] = { true, false };
    bool discount2[] = { true, false };
    bool stock2[] = { true, true };
    bool bestseller2[] = { true, false };
    bool noStock2[] = { false, false };
    bool sale2[] = { true, false };
    bool archive2[] = { false, false };

    std::cout << "Тест 2 (Без нарушителей): "
        << (checkCatalog(electronic2, discount2, stock2, bestseller2, noStock2, sale2, archive2, 2) ? "true" : "false") << "\n";

    std::string name3[] = { "Ноутбук", "Кружка" };
    bool electronic3[] = { true, false };
    bool discount3[] = { false, false };
    bool stock3[] = { true, true };
    bool bestseller3[] = { true, false };
    bool noStock3[] = { false, false };
    bool sale3[] = { false, false };
    bool archive3[] = { false, false };

    std::cout << "Тест 3 (Один нарушитель): "
        << (checkCatalog(electronic3, discount3, stock3, bestseller3, noStock3, sale3, archive3, 2) ? "true" : "false") << "\n";

    std::string name4[] = { "Наушники", "Куртка" };
    bool electronic4[] = { true, false };
    bool discount4[] = { false, true };
    bool stock4[] = { true, false };
    bool bestseller4[] = { true, false };
    bool noStock4[] = { false, true };
    bool sale4[] = { false, true };
    bool archive4[] = { false, false };

    std::cout << "Тест 4 (Несколько нарушителей): "
        << (checkCatalog(electronic4, discount4, stock4, bestseller4, noStock4, sale4, archive4, 2) ? "true" : "false") << "\n";

    std::string name5[] = { "Консоль", "Кабель" };
    bool electronic5[] = { true, true };
    bool discount5[] = { true, true };
    bool stock5[] = { true, false };
    bool bestseller5[] = { true, false };
    bool noStock5[] = { false, true };
    bool sale5[] = { true, false };
    bool archive5[] = { false, true };

    std::cout << "Тест 5 (Граничные статусы): "
        << (checkCatalog(electronic5, discount5, stock5, bestseller5, noStock5, sale5, archive5, 2) ? "true" : "false") << "\n";

    bool archive6[] = { true, true };
    std::cout << "Тест 6 (Все архивные, проверка правила 4): " << (checkRule4(archive6, 2) ? "true" : "false") << "\n";

    return 0;
}