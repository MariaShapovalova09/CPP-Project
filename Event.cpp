#include "Event.hpp"
#include "Errors.hpp"
#include <sstream>

std::string priorityName(int priority) {
    if (priority == 1) return "низкий";
    if (priority == 2) return "средний";
    return "высокий";
}

static void checkTitle(const std::string& title) {
    if (title.empty()) throw InputError("название не может быть пустым");
    if (title.find(';') != std::string::npos) throw InputError("в названии нельзя использовать ';'");
}

static void checkText(const std::string& text) {
    if (text.find(';') != std::string::npos) throw InputError("в тексте нельзя использовать ';'");
}

static void checkPriority(int priority) {
    if (priority < 1 || priority > 3) throw InputError("приоритет должен быть от 1 до 3");
}

static void checkEnd(Time start, Time end) {
    if (!(start < end)) throw InputError("конец должен быть позже начала");
}


Event::Event(const std::string& title, Date date, Time start, int priority)
    : title_(title), date_(date), start_(start), priority_(priority) {
    checkTitle(title);
    if (!isValid(date)) throw InputError("неверная дата");
    if (!isValid(start)) throw InputError("неверное время");
    checkPriority(priority);
}

void Event::setTitle(const std::string& title) {
    checkTitle(title);
    title_ = title;
}

void Event::setDate(Date date) {
    if (!isValid(date)) throw InputError("неверная дата");
    date_ = date;
}

void Event::setStart(Time start) {
    if (!isValid(start)) throw InputError("неверное время");
    start_ = start;
}

void Event::setPriority(int priority) {
    checkPriority(priority);
    priority_ = priority;
}

std::string Event::commonLine() const {
    std::ostringstream out;
    out << typeCode() << ';' << id_ << ';' << title_ << ';' << date_ << ';' << start_ << ';' << priority_;
    return out.str();
}

std::ostream& operator<<(std::ostream& out, const Event& e) {
    e.print(out);
    return out;
}

bool operator<(const Event& a, const Event& b) {
    if (!(a.date() == b.date())) return a.date() < b.date();
    if (a.start() < b.start() || b.start() < a.start()) return a.start() < b.start();
    if (a.priority() != b.priority()) return a.priority() > b.priority();   // высокий раньше
    return a.id() < b.id();
}

Lecture::Lecture(const std::string& title, Date date, Time start, int priority, Time end, const std::string& room)
    : Event(title, date, start, priority), end_(end), room_(room) {
    if (!isValid(end)) throw InputError("неверное время конца");
    checkEnd(start, end);
    checkText(room);
}

void Lecture::setStart(Time start) {
    checkEnd(start, end_);
    Event::setStart(start);
}

void Lecture::print(std::ostream& out) const {
    out << date_ << "  " << start_ << '-' << end_ << "  [пара] " << title_;
    if (!room_.empty()) out << ", ауд. " << room_;
    out << ", приоритет " << priorityName(priority_);
}

std::string Lecture::toLine() const {
    std::ostringstream out;
    out << commonLine() << ';' << end_ << ';' << room_;
    return out.str();
}

Exam::Exam(const std::string& title, Date date, Time start, int priority, Time end, const std::string& room)
    : Event(title, date, start, priority), end_(end), room_(room) {
    if (!isValid(end)) throw InputError("неверное время конца");
    checkEnd(start, end);
    if (room.empty()) throw InputError("у экзамена должна быть аудитория");
    checkText(room);
}

void Exam::setStart(Time start) {
    checkEnd(start, end_);
    Event::setStart(start);
}

void Exam::print(std::ostream& out) const {
    out << date_ << "  " << start_ << '-' << end_ << "  [экзамен] " << title_
        << ", ауд. " << room_ << ", приоритет " << priorityName(priority_);
}

std::string Exam::toLine() const {
    std::ostringstream out;
    out << commonLine() << ';' << end_ << ';' << room_;
    return out.str();
}

Deadline::Deadline(const std::string& title, Date date, Time start, int priority, bool done)
    : Event(title, date, start, priority), done_(done) {}

void Deadline::print(std::ostream& out) const {
    out << date_ << "  до " << start_ << "  [дедлайн] " << title_
        << (done_ ? " [сделано]" : " [не сделано]") << ", приоритет " << priorityName(priority_);
}

std::string Deadline::toLine() const {
    return commonLine() + ';' + (done_ ? "1" : "0");
}

PersonalTask::PersonalTask(const std::string& title, Date date, Time start, int priority, bool done)
    : Event(title, date, start, priority), done_(done) {}

void PersonalTask::print(std::ostream& out) const {
    out << date_ << "  " << start_ << "  [личное] " << title_
        << (done_ ? " [сделано]" : " [не сделано]") << ", приоритет " << priorityName(priority_);
}

std::string PersonalTask::toLine() const {
    return commonLine() + ';' + (done_ ? "1" : "0");
}
