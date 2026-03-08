#pragma once

#include "Todo.h"
#include "Priority.h"
#include <vector>
#include <fstream>
#include <string>

class TodoManager {
private:
	std::vector<Todo> todos;
	int nextId = 1;
	const std::string filename = "todos.txt";
	void save();
	void load();
public:
	TodoManager();
	void add(const std::string& description);
	void list();
	void done(int id);
	void remove(int id);

	void edit(int id, const std::string& description);
	void listDone();
	void listPending();
	void clear();
	void priority(int id, const std::string& selection);
	void sort();
	void search(const std::string& keyword);
};