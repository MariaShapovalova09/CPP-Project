#include "Planner.hpp"
#include "Algorithms.hpp"

int Planner::add(std::unique_ptr<Event> event) {
    return events_.add(std::move(event));
}

void Planner::remove(int id) {
    events_.remove(id);
}

Event& Planner::get(int id) {
    return events_.get(id);
}

std::vector<Event*> Planner::all() const {
    std::vector<Event*> list = events_.all();
    sortByValue(list);
    return list;
}

std::vector<Event*> Planner::onDate(Date day) const {
    return filterList(all(), [day](Event* e) { return e->date() == day; });
}

std::vector<Event*> Planner::onWeek(Date firstDay) const {
    Date lastDay = firstDay;
    for (int i = 0; i < 6; i++) lastDay = nextDay(lastDay);

    return filterList(all(), [firstDay, lastDay](Event* e) {
        return !(e->date() < firstDay) && !(lastDay < e->date());
    });
}

std::vector<Event*> Planner::filter(const std::string& typeCode, int minPriority) const {
    std::vector<Event*> list = all();
    if (!typeCode.empty()) {
        list = filterList(list, [typeCode](Event* e) { return e->typeCode() == typeCode; });
    }
    list = filterList(list, [minPriority](Event* e) { return e->priority() >= minPriority; });
    return list;
}
