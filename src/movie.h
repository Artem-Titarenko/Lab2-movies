#pragma once

#include <string>

// Інваріант Movie:
// 1. Назва непорожня, не лише пробіли, без керувальних символів.
// 2. Ім'я режисера відповідає таким самим вимогам до тексту.
// 3. Рік випуску лежить у межах [1888, 2026].
// 4. Тривалість у хвилинах додатна.
// 5. Загальна кількість ліцензій невід'ємна.
// 6. Зв'язок полів: доступних ліцензій від 0 до загальної кількості.
class Movie {
public:
    const std::string& title() const { return title_; }
    const std::string& director() const { return director_; }
    int year() const { return year_; }
    int durationMinutes() const { return durationMinutes_; }
    int totalLicenses() const { return totalLicenses_; }
    int availableLicenses() const { return availableLicenses_; }

    int activeLicenses() const;
    bool isAvailable() const;
    double durationHours() const;

    // За відмови повертають false і не змінюють стан об'єкта.
    bool setTitle(const std::string& title);
    bool setDirector(const std::string& director);
    bool setYear(int year);
    bool setDurationMinutes(int minutes);
    bool addLicenses(int count);
    bool lendLicense();
    bool returnLicense();

    // Перевірка формату тексту без створення об'єкта.
    static bool isValidName(const std::string& text);

private:
    // Доступ лише для перевірки інваріанта у тестах.
    friend struct MovieTestAccess;
    bool checkInvariant() const;

    std::string title_ = "Без назви";
    std::string director_ = "Невідомий";
    int year_ = 1888;
    int durationMinutes_ = 1;
    int totalLicenses_ = 0;
    int availableLicenses_ = 0;
};
