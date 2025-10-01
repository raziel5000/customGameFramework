#pragma once
#include <string>
#include <unordered_map>
#include <functional>

// Represents a single scheduled task with its interval, last run timestamp,
// associated callback function, and an identifier string.
struct TaskSchedule
{
	unsigned long interval;
	unsigned long lastRun;
	std::function<void()> callback;
	std::string taskID;

	TaskSchedule()
		: interval(0), lastRun(0), callback(nullptr), taskID("") {
	}

	TaskSchedule(unsigned long parInterval,
		std::function<void()> parCallback,
		std::string parTaskID)
		: interval(parInterval), lastRun(0), callback(parCallback), taskID(parTaskID) {
	}
};

// TaskScheduleManager acts as a simple cooperative scheduler.
// Tasks are executed only when iterateAllTaskSchedules() or callTaskByID()
// is explicitly called from the main loop. This schedule executes them only if their interval has elapsed.
class TaskScheduleManager
{
private:
	unsigned long currentTime;
	std::unordered_map<std::string, TaskSchedule> scheduleMap;

public:
	TaskScheduleManager();
	~TaskScheduleManager();

	// Executes the task with the given ID if it exists and its interval has elapsed.
	// Returns true if the task exists and it is executed otherwise returns false.
	bool callTaskByID(std::string id);

	// Adds a new task or updates an existing one with the same ID.
	void scheduleNewTask(TaskSchedule& newSchedule);

	// Removes a scheduled task by its ID.
	void removeScheduleByTaskID(std::string& taskID);

	// Iterates over all tasks and executes those whose interval has elapsed.
	void iterateAllTaskSchedules();

	// Changes the execution interval (in ms) of the task with the given ID.
	// Returns false if the task was not found.
	bool changeTaskFrequency(std::string id, int newFrequencyMillis);
};
