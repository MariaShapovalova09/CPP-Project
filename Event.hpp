#pragma once
#include "DateTime.hpp"
#include <ostream>
#include <string>

std::string priorityName(int priority);

class Event {
protected:
    int id_ = 0;
    std::string title_;
    Date date_;
    Time start_;
    int priority_;

    std::string commonLine() const;

public:
    Event(const std::string& title, Date date, Time start, int priority);
    virtual ~Event() = default;

    int id() const { return id_; }
    void setId(int id) { id_ = id; }
    const std::string& title() const { return title_; }
    Date date() const { return date_; }
    Time start() const { return start_; }
    int priority() const { return priority_; }

    void setTitle(const std::string& title);
    void setDate(Date date);
    virtual void setStart(Time start);
    void setPriority(int priority);

    virtual bool canBeDone() const { return false; }
    virtual void setDone(bool) {}

    virtual std::string typeCode() const = 0;
    virtual void print(std::ostream& out) const = 0;
    virtual std::string toLine() const = 0;
};

std::ostream& operator<<(std::ostream& out, const Event& e);

bool operator<(const Event& a, const Event& b);


class Lecture final : public Event {
    Time end_;
    std::string room_;
public:
    Lecture(const std::string& title, Date date, Time start, int priority, Time end, const std::string& room);
    void setStart(Time start) override;
    std::string typeCode() const override { return "lecture"; }
    void print(std::ostream& out) const override;
    std::string toLine() const override;
};

class Exam final : public Event {
    Time end_;
    std::string room_;
public:
    Exam(const std::string& title, Date date, Time start, int priority, Time end, const std::string& room);
    void setStart(Time start) override;
    std::string typeCode() const override { return "exam"; }
    void print(std::ostream& out) const override;
    std::string toLine() const override;
};

class Deadline final : public Event {
    bool done_;
public:
    Deadline(const std::string& title, Date date, Time start, int priority, bool done);
    bool canBeDone() const override { return true; }
    void setDone(bool done) override { done_ = done; }
    std::string typeCode() const override { return "deadline"; }
    void print(std::ostream& out) const override;
    std::string toLine() const override;
};

class PersonalTask final : public Event {
    bool done_;
public:
    PersonalTask(const std::string& title, Date date, Time start, int priority, bool done);
    bool canBeDone() const override { return true; }
    void setDone(bool done) override { done_ = done; }
    std::string typeCode() const override { return "personal"; }
    void print(std::ostream& out) const override;
    std::string toLine() const override;
};
