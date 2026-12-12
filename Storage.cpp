#include "Storage.hpp"
#include "Errors.hpp"
#include <cstdio>
#include <fstream>
#include <sstream>

// разрезать строку по ';'
static std::vector<std::string> splitLine(const std::string& line) {
    std::vector<std::string> parts;
    std::istringstream in(line);
    std::string part;
    while (std::getline(in, part, ';')) {
        parts.push_back(part);
    }
    if (!line.empty() && line.back() == ';') {
        parts.push_back("");
    }
    return parts;
}

static int toInt(const std::string& text) {
    std::istringstream in(text);
    int value = 0;
    std::string rest;
    if (!(in >> value) || (in >> rest)) throw InputError("ожидалось число: " + text);
    return value;
}

std::unique_ptr<Event> eventFromLine(const std::string& line) {
    std::vector<std::string> p = splitLine(line);
    if (p.size() < 6) throw InputError("мало полей");

    std::string type = p[0];
    int id = toInt(p[1]);
    std::string title = p[2];
    Date date = parseDate(p[3]);
    Time start = parseTime(p[4]);
    int priority = toInt(p[5]);

    std::unique_ptr<Event> event;
    if (type == "lecture" || type == "exam") {
        if (p.size() != 8) throw InputError("неверное число полей");
        Time end = parseTime(p[6]);
        if (type == "lecture") event = std::make_unique<Lecture>(title, date, start, priority, end, p[7]);
        else                   event = std::make_unique<Exam>(title, date, start, priority, end, p[7]);
    } else if (type == "deadline" || type == "personal") {
        if (p.size() != 7) throw InputError("неверное число полей");
        bool done = (p[6] == "1");
        if (type == "deadline") event = std::make_unique<Deadline>(title, date, start, priority, done);
        else                    event = std::make_unique<PersonalTask>(title, date, start, priority, done);
    } else {
        throw InputError("неизвестный тип события: " + type);
    }

    event->setId(id);
    return event;
}

void Storage::save(const std::vector<Event*>& events) const {
    std::string tmpName = fileName_ + ".tmp";
    {
        std::ofstream out(tmpName);
        if (!out) throw FileError("не удалось открыть файл " + tmpName);
        for (const Event* e : events) {
            out << e->toLine() << '\n';
        }
        if (!out) throw FileError("ошибка записи в файл " + tmpName);
    }
    std::remove(fileName_.c_str());
    if (std::rename(tmpName.c_str(), fileName_.c_str()) != 0) {
        throw FileError("не удалось сохранить файл " + fileName_);
    }
}

std::vector<std::unique_ptr<Event>> Storage::load(int& skipped) const {
    std::vector<std::unique_ptr<Event>> events;
    skipped = 0;

    std::ifstream in(fileName_);
    if (!in) return events;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        try {
            events.push_back(eventFromLine(line));
        } catch (const InputError&) {
            skipped++;
        }
    }
    return events;
}
