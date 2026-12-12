#pragma once
#include "Event.hpp"
#include "Repository.hpp"
#include <memory>
#include <string>
#include <vector>

class Planner {
    Repository<Event> events_;
public:
    int add(std::unique_ptr<Event> event);
    void remove(int id);
    Event& get(int id);

    std::vector<Event*> all() const;
    std::vector<Event*> onDate(Date day) const;
    std::vector<Event*> onWeek(Date firstDay) const;
    std::vector<Event*> filter(const std::string& typeCode,
                               int minPriority) const;

    int size() const { return events_.size(); }
};
