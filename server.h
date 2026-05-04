#ifndef SERVER_H
#define SERVER_H

#include <iostream>
#include "data.h"

class BusinessLogic {
private:
    DataAccess& db;

public:
    BusinessLogic(DataAccess& data) : db(data) {}

    void showResidents() {
        const auto& residents = db.getResidents();

        if (residents.empty()) {
            std::cout << "Список жильцов пуст.\n";
            return;
        }

        std::cout << "\nСписок жильцов ЖК:\n";
        for (const auto& r : residents) {
            std::cout << "ID: " << r.id
                << " | ФИО: " << r.fullName
                << " | Квартира: " << r.apartmentNumber
                << " | RFID-карта: " << r.rfidCard
                << " | Статус: " << (r.isBlocked ? "ЗАБЛОКИРОВАН" : "Активен")
                << '\n';
        }
        std::cout << '\n';
    }

    void showEvents() {
        const auto& events = db.getEvents();

        if (events.empty()) {
            std::cout << "Список событий пуст.\n";
            return;
        }

        std::cout << "\nЖурнал событий доступа:\n";
        for (const auto& e : events) {
            std::cout << "ID события: " << e.id
                << " | ID жильца: " << e.residentId
                << " | Точка прохода: " << e.doorName
                << " | Доступ: " << (e.accessGranted ? "РАЗРЕШЁН" : "ЗАПРЕЩЁН")
                << '\n';
        }
        std::cout << '\n';
    }

    void verifyAccess(const std::string& cardId, const std::string& doorName) {
        Resident* resident = db.findResidentByCard(cardId);

        if (resident == nullptr) {
            std::cout << "Доступ ЗАПРЕЩЁН: карта не найдена в системе.\n\n";
            return;
        }

        if (resident->isBlocked) {
            std::cout << "Доступ ЗАПРЕЩЁН: жилец " << resident->fullName << " заблокирован.\n\n";
            return;
        }

        std::cout << "Доступ РАЗРЕШЁН: " << resident->fullName
            << ", квартира " << resident->apartmentNumber
            << ", точка прохода: " << doorName << ".\n\n";
    }

    void addEvent(int eventId, int residentId, bool accessGranted) {
        Resident* resident = db.findResidentById(residentId);
        std::string residentName = (resident != nullptr) ? resident->fullName : "Неизвестный";

        db.addEvent({ eventId, residentId, "Подъезд 1", accessGranted });
        std::cout << "Событие успешно добавлено.\n\n";
    }
};

#endif