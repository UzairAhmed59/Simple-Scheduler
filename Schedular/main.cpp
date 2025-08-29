#include <iostream>
#include <chrono>
#include "Scheduler.h"
using namespace std;
using namespace std::chrono;

void print()
{
	std::cout << "Hello World";
}
int main(void)
{
	TaskScheduler* SimpScheduler = new TaskScheduler();
	TimePoint TP = system_clock::now() + minutes(1);
	SimpScheduler->scheduleAt(print,TP);
	std::this_thread::sleep_until(TP + minutes(5));
	return 0;
}