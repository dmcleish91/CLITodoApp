#pragma once

#include <string>
#include "Priority.h"

struct Todo {
	int id;
	std::string description;
	bool completed = false;
	Priority level = LOW;
};