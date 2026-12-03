/* The primary purpose of this program is to generate a series of random numbers—based on the number of tickets,
   the number of sets per ticket, and the number of values ​​per set—and store them in a container structure
   that combines elements of a vector, a list, and a set.

   The program then iterates through this container, displays the execution time for each function,
   and outputs the current date and time—properly formatted—whenever a function is called.

   This program obtains the current date and time and generates a series of tickets with random numbers
   for a drawing.
*/

/* Standard Work Libraries. */
#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <list>
#include <set>
#include <sstream>
#include <vector>

/* Symbolic work constants. */
template <typename T>
constexpr T V_ONE	{static_cast<T>(1)};
template <typename T>
constexpr T V_ZERO	{static_cast<T>(0)};

/* Forward declarations of functions. */
void captureDrawData(std::size_t *const &ptr_tickets, std::size_t *const &ptr_series, std::size_t *const &ptr_numbers, std::size_t *const &ptr_minimum, std::size_t *const &ptr_maximum);
template <typename T>
const T& enter_a_data(const std::string& str_Message, T *const &ptr_value);
std::vector<std::list<std::set<std::size_t>>> storeVectorListSets(const std::size_t& tickets, const std::size_t& series, const std::size_t& numbers, const std::size_t& minimum, const std::size_t& maximum);
void viewConcurrentTime();
std::size_t viewVectorListSets(const std::vector<std::list<std::set<std::size_t>>> &vector_of_tickets);

/* A function that captures and returns each input value for the draw. */
void captureDrawData(std::size_t *const &ptr_tickets, std::size_t *const &ptr_series, std::size_t *const &ptr_numbers, std::size_t *const &ptr_minimum, std::size_t *const &ptr_maximum)
	{
		/* Verify that the pointers hold valid memory addresses. */
		if (ptr_tickets && ptr_series && ptr_numbers && ptr_maximum && ptr_minimum)
			{
				std::cout << "Obtaining the Draw data." << std::endl;

				*ptr_tickets = enter_a_data<std::size_t>("+ Number of tickets: ", ptr_tickets);
				*ptr_series = enter_a_data<std::size_t>("+ Number of series per ticket: ", ptr_series);
				*ptr_numbers = enter_a_data<std::size_t>("+ Number of numbers per serie per ticket: ", ptr_numbers);
				*ptr_minimum = enter_a_data<std::size_t>("+ Minimum value for each serie: ", ptr_minimum);
				*ptr_maximum = enter_a_data<std::size_t>("+ Maximum value for each serie: ", ptr_maximum);

				/* Choose between the minimum and maximum value. */
				if (*ptr_maximum < *ptr_minimum)
					std::swap(*ptr_minimum, *ptr_maximum);
			}
		else
			{
				/* Error messages if empty or null pointers are passed for data capture. */
				std::cerr << std::endl << "Empty or null pointers!" << std::endl;
				std::cerr << "+ Tickets:\t[" << ptr_tickets << "]." << std::endl;
				std::cerr << "+ Series:\t[" << ptr_series << "]." << std::endl;
				std::cerr << "+ Numbers:\t[" << ptr_numbers << "]." << std::endl;
				std::cerr << "+ Minimum:\t[" << ptr_minimum << "]." << std::endl;
				std::cerr << "+ Maximum:\t[" << ptr_maximum << "]." << std::endl;
			}
	}

/* Get a given value from the keyboard. */
template <typename T>
const T& enter_a_data(const std::string& str_Message, T *const &ptr_value)
	{
		static T t_storage {};

		if (ptr_value)
			{
				std::cout << str_Message << std::flush;
				std::string str_data {std::string()};
				std::getline(std::cin >> std::ws, str_data);
				str_data.erase(std::remove_if(str_data.begin(), str_data.end(), ::isspace), str_data.end());
				std::stringstream(str_data) >> *ptr_value;

				std::cout << "Value entered:\t[" << *ptr_value << "]. OK!" << std::endl;
			}
		else
			std::cerr << std::endl << "A valid memory address was not provided!" << std::endl;

		return (ptr_value) ? *ptr_value : t_storage;
	}

/* The purpose of this function is to store the entire calculated draw in a multiple container. */
std::vector<std::list<std::set<std::size_t>>> storeVectorListSets(const std::size_t& tickets, const std::size_t& series, const std::size_t& numbers, const std::size_t& minimum, const std::size_t& maximum)
	{
		/* Preliminary Working Variables. */
		std::vector<std::list<std::set<std::size_t>>> vector_of_tickets {};

		/* Random number generator. */
		std::time_t t_elapsed_seconds {std::time(&t_elapsed_seconds)};
		std::srand((unsigned int) t_elapsed_seconds);

		/* Nested loops to create the complex, multi-level container for the draw. */
		for (std::size_t ticket {}; ticket < tickets; ticket++)
			{
				std::list<std::set<std::size_t>> list_of_series {};

				/* Nested loop to create the 'list' that goes inside the 'vector'. */
				for (std::size_t serie {}; serie < series; serie++)
					{
						std::set<std::size_t> set_of_numbers {};

						/* Nested loop to create the 'set' within the 'list' that is contained inside the 'vector'. */
						for (std::size_t number {}; number < numbers; number++)
							{
								std::size_t random_number_in_range {minimum + (size_t(std::rand()) % (maximum - minimum + V_ONE<std::size_t>))};
								set_of_numbers.insert(random_number_in_range);
							}

						list_of_series.push_back(set_of_numbers);
					}

				vector_of_tickets.emplace_back(list_of_series);
			}

		/* Return the complete vector along with its aggregates. */
		return vector_of_tickets;
	}

/* This function displays the current date and time, formatted in a specific way. */
void viewConcurrentTime()
	{
		/* Preliminary Working Variables. */
		std::time_t tt {std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())};
		std::time_t tx = std::time(nullptr);

		std::tm my_tm_tt {}, my_tm_tx {};

		/* Preprocessor directives to determine which function might be available for obtaining the current date and time. */
		#ifdef _WIN32
			localtime_s(&my_tm_tt, &tt);
			localtime_s(&my_tm_tx, &tx);
		#else
			localtime_r(&tt, &my_tm_tt);
			localtime_r(&tx, &my_tm_tx);
		#endif

		/* Display of the current date and time, properly formatted. */
		std::cout << "Current \'date\' and \'time\'." << std::endl;
		std::cout << '\x5b' << std::put_time(&my_tm_tt, "%Y-%m-%d - %H:%M:%S") << '\x5d' << '\x2e' << std::endl;
		std::cout << '\x5b' << std::put_time(&my_tm_tt, "%A, %B %d, %Y - %H:%M:%S") << '\x5d' << '\x2e' << std::endl;
		std::cout << my_tm_tx.tm_hour << '\x3a' << my_tm_tx.tm_min << '\x3a' << my_tm_tx.tm_sec << '\x2e' << std::endl << std::endl;
	}

/* This function is responsible for displaying the 'vector' container for the 'list' and 'set' used in the draw. */
std::size_t viewVectorListSets(const std::vector<std::list<std::set<std::size_t>>> &vector_of_tickets)
	{
		/* Preliminary Working Variables. */
		std::size_t counter {};
		std::size_t number {}, serie {}, ticket {};

		/* Get the current time from the system clock. */
		auto now {std::chrono::system_clock::now()};

		/* Convert to time_t for use with C-style functions. */
		std::time_t time_now {std::chrono::system_clock::to_time_t(now)};

		/* Convert time_t to tm (local time). */
		std::tm local_tm {*std::localtime(&time_now)};

		/* Visualization of the complex vector for the draw. */
		std::cout << "Visualization of the complex vector for the draw." << std::endl;

		/* Format the time as a string. */
		std::cout << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S") << std::endl;
		std::cout << std::put_time(&local_tm, "%A, %B %d, %Y - %H:%M:%S") << std::endl << std::endl;

		/* Traversal of the contents of the complex vector. */
		ticket = V_ZERO<std::size_t>;
		for (std::vector<std::list<std::set<std::size_t>>>::const_iterator itc_vector {std::cbegin(vector_of_tickets)}; itc_vector != std::cend(vector_of_tickets); itc_vector = next(itc_vector, V_ONE<std::size_t>))
			{
				std::cout << "Ticket #: [" << ticket++ + V_ONE<std::size_t> << "] of: [" << vector_of_tickets.size() << "]." << std::endl;

				/* Traversal of the list's contents within the vector. */
				serie = V_ZERO<std::size_t>;
				for (std::list<std::set<std::size_t>>::const_iterator itc_list {std::cbegin(*itc_vector)}; itc_list != std::cend(*itc_vector); itc_list = next(itc_list, V_ONE<std::size_t>))
					{
						std::cout << "Serie #: [" << serie++ + V_ONE<std::size_t> << "] of: [" << (*itc_vector).size() << "]." << std::endl;

						/* Traversal of the contents of the entire list within the vector. */
						number = V_ZERO<std::size_t>;
						for (std::set<std::size_t>::const_iterator itc_set {std::cbegin(*itc_list)}; itc_set != std::cend(*itc_list); itc_set = next(itc_set, V_ONE<std::size_t>))
							{
								counter++;
								std::cout << "(" << number++ + V_ONE<std::size_t> << ") = [" << *itc_set << "].\t";
							}

						std::cout << std::endl;
					}

				std::cout << std::endl;
			}

		std::cout << "[" << counter << "] Output generated results." << std::endl;

		/* Return of the count of displayed values. */
		return counter;
	}

//Main function.
int main()
	{
		/* Preliminary working variables. */
		char chr_pause {};
		std::size_t counter {}, maximum {}, minimum {};
		std::size_t numbers {}, series {}, tickets {};

		/* Types defined for calculating the duration of each function call. */
		std::chrono::time_point<std::chrono::system_clock> t_start {}, t_end {};
		std::chrono::duration<double> d_elapsed_seconds {};

		/* Capture the input data to calculate the draw. */
		viewConcurrentTime();
		t_start = std::chrono::system_clock::now();
		captureDrawData(&tickets, &series, &numbers, &minimum, &maximum);
		t_end = std::chrono::system_clock::now();
		d_elapsed_seconds = t_end - t_start;
		std::cout << std::endl << "* Processing time: [" << d_elapsed_seconds.count() << "] seconds." << std::endl << std::endl;
		chr_pause = enter_a_data<char>("Press the ENTER key to continue...", &chr_pause);

		/* Generation of the vector of lists and sets for the draw. */
		viewConcurrentTime();
		t_start = std::chrono::system_clock::now();
		std::vector<std::list<std::set<std::size_t>>>&& vector_tickets {storeVectorListSets(tickets, series, numbers, minimum, maximum)};
		t_end = std::chrono::system_clock::now();
		d_elapsed_seconds = t_end - t_start;
		std::cout << "* Processing time: [" << d_elapsed_seconds.count() << "] seconds." << std::endl << std::endl;
		chr_pause = enter_a_data<char>("Press the ENTER key to continue...", &chr_pause);

		/* Display the complex vector of results that was successfully generated. */
		viewConcurrentTime();
		t_start = std::chrono::system_clock::now();
		counter = viewVectorListSets(vector_tickets);
		std::cout << "[" << counter << "] Values ​​shown." << std::endl;
		t_end = std::chrono::system_clock::now();
		d_elapsed_seconds = t_end - t_start;
		std::cout << std::endl << "* Processing time: [" << d_elapsed_seconds.count() << "] seconds." << std::endl;
		chr_pause = enter_a_data<char>("Press the ENTER key to continue...", &chr_pause);

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		chr_pause = enter_a_data<char>("Press the ENTER key to continue...", &chr_pause);

		return EXIT_SUCCESS;
	}
