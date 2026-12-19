/* Test of references to constant pointers. */

/* Standard Work Libraries. */
#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>

/* Symbolic Work Constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{static_cast<T>('\n')};

/* Capture the value and return it. */
template <typename T>
const T& enter_a_value(T *const &ptr_value)
	{
		static_assert(std::is_arithmetic<T>::value, "The 'enter_a_value' type function 'T' is not arithmetic!");

		static T t_storage {};

		if (ptr_value)
			{
				std::string str_value {std::string()};

				if (std::getline(std::cin >> std::ws, str_value))
					{
						str_value.erase(std::remove_if(str_value.begin(), str_value.end(), [](const unsigned char& c){return std::isspace(c);}), str_value.end());
						std::stringstream(str_value) >> *ptr_value;

						std::cout << "+ Characters:\t\t[" << std::cin.gcount() << "]." << std::endl;
						std::cout << "+ Value entered:\t[" << *ptr_value << "]. OK!" << std::endl << std::endl;
					}
				else
					{
						std::cerr << std::endl << std::endl << "Incorrect input information." << std::endl;

						if (std::cin.eof())
							std::cerr << "* EOF detected! *" << std::endl;

						if (std::cin.fail())
							std::cerr << "* Keyboard error detected! *" << std::endl;

						char c{};
						while (std::cin.get(c)) {}

						std::cin.clear();
						std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);

						std::cerr << "> Throwing overflow exception..." << std::endl << std::endl;
						throw std::overflow_error("The information coming from the keyboard input is overloaded.");
					}
			}
		else
			{
				std::cerr << std::endl << "A valid memory address was not provided." << std::endl << std::endl;
				throw std::runtime_error("The memory location must be valid and not a null pointer.");
			}

		return (ptr_value) ? *ptr_value : t_storage;
	}

/* A function that prints the characteristics of the 'plantilla' pointer received as an argument. */
template <typename T>
void print(const T *const &ptr_value)
	{
		static_assert(std::is_arithmetic<T>::value, "The 'print' type function 'T' is not arithmetic!");

		std::cout << "Address Function Testing Values." << std::endl;
		std::cout << "(" << &ptr_value << ")." << std::endl;
		std::cout << "[" << ptr_value << "]." << std::endl;
		std::cout << "{" << *ptr_value << "}." << std::endl << std::endl;
	}

//Main function.
int main()
	{
		/* Preliminary working variables. */
		int x {}, *ptrx {&x};

		/* Initial header messages. */
		std::cout << "Program for passing pointers by reference." << std::endl;
		std::cout << "+ Enter a value: " << std::flush;

		/* Enter a value and validate your own input. */
		try{x = enter_a_value<int>(&x);}
		catch (const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		std::cout << std::endl;

		/* Display the values corresponding to the variable 'x'. */
		std::cout << "Address Main Testing 'x' Values." << std::endl;
		std::cout << "(" << &x << ")." << std::endl;
		std::cout << "[" << x << "]." << std::endl << std::endl;

		/* Print what 'x' returns as a pointer like temporary object. */
		print(&x);

		/* Display the values corresponding to the pointer variable 'ptrx'. */
		std::cout << "Address Main Testing 'ptrx' Values." << std::endl;
		std::cout << "(" << &ptrx << ")." << std::endl;
		std::cout << "[" << ptrx << "]." << std::endl;
		std::cout << "{" << *ptrx << "}." << std::endl << std::endl;

		/* Print what 'ptr' returns as a pointer when passed by reference. */
		print(ptrx);

		/* Self-deduction functions. */
		std::cout << std::endl << "Auto Testing Values." << std::endl;

		/* Top-level 'const' qualifier and reference were removed. */
		std::cout << "* Enter a value: " << std::flush;
		try{auto ref1 {enter_a_value<int>(&x)}; print(&ref1);}
		catch(const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		/* 'const' qualifier reapplied, and reference was removed. */
		std::cout << "* Enter a value: " << std::flush;
		try{const auto ref2 {enter_a_value<int>(&x)}; print(&ref2);}
		catch(const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		/* reference reapplied; low-level 'const' qualifier was not removed. */
		std::cout << "* Enter a value: " << std::flush;
		try{auto& ref3 {enter_a_value<int>(&x)}; print(&ref3);}
		catch(const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		/* reference and 'const' qualifier reapplied! */
		std::cout << "* Enter a value: " << std::flush;
		try{const auto& ref4 {enter_a_value<int>(&x)}; print(&ref4);}
		catch(const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended!" << std::endl;

		return EXIT_SUCCESS;
	}
