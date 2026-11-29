#include <thread>

class thread_guard
{
	std::thread& t; // std::thread is non-copyable, but multiple references
					// to the same thread object are allowed
public:
	explicit thread_guard(std::thread& t_)
		: t(t_)
	{

	}
	~thread_guard() // destructors are noexcept by default in C++11 and later
	{
		if (t.joinable()) // destructor checks if thread object is still joinable before it is destroyed
						  // attempts to join a non-joinable thread will throw a std::system_error
		{
			t.join();	  // if thread object is still joinable, destructor joins it
						  // preventing a call to std::terminate()
		}
	}
	thread_guard(thread_guard const&) = delete;				// disables copy constructor
	thread_guard& operator=(thread_guard const&) = delete;  // disables copy assignment 
															// prevents accidental duplication of responsibility for joining
															// the same thread, which could cause premature joining.
};		

void do_something(int& i)
{
	++i;
}

struct func
{
	int& i;

	func(int& i_)
		: i(i_)
	{

	}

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
	thread_guard g(t);

	do_something_in_current_thread();
} // thread_guard object destroyed here before the thread and since thread was not joined in function f()
  // destructor for thread_guard correctly joins the thread and thread object is safely destructed 

int main()
{
	f();
}