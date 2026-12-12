#include "ConsoleUI.hpp"
#include "Algorithms.hpp"
#include "Errors.hpp"
#include <iostream>
#include <sstream>

struct InputEnded {};

std::string ConsoleUI::readLine(const std::string& question) {
    std::cout << question;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputEnded{};

    size_t first = line.find_first_not_of(" \t\r");
    if (first == std::string::npos) return "";
    size_t last = line.find_last_not_of(" \t\r");
    return line.substr(first, last - first + 1);
}

int ConsoleUI::readNumber(const std::string& question, int min, int max, int defaultValue) {
    while (true) {
        std::string line = readLine(question);
        if (line.empty() && defaultValue != NO_DEFAULT) return defaultValue;

        std::istringstream in(line);
        int number = 0;
        std::string rest;
        if (in >> number && !(in >> rest) && number >= min && number <= max) {
            return number;
        }
        std::cout << "Введите число от " << min << " до " << max << "\n";
    }
}

Date ConsoleUI::readDate(const std::string& question) {
    while (true) {
        std::string line = readLine(question);
        if (line.empty()) return today();
        try {
            return parseDate(line);
        } catch (const InputError& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

Time ConsoleUI::readTime(const std::string& question) {
    while (true) {
        try {
            return parseTime(readLine(question));
        } catch (const InputError& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}

std::string ConsoleUI::readTitle(const std::string& question) {
    while (true) {
        std::string title = readLine(question);
        if (title.empty()) {
            std::cout << "Название не может быть пустым\n";
        } else if (title.find(';') != std::string::npos) {
            std::cout << "В названии нельзя использовать ';'\n";
        } else {
            return title;
        }
    }
}

void ConsoleUI::printMenu() {
    std::cout << "\n===== Планировщик семестра =====\n"
              << "1. Добавить событие\n"
              << "2. Изменить событие\n"
              << "3. Удалить событие\n"
              << "4. События на день\n"
              << "5. События на неделю\n"
              << "6. Фильтр по типу и приоритету\n"
              << "7. Все события\n"
              << "8. Сохранить\n"
              << "0. Выход\n";
}

void ConsoleUI::printList(const std::vector<Event*>& list) {
    if (list.empty()) {
        std::cout << "Событий нет\n";
        return;
    }
    for (size_t i = 0; i < list.size(); i++) {
        std::cout << "  " << i + 1 << ". " << *list[i] << "\n";
    }
}

Event& ConsoleUI::chooseEvent(const std::string& action) {
    Date day = readDate(action + ". Дата события (Enter = сегодня): ");
    std::vector<Event*> list = planner_.onDate(day);
    if (list.empty()) throw FoundError("в этот день событий нет");

    printList(list);
    int number = readNumber("Номер события: ", 1, static_cast<int>(list.size()), NO_DEFAULT);
    return *list[number - 1];
}

void ConsoleUI::addEvent() {
    std::cout << "Тип: 1 — пара, 2 — дедлайн, 3 — экзамен, 4 — личное\n";
    int type = readNumber("Тип: ", 1, 4, NO_DEFAULT);
    std::string title = readTitle("Название: ");
    Date date = readDate("Дата ДД-ММ-ГГГГ (Enter = сегодня): ");
    Time start = readTime(type == 2 ? "Срок сдачи ЧЧ:ММ: " : "Начало ЧЧ:ММ: ");
    int priority = readNumber("Приоритет 1-3 (Enter = 2): ", 1, 3, 2);

    std::unique_ptr<Event> event;
    if (type == 1 || type == 3) {
        Time end = readTime("Конец ЧЧ:ММ: ");
        std::string room = readLine("Аудитория: ");
        if (type == 1) event = std::make_unique<Lecture>(title, date, start, priority, end, room);
        else           event = std::make_unique<Exam>(title, date, start, priority, end, room);
    } else if (type == 2) {
        event = std::make_unique<Deadline>(title, date, start, priority, false);
    } else {
        event = std::make_unique<PersonalTask>(title, date, start, priority, false);
    }

    planner_.add(std::move(event));
    std::cout << "Добавлено\n";
}

void ConsoleUI::editEvent() {
    Event& e = chooseEvent("Изменить");
    std::cout << "Сейчас: " << e << "\nНажмите Enter, чтобы оставить как есть.\n";

    std::string title = readLine("Новое название: ");
    std::string dateText = readLine("Новая дата ДД-ММ-ГГГГ: ");
    std::string timeText = readLine("Новое время ЧЧ:ММ: ");
    int priority = readNumber("Новый приоритет 1-3: ", 1, 3, e.priority());
    std::string doneText = e.canBeDone() ? readLine("Выполнено? (y/n): ") : "";

    Time newStart = timeText.empty() ? e.start() : parseTime(timeText);
    Date newDate = dateText.empty() ? e.date() : parseDate(dateText);
    if (title.find(';') != std::string::npos) throw InputError("в названии нельзя использовать ';'");

    e.setStart(newStart);
    e.setDate(newDate);
    if (!title.empty()) e.setTitle(title);
    e.setPriority(priority);
    if (doneText == "y") e.setDone(true);
    if (doneText == "n") e.setDone(false);

    std::cout << "Изменено: " << e << "\n";
}

void ConsoleUI::removeEvent() {
    Event& e = chooseEvent("Удалить");
    std::string answer = readLine("Удалить «" + e.title() + "»? (y/n): ");
    if (answer == "y") {
        planner_.remove(e.id());
        std::cout << "Удалено\n";
    }
}

void ConsoleUI::showDay() {
    Date day = readDate("Дата (Enter = сегодня): ");
    printList(planner_.onDate(day));
}

void ConsoleUI::showWeek() {
    Date day = readDate("Первый день недели (Enter = сегодня): ");
    std::vector<Event*> week = planner_.onWeek(day);
    if (week.empty()) {
        std::cout << "На эту неделю событий нет\n";
        return;
    }
    for (int i = 0; i < 7; i++) {
        std::vector<Event*> ofDay = filterList(week, [day](Event* e) { return e->date() == day; });
        if (!ofDay.empty()) {
            std::cout << "--- " << day << " ---\n";
            printList(ofDay);
        }
        day = nextDay(day);
    }
}

void ConsoleUI::showFilter() {
    std::cout << "Тип: 0 — любой, 1 — пара, 2 — дедлайн, 3 — экзамен, 4 — личное\n";
    int type = readNumber("Тип (Enter = любой): ", 0, 4, 0);
    int minPriority = readNumber("Приоритет не ниже 1-3 (Enter = любой): ", 1, 3, 1);

    std::string codes[] = {"", "lecture", "deadline", "exam", "personal"};
    printList(planner_.filter(codes[type], minPriority));
}

void ConsoleUI::showAll() {
    printList(planner_.all());
}

void ConsoleUI::saveAll() {
    storage_.save(planner_.all());
    std::cout << "Сохранено событий: " << planner_.size() << "\n";
}

void ConsoleUI::loadAll() {
    int skipped = 0;
    std::vector<std::unique_ptr<Event>> loaded = storage_.load(skipped);
    for (auto& event : loaded) {
        try {
            planner_.add(std::move(event));
        } catch (const PlannerError&) {
            skipped++;
        }
    }
    std::cout << "Загружено событий: " << planner_.size();
    if (skipped > 0) std::cout << ", пропущено испорченных строк: " << skipped;
    std::cout << "\n";
}

void ConsoleUI::run() {
    try {
        loadAll();
        while (running_) {
            printMenu();
            int choice = readNumber("> ", 0, 8, NO_DEFAULT);
            try {
                switch (choice) {
                    case 1: addEvent(); break;
                    case 2: editEvent(); break;
                    case 3: removeEvent(); break;
                    case 4: showDay(); break;
                    case 5: showWeek(); break;
                    case 6: showFilter(); break;
                    case 7: showAll(); break;
                    case 8: saveAll(); break;
                    case 0: running_ = false; break;
                }
            } catch (const PlannerError& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
    } catch (const InputEnded&) {
        std::cout << "\nВвод завершён\n";
    }

    try {
        saveAll();
    } catch (const PlannerError& e) {
        std::cout << "Не удалось сохранить: " << e.what() << "\n";
    }
}
