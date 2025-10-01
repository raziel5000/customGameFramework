#include "TaskScheduleManager.h"
#include "ofUtils.h"

TaskScheduleManager::TaskScheduleManager():currentTime(0){}
TaskScheduleManager::~TaskScheduleManager(){}

bool TaskScheduleManager::callTaskByID(std::string id)
{
    // Find the task by its ID
    auto iter = scheduleMap.find(id);
    if (iter == scheduleMap.end()) return false;

    currentTime = ofGetElapsedTimeMillis();
    TaskSchedule* task = &(iter->second);

    // Execute only if enough time has passed since last run
    if (currentTime - task->lastRun >= task->interval)
    {
        // Update last execution timestamp
        task->lastRun = currentTime;

        task->callback();
        return true;
    }

    // Return false if the task doesn't get called.
    return false;
}

void TaskScheduleManager::scheduleNewTask(TaskSchedule& newSchedule)
{
    scheduleMap[newSchedule.taskID] = newSchedule;
}

void TaskScheduleManager::removeScheduleByTaskID(std::string& taskID)
{
        scheduleMap.erase(taskID);
}

void TaskScheduleManager::iterateAllTaskSchedules()
{
    currentTime = ofGetElapsedTimeMillis();

    // Iterate over all scheduled tasks
    for (std::pair<const std::string, TaskSchedule>& task : scheduleMap)
    {
        // Check if task interval has elapsed
        if (currentTime - task.second.lastRun >= task.second.interval)
        {
            // Update last execution timestamp
            task.second.lastRun = currentTime;

            task.second.callback();
        }
    }
}

bool TaskScheduleManager::changeTaskFrequency(std::string id, int newFrequencyMillis)
{
    // Find the task by its ID
    auto iter = scheduleMap.find(id);
    if (iter == scheduleMap.end()) return false;

    // Update the execution interval
    TaskSchedule* task = &(iter->second);
    task->interval = newFrequencyMillis;

    return true;
}

