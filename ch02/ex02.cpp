#include <thread>

void do_something(int& i)
{
    ++i;
}

struct func {
    int& i;
    func(int& i_) :i(i_) {}
    void operator()()
    {
        for (unsigned j = 0; j < 1000000; ++j)
        {
            do_something(i);
        }
    }
};

void do_something_in_current_thread()
{

}

void f()
{
    int some_local_state = 0;
    func my_func(some_local_state);
    std::thread t{ my_func };
    try
    {
        do_something_in_current_thread();
    } 
    catch (...) // code has two paths of entering either catch block or continuing through f()
    {
        t.join(); // in case of exception, join waits for thread t to finish and makes thread non-joinable
                  // during stack unwinding due to throw, t is destroyed safely 
        throw; // if t.join was absent, t is still joinable and the destructor of std::thread will terminate
               // the entire program, this may cause issues if the program has logic for exceptions that 
               // want the program to continue after an exception
    }
    t.join(); // normal execution path, join waits for thread t to finish and makes thread non-joinable
}             // t is destroyed safely here


// if a thread object is still joinable, it retains responsibility for managing the thread of execution
// destroying a joinable thread calls std::terminate() and terminates the entire program
// a non-joinable thread object is no longer associated with the thread of execution, calling
// join() or detach() will achieve this
// if the object does not retain responsibility for managing the thread of execution,
// it can safely be destructed

int main()
{
    f();
}