#include "TodoManager.h"
#include "Priority.h"
#include <iostream>
#include <algorithm>

// Helper method
static std::string priorityToString(Priority level) {
	switch (level) {
	case HIGH:   return "High";
	case MEDIUM: return "Medium";
	case LOW:    return "Low";
	default:     return "Unknown";
	}
}

TodoManager::TodoManager() {
	load();
}

void TodoManager::save() {
	std::ofstream file(filename);

	if (!file.is_open()) {
		std::cout << "Error: Could not open file for saving." << std::endl;
		return;
	}

	for (const Todo& todo : todos) {
		file << todo.id << "\n"
			<< todo.description << "\n"
			<< todo.completed << "\n"
			<< todo.level << "\n";
	}
}

void TodoManager::load() {
	std::ifstream file(filename);

	std::string line;
	int maxId = 0;

	while (std::getline(file, line)) {
		try {
			Todo todo;
			todo.id = std::stoi(line);

			std::getline(file, todo.description);

			std::getline(file, line);
			todo.completed = (line == "1");

			std::getline(file, line);
			todo.level = static_cast<Priority>(std::stoi(line));

			if (todo.id > maxId) {
				maxId = todo.id;
			}

			todos.push_back(todo);
		}
		catch (const std::exception& e) {
			std::cout << "Warning: Skipped malformed task in file." << std::endl;
			break;
		}
		
	}

	nextId = maxId + 1;
}

void TodoManager::add(const std::string& description) {
	todos.push_back({nextId++, description});
	save();
}

void TodoManager::list() {
	for (const Todo& todo : todos) {
		std::cout << (todo.completed ? "[X] " : "[ ] ") << todo.id << " - " << 
			priorityToString(todo.level) << " - " << todo.description << std::endl;
	}
}
void TodoManager::done(int id) {
	bool foundMatch = false;
	for (Todo& todo : todos) {
		if (todo.id == id) {
			std::cout << "Marked todo id: " << id << " completed" << std::endl;
			foundMatch = true;
			todo.completed = true;
		}
	}

	if (!foundMatch) {
		std::cout << "No todo with id: " << id << " found." << std::endl;
	}
	else {
		save();
	}
}

void TodoManager::remove(int id) {
	bool foundMatch = false;
	todos.erase(
		std::remove_if(todos.begin(), todos.end(),
			[&id, &foundMatch](const Todo& t) {
				if (t.id == id) {
					foundMatch = true;
					std::cout << "Removed todo id: " << id << std::endl;
				}
				return t.id == id;
			}),
		todos.end()
	);

	if (!foundMatch) {
		std::cout << "No todo with id: " << id << " found." << std::endl;
	}
	else {
		save();
	}
}

void TodoManager::edit(int id, const std::string& description) {
	bool foundMatch = false;
	for (Todo& todo : todos) {
		if (todo.id == id) {
			foundMatch = true;
			todo.description = description;
		}
	}

	if (!foundMatch) {
		std::cout << "No todo with id: " << id << " found." << std::endl;
	}
	else {
		save();
	}
}

void TodoManager::listDone() {
	for (const Todo& todo : todos) {
		if (todo.completed) {
			std::cout << "[X] " << todo.id << " - " << priorityToString(todo.level) 
				<< " - " << todo.description << std::endl;
		}
	}
}

void TodoManager::listPending() {
	for (const Todo& todo : todos) {
		if (!todo.completed) {
			std::cout << "[ ] " << todo.id << " - " << priorityToString(todo.level)
				<< " - " << todo.description << std::endl;
		}
	}
}

void TodoManager::clear() {
	todos.erase(
		std::remove_if(todos.begin(), todos.end(),
			[](const Todo& t) {
				return t.completed;
			}),
		todos.end()
	);
	save();
}

void TodoManager::priority(int id, const std::string& selection) {
	bool foundMatch = false;
	Priority level;

	if (selection == "high") {
		level = HIGH;
	}
	else if (selection == "medium") {
		level = MEDIUM;
	}
	else if (selection == "low") {
		level = LOW;
	}
	else {
		std::cout << "Invalid selection. Try again!" << std::endl;
		return;
	}

	for (Todo& todo : todos) {
		if (todo.id == id) {
			foundMatch = true;
			todo.level = level;
		}
	}

	if (!foundMatch) {
		std::cout << "No todo with id: " << id << " found." << std::endl;
	}
	else {
		save();
	}
}

void TodoManager::sort() {
	std::sort(todos.begin(), todos.end(),
		[](const Todo& a, const Todo& b) {
			if (a.level != b.level) {
				return a.level > b.level;
			}
			return a.id < b.id;
		});
	save();
}

void TodoManager::search(const std::string& keyword) {
	bool foundMatch = false;
	for (const Todo& todo : todos) {
		if (todo.description.find(keyword) != std::string::npos) {
			std::cout << (todo.completed ? "[X] " : "[ ] ") << todo.id << " - " << todo.description << std::endl;
			foundMatch = true;
		}
	}

	if (!foundMatch) {
		std::cout << "No description matching that keyword exists" << std::endl;
	}
	
}