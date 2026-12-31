/* This program converts from degrees 'Celsius' to degrees
   'Fahrenheit' and 'Kelvin' and vice versa combinations. */

/* C++ Standard work libraries. */
#include <algorithm>
#include <array>
#include <climits>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>

/* Unique character constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{static_cast<T>('\n')};
template <typename T>
constexpr T V_DECIMAL_POINT	{static_cast<T>('\x2e')};
template <typename T>
constexpr T V_MINUS_SIGN	{static_cast<T>('\x2d')};
template <typename T>
constexpr T V_PLUS_SIGN		{static_cast<T>('\x2b')};

/* Symbolic constants representing dimensions. */
template <typename T>
constexpr T CONVERSION_COUNT	{static_cast<T>(6)};
template <typename T>
constexpr T MENU_WIDTH		{static_cast<T>(31)};

/* 'Base' coefficients for the conversion formulas. */
template <typename T>
constexpr T FAHRENHEIT_OFFSET	{static_cast<T>(32.0)};
template <typename T>
constexpr T FAHRENHEIT_SCALE	{static_cast<T>(1.8)};
template <typename T>
constexpr T KELVIN_OFFSET	{static_cast<T>(273.15)};

/* Working symbolic variables. */
template <typename T>
constexpr T V_ELEVEN		{static_cast<T>(11)};
template <typename T>
constexpr T V_ONE		{static_cast<T>(1)};
template <typename T>
constexpr T V_TWO		{static_cast<T>(2)};
template <typename T>
constexpr T V_ZERO		{static_cast<T>(0)};

/* Determine the type of conversion to be performed. */
enum class Converter : std::size_t
	{
		Celsius_to_Fahrenheit,
		Fahrenheit_to_Celsius,
		Celsius_to_Kelvin,
		Kelvin_to_Celsius,
		Fahrenheit_to_Kelvin,
		Kelvin_to_Fahrenheit,
		Exit_Converter
	} cnv_myConverter {Converter::Celsius_to_Fahrenheit};

/* Inner structure with conversion display message pairs. */
const struct strct_conversion_messages_pairs
	{
		const char symbol_message_conversion;
		const char message_conversion_message[V_ELEVEN<size_t>];
	}
	str_conversion_messages_pairs[CONVERSION_COUNT<size_t>][V_TWO<size_t>] =
	{
		{{'\x2b', "Celsius"}, {'\x2a', "Fahrenheit"}},
		{{'\x2b', "Fahrenheit"}, {'\x2a', "Celsius"}},
		{{'\x2b', "Celsius"}, {'\x2a', "Kelvin"}},
		{{'\x2b', "Kelvin"}, {'\x2a', "Celsius"}},
		{{'\x2b', "Fahrenheit"}, {'\x2a', "Kelvin"}},
		{{'\x2b', "Kelvin"}, {'\x2a', "Fahrenheit"}}
	};

/* Row and column dimensions of the internal structure, with message-pair deployment conversion. */
const std::size_t szt_rows_str_conversion_messages_pairs = sizeof(str_conversion_messages_pairs) / sizeof(*str_conversion_messages_pairs);
const std::size_t szt_columns_str_conversion_messages_pairs = sizeof(*str_conversion_messages_pairs) / sizeof(**str_conversion_messages_pairs);

/* Global array containing the conversion functions to be employed and used. */
template <typename T>
const std::array<std::function<T(T)>, CONVERSION_COUNT<size_t>> fn_array_conversion_source_to_target
	{
		/* Anonymous Delta function to convert from 'Celsius' degrees to 'Fahrenheit'. (fn_celsius_to_fahrenheit). */
		[](const T& t_num_degrees) -> T {return ((FAHRENHEIT_SCALE<T> * t_num_degrees) + FAHRENHEIT_OFFSET<T>);},

		/* Anonymous Delta function to convert from 'Fahrenheit' degrees to 'Celsius'. (fn_fahrenheit_to_celsius). */
		[](const T& t_num_degrees) -> T {return ((t_num_degrees - FAHRENHEIT_OFFSET<T>) / FAHRENHEIT_SCALE<T>);},

		/* Anonymous Delta function to convert from 'Celsius' degrees to 'Kelvin'. (fn_celsius_to_kelvin). */
		[](const T& t_num_degrees) -> T {return (t_num_degrees + KELVIN_OFFSET<T>);},

		/* Anonymous Delta function to convert from 'Kelvin' degrees to 'Celsius'. (fn_kelvin_to_celsius). */
		[](const T& t_num_degrees) -> T {return (t_num_degrees - KELVIN_OFFSET<T>);},

		/* Anonymous function to convert from 'Fahrenheit' degrees to 'Kelvin'. (fn_fahrenheit_to_kelvin). */
		[](const T& t_num_degrees) -> T {return (((t_num_degrees - FAHRENHEIT_OFFSET<T>) / FAHRENHEIT_SCALE<T>) + KELVIN_OFFSET<T>);},

		/* Anonymous function to convert from 'Kelvin' degrees to 'Fahrenheit'. (fn_kelvin_to_fahrenheit). */
		[](const T& t_num_degrees) -> T {return ((t_num_degrees - KELVIN_OFFSET<T>) * FAHRENHEIT_SCALE<T>) + FAHRENHEIT_OFFSET<T>;}
	};

/* Early prototypes of 'template'-like functions. */
void enter_a_pause(const std::string& str_Message);
template <typename T>
const T& enter_a_value(const std::string& str_Message, T *const &ptr_value);
template <typename T>
const auto& getCalculations(const Converter& cnv_Conv, const std::function<T(T)>& fn_MyFunction, const T *const &t_degrees, T *const &t_result);
std::string make_menu_detail(const std::string& str_Index, const std::string& str_Source, const std::string& str_Target);
std::size_t show_capture_menu();

/* Function to take breaks when strictly necessary. */
void enter_a_pause(const std::string& str_Message)
	{
		std::cout << str_Message;
		std::cin.clear();
		std::cin.get();
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);
	}

/* A function responsible for receiving an argument of type (void *) and the type of conversion—specified via an enumerated set—to be performed. */
template <typename T>
const T& enter_a_value(const std::string& str_Message, T *const &ptr_value)
	{
		/* Preliminary Working Variables. */
		static T t_storage {};

		/* Verify that a valid and correct memory address is sent. */
		if (ptr_value)
			{
				/* Function to validate that the type is numeric. */
				std::function<bool(const std::string&)> IsNumeric = [](const std::string& str_value)
					{
						/* Count plus signs, minus signs, and decimal points in the entered quantity. */
						std::size_t plus_sign_count {V_ZERO<size_t>}, minus_sign_count {V_ZERO<size_t>}, decimal_point_count {V_ZERO<size_t>};

						/* STL function that iterates through all elements of an array and returns a boolean value if all elements meet a condition. */
						return (str_value.empty()) ? false : std::all_of(str_value.begin(), str_value.end(), [&](const unsigned char& c)
							{
								switch (c)
									{
										case V_PLUS_SIGN<unsigned char>:	//Counting 'plus' characters.
											plus_sign_count++;
											return plus_sign_count <= V_ONE<size_t>;
											break;

										case V_MINUS_SIGN<unsigned char>:	//Counting 'minus' characters.
											minus_sign_count++;
											return minus_sign_count <= V_ONE<size_t>;
											break;

										case V_DECIMAL_POINT<unsigned char>:	//Counting 'dots' characters.
											decimal_point_count++;
											return decimal_point_count <= V_ONE<size_t>;
											break;
									}

								return std::isdigit(c) || c == V_PLUS_SIGN<unsigned char> || c == V_MINUS_SIGN<unsigned char> || c == V_DECIMAL_POINT<unsigned char>;
							});
					};

				/* Display the message that accompanies the keyboard-triggered capture effect. */
				std::string str_value {std::string()};	//Create a capture pop-up variable.
				std::cout << str_Message << std::flush;

				/* Verify that the input received is correct and valid. */
				if (std::getline(std::cin >> std::ws, str_value))
					{
						/* Remove all intermediate white spaces from the character string. */
						str_value.erase(std::remove_if(str_value.begin(), str_value.end(), [](const unsigned char& c){return std::isspace(c);}), str_value.end());

						/* Validate if the character string is numeric. */
						if (IsNumeric(str_value))
							std::cout << std::endl << "There is a valid numeric value." << std::endl;
						else
							{
								std::cerr << std::endl << "There are invalid alphanumeric characters!" << std::endl;
								throw std::invalid_argument("There are an invalid and incorrect number!");
							}

						/* Convert the string to a valid and workable value. */
						T t_value {};
						std::istringstream is_stream (str_value);

						if (!(is_stream >> t_value))
							std::cerr << std::endl << "Invalid numeric input!" << std::endl;

						is_stream >> std::ws;
						if (!is_stream.eof())
							std::cerr << std::endl << "Invalid numeric input!" << std::endl;

						/* Extraction of the input value as a character string. */
						std::stringstream(str_value) >> *ptr_value;

						if (t_value == *ptr_value)
							std::cout << std::endl << "The entry is correct and equivalent!" << std::endl;

						/* Displays the value obtained at the end of the conversion. */
						std::cout << "+ Characters:\t\t[" << str_value.length() << "] : [" << str_value.size() << "]." << std::endl;
						std::cout << "+ Value entered:\t[" << t_value << "] : [" << *ptr_value << "]. OK!" << std::endl << std::endl;
					}
				else
					{
						/* The information entered via the keyboard is erroneous or incorrect. */
						std::cerr << std::endl << std::endl << "Incorrect input information." << std::endl;
						std::cerr << "+ Characters: [" << std::cin.gcount() << "]." << std::endl;

						/* Validate keyboard flags. */
						if (std::cin.eof())
							std::cerr << "* EOF detected! *" << std::endl;

						if (std::cin.fail())
							std::cerr << "* Keyboard error detected! *" << std::endl;

						/* Clear keyboard input. */
						char c{};
						while (std::cin.get(c));

						/* End-of-file flooded the keyboard input! */
						if (std::cin.peek() == EOF || std::cin.peek() == CARRIAGE_RETURN<char>)
							{
								std::cerr << std::endl << "End-of-file flooded the keyboard input!" << std::endl;
								std::cin.ignore(INT_MAX, CARRIAGE_RETURN<char>);
								std::cin.clear();
							}

						/* Clearing and flushing the input buffer. */
						std::cin.clear();
						std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);

						/* Raising of special pleas. */
						std::cout << std::flush;
						std::cerr << std::endl << "> Throwing overflow exception..." << std::endl;
						throw std::overflow_error("The information coming from the keyboard input is overloaded!");
					}
			}
		else
			{
				/* Validation for cases where no usable memory address is provided. */
				std::cerr << std::endl << "A valid memory address was not provided." << std::endl;
				throw std::runtime_error("The memory location must be valid and not a null pointer!");
			}

		/* Return the persistent static value as the result in the event that no valid hostable address is available. */
		return (ptr_value) ? *ptr_value : t_storage;
	}

/* Function to display the values ​​obtained from the calculations. */
template <typename T>
const auto& getCalculations(const Converter& cnv_Conv, const std::function<T(T)>& fn_MyFunction, const T *const &t_degrees, T *const &t_result)
	{
		/* Verify and enforce that only integer or floating-point types are instantiated. */
		static_assert(std::is_arithmetic<T>::value, "'getCalculations' type 'T' function requires an arithmetic type!");

		/* Preliminary Working Variables. */
		static T t_storage {};

		/* Valid memory addresses. */
		if (t_degrees && t_result)
			{
				/* Execute the function passed as an argument. */
				const std::size_t szt_index = static_cast<size_t>(cnv_Conv);

				/* Results of the vision. */
				*t_result = fn_MyFunction(*t_degrees);
				const T t_outcomes[V_TWO<size_t>] = {*t_degrees, *t_result};
				const std::size_t szt_rows_t_outcomes = sizeof(t_outcomes) / sizeof(*t_outcomes);

				/* Output of conversion message pairs. */
				if (cnv_Conv >= Converter::Celsius_to_Fahrenheit && cnv_Conv <= Converter::Kelvin_to_Fahrenheit)
					{
						/* The function that has been sent as an argument for the calculation is executed. */
						std::cout << std::endl;
						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
						std::cout << "| Calculation results' degrees.|" << std::endl;
						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
						std::cout << "| > Option:\t[" << szt_index + V_ONE<size_t> << "]." << std::endl;
						std::cout << "+---+----+---+----+---+----+---+" << std::endl;

						/* Go through the two subscripts corresponding to the type of degrees to be converted. */
						for (std::size_t szt_idx {V_ZERO<size_t>}; szt_idx < szt_rows_t_outcomes && szt_idx < szt_columns_str_conversion_messages_pairs; szt_idx++)
							std::cout << "| " << str_conversion_messages_pairs[szt_index][szt_idx].symbol_message_conversion << " " << str_conversion_messages_pairs[szt_index][szt_idx].message_conversion_message << ":\t[" << t_outcomes[szt_idx] << "]." << std::endl;

						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
					}
				else if (cnv_Conv == Converter::Exit_Converter)
					std::cout << std::endl << "Quitting this program..." << std::endl;
				else
					std::cerr << "Invalid conversion parameter option!" << std::endl;
			}
		else
			std::cerr << std::endl << "A valid memory address was not provided for \'degrees\': [" << t_degrees << "] and \'result\': [" << t_result << "]." << std::endl;

		/* A pause is performed once the desired result is calculated and displayed. */
		enter_a_pause("Press the ENTER key to continue...");
		std::cout << std::endl;

		/* Determine the type of conversion to be performed. */
		return (t_result) ? *t_result : t_storage;
	}

/* Function that builds each detail line of the options menu, step by step. */
std::string make_menu_detail(const std::string& str_Index, const std::string& str_Source, const std::string& str_Target)
	{
		/* Preliminary Working Variables. */
		std::string str_Message {std::string()};

		/* Step-by-step construction of the character string for each menu option. */
		str_Message.append("\x7c\x20\x5b");
		str_Message.append(str_Index);
		str_Message.append("\x5d\x2e\x20");
		str_Message.append(str_Source);
		str_Message.append("\x20to\x20");
		str_Message.append(str_Target);
		str_Message.append("\x2e");

		/* Clearly validate the length of the constructed string and ensure that its limit is not exceeded. */
		if (str_Message.length() < MENU_WIDTH<std::size_t>)
			str_Message.append(MENU_WIDTH<size_t> - str_Message.length(), '\x20');

		str_Message.append("\x7c");

		/* It returns a character string constructed specifically for the options menu. */
		return str_Message;
	}

/* Function that builds the on-screen menu for conversion options. */
std::size_t show_capture_menu()
	{
		/* Preliminary working variables. */
		std::size_t szt_counter {V_ZERO<size_t>};
		std::size_t szt_option {V_ZERO<size_t>};

		/* Main menu header messages. */
		std::cout << "+===+====+===+====+===+====+===+" << std::endl;
		std::cout << "|    Temperature Conversion.   |" << std::endl;
		std::cout << "+===+====+===+====+===+====+===+" << std::endl;

		/* Automatically build the menu based on the loaded options. */
		for (std::size_t szt_idx {V_ZERO<size_t>}; szt_idx < szt_rows_str_conversion_messages_pairs; szt_idx++)
			{
				/* Fixed string-value constants to be concatenated. */
				const std::string&& str_Index  {std::to_string((szt_counter++) + V_ONE<size_t>)};
				const std::string&  str_Source {str_conversion_messages_pairs[szt_idx][V_ZERO<size_t>].message_conversion_message};
				const std::string&  str_Target {str_conversion_messages_pairs[szt_idx][V_ONE<size_t>].message_conversion_message};

				/* Build each detail line of the options menu, step by step. */
				const std::string&& str_Message {make_menu_detail(str_Index, str_Source, str_Target)};

				/* Cast the correctly constructed chain using the menu options. */
				std::cout << str_Message << std::endl;
			}

		/* Final messages in the options menu. */
		std::cout << "| [" << (szt_counter + V_ONE<std::size_t>) << "]. Quit this program.      |" << std::endl;
		std::cout << "+===+====+===+====+===+====+===+" << std::endl;

		/* Capture the selected option. */
		try {szt_option = enter_a_value<size_t>("Option: ", &szt_option);}
		catch (const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl; throw;}

		/* Return the chosen option. */
		return szt_option;
	}

//Main function.
int main()
	{
		/* Preliminary working variables. */
		double dbl_degrees {V_ZERO<double>};
		double dbl_result {V_ZERO<double>};
		std::size_t szt_option {V_ZERO<size_t>}, szt_index {V_ZERO<size_t>};

		/* Main loop that displays the conversion menu. */
		while (cnv_myConverter != Converter::Exit_Converter)
			{
				/* Converts an enumerated class to a primitive integer type. */
				try
					{
						/* Conversion from 'unsigned long integer' to 'enumerated class' type. */
						szt_option = show_capture_menu();

						/* Unsigned arithmetic wraps modulo 2^N when the option is zero. */
						szt_index = (szt_option - V_ONE<std::size_t>);

						/* Correctly convert an 'enumerated class' to a 'long unsigned int (size_t)' type. */
						cnv_myConverter = static_cast<Converter>(szt_index);
					}
				catch (const std::exception& e)
					{
						std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;
						cnv_myConverter = Converter::Exit_Converter;
					}

				/* Validate whether the converter option is within the enumerated range of the implemented class. */
				if (cnv_myConverter >= Converter::Celsius_to_Fahrenheit && cnv_myConverter <= Converter::Kelvin_to_Fahrenheit)
					{
						/* Create a concatenated string as an input message. */
						std::string str_Message {"Enter a value in\x20\x27"};
						const std::string str_Degrees ((*str_conversion_messages_pairs[szt_index]).message_conversion_message);

						/* Step-by-step construction of the character string for input message. */
						str_Message.append(str_Degrees);
						str_Message.append("\x27 degrees\x3a\x20");

						/* Validate whether the input is correct and, therefore, capable of being calculated. */
						try
							{
								/* Capture the value in 'chosen' degrees. */
								dbl_degrees = enter_a_value<double>(str_Message, &dbl_degrees);

								/* Formula to convert from 'source' to 'target'. */
								dbl_result = getCalculations<double>(cnv_myConverter, fn_array_conversion_source_to_target<double>[szt_index], &dbl_degrees, &dbl_result);
							}
						catch (const std::exception& e)
							{
								std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;
								cnv_myConverter = Converter::Exit_Converter;
							}
					}
				else if (cnv_myConverter == Converter::Exit_Converter)
					{
						/* Exit the 'while' loop that contains the options menu. */
						std::cout << std::endl << "Leaving this program..." << std::endl;
					}
				else
					{
						/* Invalid or incorrect option. */
						std::cerr << std::endl << "Invalid option: [" << szt_option << "]. Correct it!" << std::endl;
					}

				/* A forced pause is expected both in the event of an 'incorrect choice' and upon 'exiting the menu'. */
				if ((szt_index < static_cast<std::size_t>(Converter::Celsius_to_Fahrenheit)) || (szt_index > static_cast<std::size_t>(Converter::Kelvin_to_Fahrenheit)))
					{
						/* Expect a pause in any case. */
						enter_a_pause("Press the ENTER key to continue...");
						std::cout << std::endl;
					}
			}

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
