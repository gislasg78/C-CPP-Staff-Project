/* The primary purpose of this program is to perform two autonomous functions
   and assign them to threads, which are like timers that will cause both
   to run simultaneously until their autonomous execution is complete. */

/* Libraries Standards of Work. */
#include <iostream>
#include <thread>

/* Alphanumeric Work Constants. */
template <typename T>
constexpr T ANGLE_BRACKETS_OPEN		{T('\x3c')};
template <typename T>
constexpr T ANGLE_BRACKETS_CLOSE	{T('\x3e')};
template <typename T>
constexpr T BRACES_OPEN			{T('\x7b')};
template <typename T>
constexpr T BRACES_CLOSE		{T('\x7d')};
template <typename T>
constexpr T BRACKETS_OPEN		{T('\x5b')};
template <typename T>
constexpr T BRACKETS_CLOSE		{T('\x5d')};
template <typename T>
constexpr T DOT				{T('\x2e')};
template <typename T>
constexpr T PARENTHESES_OPEN		{T('\x28')};
template <typename T>
constexpr T PARENTHESES_CLOSE		{T('\x29')};

/* Symbolic Work Constants. */
template <typename T>
constexpr T V_FOUR		{T(4)};
template <typename T>
constexpr T V_ONE		{T(1)};
template <typename T>
constexpr T V_ONE_HUNDRED	{T(100)};
template <typename T>
constexpr T V_THREE		{T(3)};
template <typename T>
constexpr T V_TWO		{T(2)};
template <typename T>
constexpr T V_TWO_HUNDRED	{T(200)};
template <typename T>
constexpr T V_ZERO		{};

/* Function to be executed in the thread. */
std::size_t count(const std::size_t& id, const std::size_t& loops, const std::size_t& delay, const char& left, const char& right)
	{
		std::size_t counter {};

		for (std::size_t idx {}; idx < loops; ++idx)
			{
				std::cout << "# " << PARENTHESES_OPEN<char> << id << PARENTHESES_CLOSE<char> << "\t:\t" << left << counter++ << right << DOT<char> << std::endl;
				std::this_thread::sleep_for(std::chrono::milliseconds(delay));
			}

		return counter;
	}

//Main function.
int main()
	{
		/* Initial header message. */
		std::cout << "Multithreaded testing system in C++." << std::endl;

		/* Create three threads and assign them functions to execute. */
		std::thread thread_one(count, V_ONE<size_t>, V_ONE_HUNDRED<size_t>, V_TWO_HUNDRED<size_t>, PARENTHESES_OPEN<char>, PARENTHESES_CLOSE<char>);
		std::thread thread_two(count, V_TWO<size_t>, V_TWO_HUNDRED<size_t>, V_ONE_HUNDRED<size_t>, BRACKETS_OPEN<char>, BRACKETS_CLOSE<char>);
		std::thread thread_three(count, V_THREE<size_t>, V_TWO_HUNDRED<size_t>, V_ONE_HUNDRED<size_t>, BRACES_OPEN<char>, BRACES_CLOSE<char>);
		std::thread thread_four(count, V_FOUR<size_t>, V_ONE_HUNDRED<size_t>, V_TWO_HUNDRED<size_t>, ANGLE_BRACKETS_OPEN<char>, ANGLE_BRACKETS_CLOSE<char>);

		/* Wait for both created threads to finish their execution. */
		thread_one.join();
		thread_two.join();
		thread_three.join();
		thread_four.join();

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;

		return EXIT_SUCCESS;
	}
