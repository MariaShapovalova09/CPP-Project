#pragma once
#include "Event.hpp"
#include <memory>
#include <string>
#include <vector>

class Storage {
    std::string fileName_;
public:
    explicit Storage(const std::string& fileName) : fileName_(fileName) {}

    void save(const std::vector<Event*>& events) const;

    std::vector<std::unique_ptr<Event>> load(int& skipped) const;
};

std::unique_ptr<Event> eventFromLine(const std::string& line);
