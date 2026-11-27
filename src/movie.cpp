#include "movie.h"

#include <limits>

bool Movie::isValidName(const std::string& text) {
    bool hasContent = false;
    for (unsigned char symbol : text) {
        if (symbol < 32 || symbol == 127) {
            return false;
        }
        if (symbol != ' ') {
            hasContent = true;
        }
    }
    return hasContent;
}

int Movie::activeLicenses() const {
    return totalLicenses_ - availableLicenses_;
}

bool Movie::isAvailable() const {
    return availableLicenses_ > 0;
}

// Ділення дійсне: 150 хвилин дають 2.5 години.
double Movie::durationHours() const {
    return durationMinutes_ / 60.0;
}

bool Movie::setTitle(const std::string& title) {
    if (!isValidName(title)) {
        return false;
    }
    title_ = title;
    return true;
}

bool Movie::setDirector(const std::string& director) {
    if (!isValidName(director)) {
        return false;
    }
    director_ = director;
    return true;
}

bool Movie::setYear(int year) {
    if (year < 1888 || year > 2026) {
        return false;
    }
    year_ = year;
    return true;
}

bool Movie::setDurationMinutes(int minutes) {
    if (minutes <= 0) {
        return false;
    }
    durationMinutes_ = minutes;
    return true;
}

bool Movie::addLicenses(int count) {
    // Перевіряємо переповнення ДО додавання до обох лічильників.
    if (count <= 0 ||
        count > std::numeric_limits<int>::max() - totalLicenses_) {
        return false;
    }
    totalLicenses_ += count;
    availableLicenses_ += count;
    return true;
}

bool Movie::lendLicense() {
    if (availableLicenses_ == 0) {
        return false;
    }
    --availableLicenses_;
    return true;
}

bool Movie::returnLicense() {
    if (availableLicenses_ >= totalLicenses_) {
        return false;
    }
    ++availableLicenses_;
    return true;
}

bool Movie::checkInvariant() const {
    return isValidName(title_) &&
           isValidName(director_) &&
           year_ >= 1888 && year_ <= 2026 &&
           durationMinutes_ > 0 &&
           totalLicenses_ >= 0 &&
           availableLicenses_ >= 0 && availableLicenses_ <= totalLicenses_;
}
