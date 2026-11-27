#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "movie.h"

#include <limits>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

// Друг повертає лише результат перевірки, а не доступ до полів.
struct MovieTestAccess {
    static bool valid(const Movie& movie) {
        return movie.checkInvariant();
    }
};

namespace {
auto state(const Movie& m) {
    return std::make_tuple(m.title(), m.director(), m.year(),
                          m.durationMinutes(), m.totalLicenses(),
                          m.availableLicenses());
}
}

// Спроби змінити рядок через геттер не повинні компілюватися.
static_assert(std::is_same_v<
              decltype(std::declval<const Movie&>().title()),
              const std::string&>);
static_assert(std::is_same_v<
              decltype(std::declval<const Movie&>().director()),
              const std::string&>);

TEST_CASE("case_1") {
    INFO("Початковий стан коректний");
    const Movie m;
    CHECK(MovieTestAccess::valid(m));
    CHECK(m.totalLicenses() == 0);
    CHECK(m.availableLicenses() == 0);
    CHECK(m.activeLicenses() == 0);
    CHECK_FALSE(m.isAvailable());
}

TEST_CASE("case_2") {
    INFO("Коректні зміни метаданих");
    Movie m;
    CHECK(m.setTitle("Фільм"));
    CHECK(m.setDirector("Режисер"));
    CHECK(m.setYear(2020));
    CHECK(m.setDurationMinutes(150));
    CHECK(m.title() == "Фільм");
    CHECK(m.director() == "Режисер");
    CHECK(m.year() == 2020);
    CHECK(m.durationMinutes() == 150);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_3") {
    INFO("Порожня назва не змінює жодного поля");
    Movie m;
    const auto before = state(m);
    CHECK_FALSE(m.setTitle(""));
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_4") {
    INFO("Пробіли та керувальні символи відхиляються");
    Movie m;
    const auto before = state(m);
    CHECK_FALSE(m.setTitle("   "));
    CHECK_FALSE(m.setDirector(""));
    CHECK_FALSE(m.setDirector("Ім'я\n"));
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_5") {
    INFO("Обидві межі року допустимі");
    Movie m;
    CHECK(m.setYear(1888));
    CHECK(m.year() == 1888);
    CHECK(m.setYear(2026));
    CHECK(m.year() == 2026);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_6") {
    INFO("Рік поза межами: стан незмінний");
    Movie m;
    REQUIRE(m.setYear(2000));
    const auto before = state(m);
    CHECK_FALSE(m.setYear(1887));
    CHECK_FALSE(m.setYear(2027));
    CHECK_FALSE(m.setYear(-1));
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_7") {
    INFO("Тривалість лише додатна; години обчислюються");
    Movie m;
    REQUIRE(m.setDurationMinutes(150));
    const auto before = state(m);
    CHECK_FALSE(m.setDurationMinutes(0));
    CHECK_FALSE(m.setDurationMinutes(-5));
    CHECK(state(m) == before);
    CHECK(m.durationHours() == doctest::Approx(2.5));
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_8") {
    INFO("Додавання одночасно змінює обидва лічильники");
    Movie m;
    CHECK(m.addLicenses(3));
    CHECK(m.totalLicenses() == 3);
    CHECK(m.availableLicenses() == 3);
    CHECK(m.activeLicenses() == 0);
    CHECK(m.isAvailable());
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_9") {
    INFO("Нульова та від'ємна кількість відхиляються");
    Movie m;
    REQUIRE(m.addLicenses(2));
    const auto before = state(m);
    CHECK_FALSE(m.addLicenses(0));
    CHECK_FALSE(m.addLicenses(-2));
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_10") {
    INFO("Видача останньої ліцензії");
    Movie m;
    REQUIRE(m.addLicenses(1));
    CHECK(m.lendLicense());
    CHECK(m.availableLicenses() == 0);
    CHECK(m.totalLicenses() == 1);
    CHECK(m.activeLicenses() == 1);
    CHECK_FALSE(m.isAvailable());
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_11") {
    INFO("Видача за відсутності ліцензій відхиляється");
    Movie m;
    const auto before = state(m);
    CHECK_FALSE(m.lendLicense());
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_12") {
    INFO("Повернення виданої ліцензії");
    Movie m;
    REQUIRE(m.addLicenses(2));
    REQUIRE(m.lendLicense());
    CHECK(m.returnLicense());
    CHECK(m.availableLicenses() == 2);
    CHECK(m.activeLicenses() == 0);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_13") {
    INFO("Зайве повернення не змінює стан");
    Movie m;
    REQUIRE(m.addLicenses(2));
    const auto before = state(m);
    CHECK_FALSE(m.returnLicense());
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_14") {
    INFO("Повернення за нульового запасу відхиляється");
    Movie m;
    const auto before = state(m);
    CHECK_FALSE(m.returnLicense());
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_15") {
    INFO("Додавання зберігає кількість активних ліцензій");
    Movie m;
    REQUIRE(m.addLicenses(3));
    REQUIRE(m.lendLicense());
    REQUIRE(m.addLicenses(4));
    CHECK(m.totalLicenses() == 7);
    CHECK(m.availableLicenses() == 6);
    CHECK(m.activeLicenses() == 1);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_16") {
    INFO("Переповнення int відхиляється до зміни стану");
    Movie m;
    REQUIRE(m.addLicenses(std::numeric_limits<int>::max()));
    const auto before = state(m);
    CHECK_FALSE(m.addLicenses(1));
    CHECK(state(m) == before);
    REQUIRE(m.lendLicense());
    CHECK(m.returnLicense());
    CHECK(state(m) == before);
    CHECK(MovieTestAccess::valid(m));
}

TEST_CASE("case_17") {
    INFO("Статична перевірка формату тексту");
    CHECK(Movie::isValidName("Тіні забутих предків"));
    CHECK(Movie::isValidName("A"));
    CHECK_FALSE(Movie::isValidName(""));
    CHECK_FALSE(Movie::isValidName("   "));
    CHECK_FALSE(Movie::isValidName("A\tB"));
    CHECK_FALSE(Movie::isValidName(std::string("A\0B", 3)));
    CHECK_FALSE(Movie::isValidName(std::string(1, '\x7f')));
}

TEST_CASE("case_18") {
    INFO("Інваріант після послідовності видач і повернень");
    Movie m;
    REQUIRE(m.addLicenses(5));
    for (int i = 0; i < 5; ++i) {
        CHECK(m.lendLicense());
        CHECK(MovieTestAccess::valid(m));
    }
    CHECK_FALSE(m.lendLicense());
    for (int i = 0; i < 5; ++i) {
        CHECK(m.returnLicense());
        CHECK(MovieTestAccess::valid(m));
    }
    const auto before = state(m);
    CHECK_FALSE(m.returnLicense());
    CHECK(state(m) == before);
    const Movie& readOnly = m;
    CHECK(readOnly.durationHours() > 0);
    CHECK(readOnly.isAvailable());
    CHECK(MovieTestAccess::valid(readOnly));
}
