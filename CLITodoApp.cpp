// CLITodoApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include "TodoManager.h"

void static clearScreen() {
    // \033[2J clears the screen, \033[H moves the cursor to the top-left
    std::cout << "\033[2J\033[1;1H";
}

int main()
{
    TodoManager manager;
    int choice = 0;

    while (true) {
        std::cout << "\n-- Todo App --\n"
            << "1.  Add Todo\n"
            << "2.  List Todos\n"
            << "3.  Mark Todo Complete\n"
            << "4.  Remove Todo\n"
            << "5.  Edit Todo Description\n"
            << "6.  List Completed Todos\n"
            << "7.  List Pending Todos\n"
            << "8.  Clear Todos\n"
            << "9.  Adjust Todo Priority\n"
            << "10. Sort Todos\n"
            << "11. Search For a Specific Todo\n"
            << "12. Exit\n"
            << "Choice: ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1: {
            std::string description;
            std::cout << "Todo Description: ";
            std::cin.ignore();
            std::getline(std::cin, description);
            manager.add(description);
            break;
        }
        case 2:
            clearScreen();
            manager.list();
            break;
        case 3: {
            int id;
            std::cout << "Enter Todo ID: ";
            std::cin >> id;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            manager.done(id);
            break;
        }
        case 4: {
            int id;
            std::cout << "Enter Todo ID: ";
            std::cin >> id;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            manager.remove(id);
            break;
        }
        case 5: {
            int id;
            std::string description;
            std::cout << "Enter Todo ID: ";
            std::cin >> id;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            std::cin.ignore();
            std::cout << "New Description: ";
            std::getline(std::cin, description);
            manager.edit(id, description);
            break;
        }
        case 6:
            manager.listDone();
            break;
        case 7:
            manager.listPending();
            break;
        case 8:
            manager.clear();
            break;
        case 9: {
            int id;
            std::string selection;
            std::cout << "Enter Todo ID: ";
            std::cin >> id;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            std::cin.ignore();
            std::cout << "Select a priority level: [low], [medium], [high]: ";
            std::getline(std::cin, selection);
            manager.priority(id, selection);
            break;
        }
        case 10:
            manager.sort();
            break;
        case 11: {
            std::string searchTerm;
            std::cout << "Enter a search term: ";
            std::cin.ignore();
            std::getline(std::cin, searchTerm);
            manager.search(searchTerm);
            break;
        }
        case 12:
            return 0;
        default:
            std::cout << "Invalid selection. Try again." << std::endl;
        }
        
    }
}