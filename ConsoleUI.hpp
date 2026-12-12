#pragma once
#include "Planner.hpp"
#include "Storage.hpp"
#include <string>
#include <vector>

const int NO_DEFAULT = -1;

class ConsoleUI {
    Planner& planner_;
    Storage& storage_;
    bool running_ = true;

    std::string readLine(const std::string& question);
    int readNumber(const std::string& question, int min, int max, int defaultValue);
    Date readDate(const std::string& question);
    Time readTime(const std::string& question);
    std::string readTitle(const std::string& question);

    void printMenu();
    void printList(const std::vector<Event*>& list);

    Event& chooseEvent(const std::string& action);

    void addEvent();
    void editEvent();
    void removeEvent();
    void showDay();
    void showWeek();
    void showFilter();
    void showAll();
    void saveAll();
    void loadAll();

public:
    ConsoleUI(Planner& planner, Storage& storage) : planner_(planner), storage_(storage) {}
    void run();
};
