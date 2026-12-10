#include <iostream>
#include <vector>
#include <string>
#include <cstddef>

struct TodoItem {
    std::string title;
    bool completed = false;
};

class Storage {
private:
    std::vector<TodoItem> Todo;

public:
    void storageToDo(const std::string& title) {
        Todo.push_back({title, false});
    }

    const std::vector<TodoItem>& getToDos() const {
        return Todo;
    }

    bool markComplete(std::size_t index) {
        if (Todo.at(index).completed) {
            return false;
        }
        Todo.at(index).completed = true;
        return true;
    }
};

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(" \t");
    return text.substr(first, last - first + 1);
}

int main() {
    Storage storage;
    std::string choice;

    while (true) {
        std::cout << "1 Add a to-do item\n"
                  << "2 Check list\n"
                  << "3 Mark an item as complete\n"
                  << "0 Exit\n"
                  << "---------------------------\n"
                  << "Please enter your choice: " << std::endl;

        if (!std::getline(std::cin, choice)) {
            return 0;
        }
        choice = trim(choice);

        if (choice != "0" && choice != "1" &&
            choice != "2" && choice != "3") {
            std::cout << "Invalid input\n";
            continue;
        }

        switch (choice[0]) {
        case '1': {
            std::cout << "Please enter your to-do item\n";
            std::string title;
            if (!std::getline(std::cin, title)) {
                return 0;
            }
            title = trim(title);
            if (title.empty()) {
                std::cout << "A to-do item cannot be empty.\n";
                break;
            }
            storage.storageToDo(title);
            std::cout << "Added successfully\n\n";
            break;
        }
        case '2': {
            const auto& todos = storage.getToDos();
            if (todos.empty()) {
                std::cout << "The list is empty\n";
            } else {
                for (std::size_t i = 0; i < todos.size(); ++i) {
                    std::cout << i + 1 << ". "
                              << (todos[i].completed ? "[x] " : "[ ] ")
                              << todos[i].title << '\n';
                }
                std::cout << '\n';
            }
            break;
        }
        case '3': {
            const auto count = storage.getToDos().size();
            if (count == 0) {
                std::cout << "There are no items to mark as complete.\n";
                break;
            }
            std::cout << "Enter the item number: " << std::endl;
            std::string number;
            if (!std::getline(std::cin, number)) {
                return 0;
            }
            number = trim(number);
            if (number.empty() ||
                number.find_first_not_of("0123456789") != std::string::npos) {
                std::cout << "Invalid item number.\n";
                break;
            }

            // Bound the value before converting it, even for very long inputs.
            const auto firstDigit = number.find_first_not_of('0');
            if (firstDigit == std::string::npos) {
                std::cout << "Invalid item number.\n";
                break;
            }
            number.erase(0, firstDigit);
            const auto maximum = std::to_string(count);
            if (number.size() > maximum.size() ||
                (number.size() == maximum.size() && number > maximum)) {
                std::cout << "Invalid item number.\n";
                break;
            }
            const auto itemNumber = static_cast<std::size_t>(std::stoull(number));
            if (storage.markComplete(itemNumber - 1)) {
                std::cout << "Item " << itemNumber << " marked as complete.\n";
            } else {
                std::cout << "Item " << itemNumber << " is already complete.\n";
            }
            break;
        }
        case '0':
            std::cout << "Goodbye\n";
            return 0;
        }
    }
}
