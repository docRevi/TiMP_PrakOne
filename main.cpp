#include <iostream>
#include "server.h"

enum class MenuOption {
    Exit = 0,
    ShowResidents = 1,
    VerifyAccess = 2,
    AddEvent = 3,
    ShowEvents = 4
};

int main() {
    setlocale(LC_ALL, "");
    DataAccess data;
    BusinessLogic logic(data);
    int choice;

    do {
        std::cout << "\n=== Система безопасности ЖК ===\n";
        std::cout << static_cast<int>(MenuOption::ShowResidents) << ". Показать жильцов\n";
        std::cout << static_cast<int>(MenuOption::VerifyAccess) << ". Проверить доступ по карте\n";
        std::cout << static_cast<int>(MenuOption::AddEvent) << ". Добавить событие\n";
        std::cout << static_cast<int>(MenuOption::ShowEvents) << ". Показать события\n";
        std::cout << static_cast<int>(MenuOption::Exit) << ". Выход\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        switch (static_cast<MenuOption>(choice)) {
        case MenuOption::ShowResidents:
            logic.showResidents();
            break;

        case MenuOption::VerifyAccess: {
            std::string cardId;
            std::string doorName;

            std::cout << "Проверка доступа\n";
            std::cout << "Введите номер RFID-карты (например RFID-45A2): ";
            std::cin >> cardId;
            std::cout << "Введите точку прохода (например Подъезд 1): ";
            std::cin >> doorName;

            logic.verifyAccess(cardId, doorName);
            break;
        }

        case MenuOption::AddEvent: {
            int eventId;
            int residentId;
            int statusCode;

            std::cout << "Добавление события\n";
            std::cout << "Введите ID события: ";
            std::cin >> eventId;
            std::cout << "Введите ID жильца (0 если неизвестен): ";
            std::cin >> residentId;
            std::cout << "Введите статус (1 - доступ разрешён, 0 - запрещён): ";
            std::cin >> statusCode;

            logic.addEvent(eventId, residentId, statusCode == 1);
            break;
        }

        case MenuOption::ShowEvents:
            logic.showEvents();
            break;

        case MenuOption::Exit:
            std::cout << "Завершение работы программы.\n";
            break;

        default:
            std::cout << "Ошибка: выбрана неизвестная команда.\n\n";
            break;
        }
    } while (static_cast<MenuOption>(choice) != MenuOption::Exit);

    return 0;
}