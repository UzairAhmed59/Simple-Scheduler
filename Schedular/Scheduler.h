#include <iostream>
#include <queue>
#include <chrono>
#include <functional>
#include <thread>
#include <mutex>
#include <atomic>

        // Type aliases
        using Clock = std::chrono::system_clock;  // Use system clock for  time
        using TimePoint = Clock::time_point;
        using TaskFunction = std::function<void()>;

		class TaskScheduler {

        public:
            TaskScheduler(void);
            ~TaskScheduler(void);

            void scheduleAt(TaskFunction task, TimePoint Time, bool recurring = false);

        private:
            void run();

            // Struct for scheduled task
            struct ScheduledTask {
                TimePoint executeAt;
                TaskFunction task;
                bool recurring = false;

                // Order tasks by earliest time
                bool operator>(const ScheduledTask& other) const {
                    return executeAt > other.executeAt;
                }
            };

            std::priority_queue<ScheduledTask, std::vector<ScheduledTask>, std::greater<>> tasks;
            std::mutex mutex;
            std::atomic<bool> running;
            std::thread worker;
            std::condition_variable cv;

		};