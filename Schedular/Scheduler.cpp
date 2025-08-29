#include "Scheduler.h"

        TaskScheduler::TaskScheduler() :running(true) {

            worker = std::thread(&TaskScheduler::run, this);
        }

        TaskScheduler::~TaskScheduler() {
            {
                std::unique_lock<std::mutex> lock(mutex);
                running = false;
            }
            cv.notify_all();
            std::cout << "All  tasks done.\n";
            if (worker.joinable()) {
                worker.join();
            }
        }

        // Schedule task at specific  time
        void TaskScheduler::scheduleAt(TaskFunction task, TimePoint Time, bool recurring) {
            {
                std::unique_lock<std::mutex> lock(mutex);
                tasks.emplace(ScheduledTask{ Time, std::move(task), recurring });
            }
            cv.notify_all();
        }

        void TaskScheduler::run() {
            while (running) {

                std::unique_lock<std::mutex> lock(mutex);

                if (tasks.empty()) {
                    cv.wait(lock);
                }
                else {
                    auto now = Clock::now();
                    ScheduledTask next = tasks.top();


                    if (now >= next.executeAt)
                    {
                        tasks.pop();
                        lock.unlock();
                        next.task();

                        if (next.recurring) {
                            auto nextExecution = next.executeAt + std::chrono::hours(24);
                            scheduleAt(next.task, nextExecution, true);
                        }
                    }
                    else {
                        cv.wait_until(lock, next.executeAt);
                    }
                }
            }
        }

