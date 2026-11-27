#include "movie.h"

#include <iostream>

// Константне посилання перевіряє const-коректність читання.
void printMovie(const Movie& movie) {
    std::cout << "Назва: " << movie.title() << '\n'
              << "Режисер: " << movie.director() << '\n'
              << "Рік: " << movie.year() << '\n'
              << "Тривалість: " << movie.durationMinutes() << " хв ("
              << movie.durationHours() << " год)\n"
              << "Усього ліцензій: " << movie.totalLicenses() << '\n'
              << "Доступно: " << movie.availableLicenses() << '\n'
              << "Активно: " << movie.activeLicenses() << '\n'
              << "Можна видати: " << std::boolalpha
              << movie.isAvailable() << '\n';
}

int main() {
    Movie movie;
    if (!movie.setTitle("Навчальний фільм") ||
        !movie.setDirector("Олена Коваль") ||
        !movie.setYear(2020) || !movie.setDurationMinutes(150) ||
        !movie.addLicenses(3) || !movie.lendLicense()) {
        std::cerr << "Не вдалося підготувати приклад.\n";
        return 1;
    }
    printMovie(movie);
    if (!movie.returnLicense()) {
        return 1;
    }
    std::cout << "Після повернення: "
              << movie.availableLicenses() << '\n';
    return 0;
}
