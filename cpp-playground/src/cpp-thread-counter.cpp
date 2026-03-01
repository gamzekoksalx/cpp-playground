#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

// Shared counter value used by both threads
int counterValue = 0;

// Flag that tells thread 2 when thread 1 has reached 20
bool finishedCountingUp = false;

// Synchronization tools
std::mutex counterMutex;
std::condition_variable counterReachedTwenty;

// Separate mutex only to keep console output clean
std::mutex printMutex;

void countUpToTwenty() {
    for (int number = 0; number <= 20; ++number) {
        {
            std::lock_guard<std::mutex> lock(counterMutex);
            counterValue = number; // update shared counter

            // prevent mixed console output from two threads
            std::lock_guard<std::mutex> printLock(printMutex);
            std::cout << "Thread 1 counting up: " << counterValue << std::endl;

            if (number == 20) {
                finishedCountingUp = true;       // signal completion
                counterReachedTwenty.notify_one(); // wake thread 2
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(120)); // slow for visibility
    }
}

void countDownToZero() {
    // wait until thread 1 finishes counting up
    {
        std::unique_lock<std::mutex> lock(counterMutex);
        counterReachedTwenty.wait(lock, [] { return finishedCountingUp; });
    }

    for (int number = 20; number >= 0; --number) {
        {
            std::lock_guard<std::mutex> lock(counterMutex);
            counterValue = number; // update shared counter

            std::lock_guard<std::mutex> printLock(printMutex);
            std::cout << "Thread 2 counting down: " << counterValue << std::endl;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(120));
    }
}

int main() {
    std::thread threadUp(countUpToTwenty);
    std::thread threadDown(countDownToZero);

    threadUp.join();    // wait for first thread
    threadDown.join();  // wait for second thread

    std::cout << "Program finished." << std::endl;
    return 0;
}
