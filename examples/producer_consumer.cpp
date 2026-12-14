#include <queue>
#include <iostream>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <functional>
#include <vector>
#include <stdexcept>

void produce(std::queue<int>& q, std::mutex& queueMutex,
    std::condition_variable& cv, bool& finished,
    int count){
    for(int i=1; i<=count;i++){
    {
        std::lock_guard<std::mutex> lock(queueMutex);
        q.push(i);
    }
        cv.notify_one();}
        //notify consumer

    {
        std::lock_guard<std::mutex> lock(queueMutex);
        finished=true;
    }
        cv.notify_one();
}

void consume(std::queue<int>& q, std::mutex& queueMutex,
    std::condition_variable& cv, bool& finished, std::vector<int>& processed){
    while(true){
        int value;
        {
            std::unique_lock<std::mutex> lock(queueMutex); //等待时需要自动解锁，醒来后重新加锁

            cv.wait(lock, [&]{
                return finished || !q.empty();
                //返回true表示有数据，或者生产已结束：不需要等待，直接执行后面的代码。
                //返回false表示队列为空，而且生产没结束：B 释放锁，进入等待，暂停执行。
            });

            if(finished && q.empty()){
                break;
            }

            value=q.front();
            q.pop();

        }
        std::cout << value << "\n"; //print after unlock
        processed.push_back(value); //record the value


    }


}

int main(){
    std::queue<int> q;
    std::mutex queueMutex; // finish
    bool finished = false;
    std::condition_variable cv; // conditional variable
    std::vector<int> processed;
    const int count=0;

    std::thread producer( //create thread
        produce,
        std::ref(q),// use the original object
        std::ref(queueMutex),
        std::ref(cv),
        std::ref(finished),
        count
    );

    std::thread consumer(
        consume,
        std::ref(q),
        std::ref(queueMutex),
        std::ref(cv),
        std::ref(finished),
        std::ref(processed)
    );

    // check after these two threads finish
    producer.join();
    consumer.join();

    if (processed.size() != count) {
    throw std::runtime_error("Expected 5 processed values");
    }

    for (std::size_t i = 0; i < processed.size(); ++i) {
        if(processed[i] != i+1){
            throw std::runtime_error("Expected in order!");
        }
    }

    std::cout << "Producer-Consumer test passed\n";
    return 0;
}

/* producer–consumer example using two threads and a shared queue.
 A mutex protects the shared state, and a condition variable lets the consumer wait for data.
 tested normal input and zero input, checking the output sequence and that the program exits correctly.*/