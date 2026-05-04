#ifndef DATA_H
#define DATA_H

#include <string>
#include <vector>

struct Resident {
    int id;
    std::string fullName;
    int apartmentNumber;
    std::string rfidCard;
    bool isBlocked;
};

struct Event {
    int id;
    int residentId;
    std::string doorName;
    bool accessGranted;
};

class DataAccess {
private:
    std::vector<Resident> residents;
    std::vector<Event> events;

public:
    DataAccess() {
        residents.push_back({ 1, "Иванов Иван", 48, "RFID-45A2", false });
        residents.push_back({ 2, "Петрова Анна", 52, "RFID-78B1", false });
        residents.push_back({ 3, "Сидоров Олег", 48, "RFID-91C3", true });

        events.push_back({ 1, 1, "Подъезд 1", true });
        events.push_back({ 2, 3, "Подъезд 1", false });
    }

    std::vector<Resident>& getResidents() {
        return residents;
    }

    std::vector<Event>& getEvents() {
        return events;
    }

    Resident* findResidentByCard(const std::string& cardId) {
        for (auto& r : residents) {
            if (r.rfidCard == cardId) {
                return &r;
            }
        }
        return nullptr;
    }

    Resident* findResidentById(int id) {
        for (auto& r : residents) {
            if (r.id == id) {
                return &r;
            }
        }
        return nullptr;
    }

    void addEvent(const Event& event) {
        events.push_back(event);
    }
};

#endif