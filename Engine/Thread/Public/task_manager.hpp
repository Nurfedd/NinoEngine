#pragma once
#include "service.hpp"
#include <memory>
#include <vector>
#include <type_traits>
#include <functional>
#include <unordered_map>
#include "worker_pool.h"
#include "main_thread_queue.h"
#include "task.h"

namespace nino_engine {
	enum class TaskType {
		Render_Task,
		Render_Submit,
		Background_Task,
		HiPriWorker,
		LowPriWorker
	};
	class TaskManager : public Service {
	public :
		TaskManager();
		~TaskManager();

		template<typename T>
		std::shared_ptr<T> CreateNewTask() {
			static_assert(std::is_base_of<Thread::Task, T>::value);
			std::shared_ptr<T> newTask = std::make_shared<T>();
			{
				std::lock_guard lock(currentTaskMutex);
				currentTasks.push_back(newTask);
			}
			return newTask;
		}
		template<typename T>
		std::shared_ptr<T> CreateNewTask(std::function<void()> onCompleted, std::function<void()> onExecuted) {
			static_assert(std::is_base_of<Thread::Task, T>::value);
			std::shared_ptr<T> newTask = std::make_shared<T>(onCompleted, onExecuted);
			
			{
				std::lock_guard lock(currentTaskMutex);
				currentTasks.push_back(newTask);
			}
			return newTask;
		}
		// usefull for task that don't need to be waited or synchronized
		std::shared_ptr<Thread::Task> AsyncTask(TaskType taskType, std::function<void()> taskFunction);
		std::shared_ptr<Thread::Task> TaskMainThread(std::function<void()> taskFunction);

		void TaskDelayedSeconds(TaskType taskType, Thread::Task* task, float seconds);
		std::shared_ptr<Thread::Task> TaskDelayedSeconds(TaskType taskType, std::function<void()> taskFunction, float seconds);
		// cancel and destroy a task works with TaskDelayedSeconds()
		void CancelTask(Thread::Task* task);

		void Submit(TaskType taskType,Thread::Task* task);
		void SubmitToMainThread(Thread::Task* Task);

		void WaitForTasks(Thread::Task** tasks, uint32_t taskNumber);
		void WaitForTasks(std::vector<Thread::Task*>& tasks);
		template<typename T>
		std::shared_ptr<T> CreateNewTaskAndSubmit(TaskType taskType) {
			std::shared_ptr<T> newTask = CreateNewTask<T>();
			Submit(taskType,newTask);
			return newTask;
		}
		template<typename T>
		std::shared_ptr<T> CreateNewTaskAndSubmit(TaskType taskType,std::function<void()> onCompleted,std::function<void()> onExecuted) {
			std::shared_ptr<T> newTask = CreateNewTask<T>(onCompleted,onExecuted);
			Submit(taskType,newTask.get());
			return newTask;
		}
		std::vector<std::shared_ptr< Thread::Task>> ParallelFor(uint32_t size, std::function<void(uint32_t index)> onExecuted);
		void ParallelForWait(uint32_t size, std::function<void(uint32_t index)> onExecuted);
		void UpdateMainThreadTasks();

	private :

		std::unordered_map<TaskType, std::shared_ptr<Thread::WorkerPool>> workerPools;
		Thread::MainThreadQueue mainThreadTaskQueue;
		std::vector<std::shared_ptr<Thread::Task>> currentTasks;
		
		std::mutex currentTaskMutex;

		void TryStartTaskDelayedSeconds(TaskType taskType,Thread::Task* task,float seconds, std::chrono::steady_clock::time_point beginChrono);
		void TryStartTaskDelayedWithConditionSeconds(TaskType taskType, Thread::Task* task, float seconds,std::function<bool()> condition, std::chrono::steady_clock::time_point beginChrono);
		void OnTaskCompleted(Thread::Task* task);
		Thread::WorkerPool* AddNewWorkerPool(TaskType taskType, uint32_t workerCount);
	};
}