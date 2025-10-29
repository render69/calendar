#include <iostream>
#include <ctime>
#include <string>
#include <iomanip>

bool isLeapYear(int yaer){
    return  (yaer % 4 == 0 && yaer % 100 != 0) || (yaer % 400 == 0);
}

int daysInMonth(int month, int year){
    switch(month){
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 31;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}

std::string weekDayName(int wday){
    switch (wday) {
        case 1: return "Понедельник";
        case 2: return "Вторник";
        case 3: return "Среда";
        case 4: return "Четверг";
        case 5: return "Пятница";
        case 6: return "Суббота";
        case 7: return "Воскресенье";
        default: return "";
    }
}

std::string monthName(int month){
    std::string names[] = {
        "Январь","Февраль","Март","Апрель","Май","Июнь",
        "Июль","Август","Сентябрь","Октябрь","Ноябрь","Декабрь"
    };
    return names[month-1];
}

int main() {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);

    int year = now->tm_year + 1900;
    int month = now->tm_mon + 1;
    int day = now->tm_mday;

    std::tm firstDay = {};
    firstDay.tm_year = year - 1900;
    firstDay.tm_mon = month - 1;
    firstDay.tm_mday = 1;
    std::mktime(&firstDay);

    int firstWeekDay = firstDay.tm_wday; 
    if (firstWeekDay == 0) firstWeekDay = 7;

    int days = daysInMonth(month, year);

    std::cout << "Год: " << year  << " Месяц: " << month << " День: " << day << std::endl;
    std::cout << year  << ":" << month << ":" << day << std::endl;
    std::cout << "Дней в текущем месяце: " << days << std::endl;
    std::cout << "День недели: " << (now->tm_wday == 0 ? 7 : now->tm_wday)
              << " (" << weekDayName((now->tm_wday == 0 ? 7 : now->tm_wday)) << ")\n\n";

    std::cout << "    " << monthName(month) << " " << year << "\n";
    std::cout << " Пн Вт Ср Чт Пт Сб Вс\n";

    for (int i = 1; i < firstWeekDay; ++i) {
        std::cout << "   ";
    }

    int currentWeekDay = firstWeekDay;
    for (int i = 1; i <= days; ++i) {
        if (i == day)
            std::cout << "\033[1;32m" << std::setw(3) << i << "\033[0m";
        else
            std::cout << std::setw(3) << i;

        if (currentWeekDay == 7) {
            std::cout << "\n";
            currentWeekDay = 1;
        } else {
            currentWeekDay++;
        }
    }

    std::cout << std::endl;
    return 0;
}
