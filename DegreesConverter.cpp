/* This program converts from degrees Celsius
   to degrees Fahrenheit and Kelvin and vice versa
   combinations. */

/* C++ Standard work libraries. */
#include <algorithm>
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
constexpr T V_PLUS_SIGN		{static_cast<T>('\x2b')};
template <typename T>
constexpr T V_MINUS_SIGN	{static_cast<T>('\x2d')};

/* Working symbolic variables. */
template <typename T>
constexpr T V_273_15		{static_cast<T>(273.15)};
template <typename T>
constexpr T V_ELEVEN		{static_cast<T>(11)};
template <typename T>
constexpr T V_THIRTY_TWO	{static_cast<T>(32.0)};
template <typename T>
constexpr T V_ONE		{static_cast<T>(1)};
template <typename T>
constexpr T V_ONE_POINT_EIGHT	{static_cast<T>(1.8)};
template <typename T>
constexpr T V_SIX		{static_cast<T>(6)};
template <typename T>
constexpr T V_TWO		{static_cast<T>(2)};
template <typename T>
constexpr T V_ZERO		{static_cast<T>(0)};

/* Determine the type of conversion to be performed. */
enum class Converter : size_t
	{
		Celsius_to_Fahrenheit,
		Fahrenheit_to_Celsius,
		Celsius_to_Kelvin,
		Kelvin_to_Celsius,
		Fahrenheit_to_Kelvin,
		Kelvin_to_Fahrenheit,
		Exit_Converter
	} cnv_myConverter;

/* Inner structure with conversion display message pairs. */
const struct strct_conversion_messages_pairs
	{
		char symbol_message_conversion;
		char message_conversion_message[V_ELEVEN<size_t>];
	}
	str_conversion_mesagges_pairs[V_SIX<size_t>][V_TWO<size_t>] =
	{
		{{'\x2b', "Celsius"}, {'\x2a', "Fahrenheit"}},
		{{'\x2b', "Fahrenheit"}, {'\x2a', "Celsius"}},
		{{'\x2b', "Celsius"}, {'\x2a', "Kelvin"}},
		{{'\x2b', "Kelvin"}, {'\x2a', "Celsius"}},
		{{'\x2b', "Fahrenheit"}, {'\x2a', "Kelvin"}},
		{{'\x2b', "Kelvin"}, {'\x2a', "Fahrenheit"}}
	};

/* Early prototypes of 'template'-like functions. */
void enter_a_pause(const std::string& str_Message);
template <typename T>
const T& enter_a_value(const std::string& str_Message, T *const &ptr_value);
template <typename T>
auto& getCalculations(const Converter& cnv_Conv, const std::function<T(T)>& fn_MyFunction, const T *const &t_degrees, T *const &t_result);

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
		static T t_storage {};

		/* Function to validate that the type is numeric. */
		std::function<bool(const std::string&)> IsNumeric = [](const std::string& str_value)
			{
				std::size_t plus_sign_count {V_ZERO<size_t>}, minus_sign_count {V_ZERO<size_t>}, decimal_point_count {V_ZERO<size_t>};

				/* STL function that iterates through all elements of an array and returns a boolean value if all elements meet a condition. */
				return (str_value.empty()) ? false :
					std::all_of(str_value.begin(), str_value.end(), [&](const unsigned char& c)
					{
						switch (c)
							{
								case V_PLUS_SIGN<unsigned char>:
									plus_sign_count++;
									return plus_sign_count <= V_ONE<size_t>;
									break;

								case V_MINUS_SIGN<unsigned char>:
									minus_sign_count++;
									return minus_sign_count <= V_ONE<size_t>;
									break;

								case V_DECIMAL_POINT<unsigned char>:
									decimal_point_count++;
									return decimal_point_count <= V_ONE<size_t>;
									break;
							}

						return std::isdigit(c) || c == V_PLUS_SIGN<unsigned char> || c == V_MINUS_SIGN<unsigned char> || c == V_DECIMAL_POINT<unsigned char>;
					});
			};

		/* Verify that a valid and correct memory address is sent. */
		if (ptr_value)
			{
				std::cout << str_Message << std::flush;
				std::string str_value {std::string()};

				/* Verify that the input received is correct and valid. */
				if (std::getline(std::cin >> std::ws, str_value))
					{
						str_value.erase(std::remove_if(str_value.begin(), str_value.end(), [](const unsigned char& c){return std::isspace(c);}), str_value.end());

						/* Validate if the character string is numeric. */
						if (IsNumeric(str_value))
							std::cout << std::endl << "There is a valid numeric value." << std::endl;
						else
							std::cout << std::endl << "There are invalid alphanumeric characters!" << std::endl;

						/* Convert the string to a valid and workable value. */
						std::stringstream(str_value) >> *ptr_value;

						/* Displays the value obtained at the end of the conversion. */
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
						while (std::cin.get(c));

						std::cin.clear();
						std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);

						std::cout << std::flush;
						std::cerr << "> Throwing overflow exception..." << std::endl << std::endl;
						throw std::overflow_error("The information coming from the keyboard input is overloaded!");
					}
			}
		else
			{
				std::cerr << std::endl << "A valid memory address was not provided." << std::endl << std::endl;
				throw std::runtime_error("The memory location must be valid and not a null pointer!");
			}

		return (ptr_value) ? *ptr_value : t_storage;
	}

/* Function to display the values ​​obtained from the calculations. */
template <typename T>
auto& getCalculations(const Converter& cnv_Conv, const std::function<T(T)>& fn_MyFunction, const T *const &t_degrees, T *const &t_result)
	{
		static_assert(std::is_arithmetic<T>::value, "'getCalculations' type 'T' function requires an arithmetic type!");

		/* Valid memory addresses. */
		if (t_degrees && t_result)
			{
				/* Execute the function passed as an argument. */
				const std::size_t index = static_cast<size_t>(cnv_Conv);

				/* Results of the vision. */
				*t_result = fn_MyFunction(*t_degrees);
				const T t_outcomes[V_TWO<size_t>] = {*t_degrees, *t_result};

				/* Output of conversion message pairs. */
				if (cnv_Conv >= Converter::Celsius_to_Fahrenheit && cnv_Conv <= Converter::Kelvin_to_Fahrenheit)
					{
						/* The function that has been sent as an argument for the calculation is executed. */
						std::cout << std::endl;
						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
						std::cout << "| Calculation results' degrees.|" << std::endl;
						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
						std::cout << "| > Option:\t[" << index + V_ONE<size_t> << "]." << std::endl;
						std::cout << "+---+----+---+----+---+----+---+" << std::endl;

						/* Go through the two subscripts corresponding to the type of degrees to be converted. */
						for (std::size_t idx {V_ZERO<size_t>}; idx < V_TWO<size_t>; idx++)
							std::cout << "| " << str_conversion_mesagges_pairs[index][idx].symbol_message_conversion << " " << str_conversion_mesagges_pairs[index][idx].message_conversion_message << ":\t[" << t_outcomes[idx] << "]." << std::endl;

						std::cout << "+===+====+===+====+===+====+===+" << std::endl;
					}
				else if (cnv_Conv == Converter::Exit_Converter)
					std::cout << std::endl << "Quitting this program..." << std::endl;
				else
					std::cerr << "Invalid conversion parameter option!" << std::endl;
			}
		else
			std::cerr << std::endl << "A valid memory address was not provided: [" << t_degrees << "] and: [" << t_result << "]." << std::endl;

		/* A pause is performed once the desired result is calculated and displayed. */
		enter_a_pause("Press the ENTER key to continue...");
		std::cout << std::endl;

		/* Determine the type of conversion to be performed. */
		return *t_result;
	}

//Main function.
int main()
	{
		/* Preliminary working variables. */
		double dbl_degrees {V_ZERO<double>};
		double dbl_result {V_ZERO<double>};
		std::size_t szt_option {V_ZERO<int>};

		/* Anonymous function to convert from Celsius degrees to Fahrenheit. */
		std::function<double(double)> fn_celsius_to_fahrenheit = [&](const double& dbl_num_degrees) -> double
			{return ((V_ONE_POINT_EIGHT<double> * dbl_num_degrees) + V_THIRTY_TWO<double>);};

		/* Anonymous function to convert from Fahrenheit degrees to Celsius. */
		std::function<double(double)> fn_fahrenheit_to_celsius = [&](const double& dbl_num_degrees) -> double
			{return ((dbl_num_degrees - V_THIRTY_TWO<double>) / V_ONE_POINT_EIGHT<double>);};

		/* Anonymous function to convert from Celsius degrees to Kelvin. */
		std::function<double(double)> fn_celsius_to_kelvin = [&](const double& dbl_num_degrees) -> double
			{return (dbl_num_degrees + V_273_15<double>);};

		/* Anonymous function to convert from Kelvin degrees to Celsius. */
		std::function<double(double)> fn_kelvin_to_celsius = [&](const double& dbl_num_degrees) -> double
			{return (dbl_num_degrees - V_273_15<double>);};

		/* Anonymous function to convert from Fahrenheit degrees to Kelvin. */
		std::function<double(double)> fn_fahrenheit_to_kelvin = [&](const double& dbl_num_degrees) -> double
			{return (((dbl_num_degrees - V_THIRTY_TWO<double>) / V_ONE_POINT_EIGHT<double>) + V_273_15<double>);};

		/* Anonymous function to convert from Kelvin degrees to Fahrenheit. */
		std::function<double(double)> fn_kelvin_to_fahrenheit = [&](const double& dbl_num_degrees) -> double
			{return ((dbl_num_degrees - V_273_15<double>) * V_ONE_POINT_EIGHT<double>) + V_THIRTY_TWO<double>;};

		/* Main loop that displays the conversion menu. */
		while (cnv_myConverter != Converter::Exit_Converter)
			{
				/* Main menu header messages. */
				std::cout << "+===+====+===+====+===+====+===+" << std::endl;
				std::cout << "|    Temperature Conversion.   |" << std::endl;
				std::cout << "+===+====+===+====+===+====+===+" << std::endl;
				std::cout << "| [1]. Celsius to Fahrenheit.  |" << std::endl;
				std::cout << "| [2]. Fahrenheit to Celsius.  |" << std::endl;
				std::cout << "| [3]. Celsius to Kelvin.      |" << std::endl;
				std::cout << "| [4]. Kelvin to Celsius.      |" << std::endl;
				std::cout << "| [5]. Fahrenheit to Kelvin.   |" << std::endl;
				std::cout << "| [6]. Kelvin to Fahrenheit.   |" << std::endl;
				std::cout << "| [7]. Quit this program.      |" << std::endl;
				std::cout << "+===+====+===+====+===+====+===+" << std::endl;

				/* Converts an enumerated class to a primitive integer type. */
				try {szt_option = enter_a_value<size_t>("Option: ", &szt_option);}
				catch (const std::exception& e)
				{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

				/* Conversion from 'unsigned long integer' to 'enumerated class' type. */
				cnv_myConverter = static_cast<Converter>(szt_option - V_ONE<size_t>);

				/* Case selection based on the chosen option. */
				switch (cnv_myConverter)
					{
						case Converter::Celsius_to_Fahrenheit:
							/* Capture the value in degrees 'Celsius'. */
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Celsius: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Celsius' to 'Fahrenheit'. */
							dbl_result = getCalculations<double>(Converter::Celsius_to_Fahrenheit, fn_celsius_to_fahrenheit, &dbl_degrees, &dbl_result);
							break;

						case Converter::Fahrenheit_to_Celsius:
							/* Capture the value in degrees 'Fahrenheit'. */
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Fahrenheit: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Fahrenheit' to 'Celsius'. */
							dbl_result = getCalculations<double>(Converter::Fahrenheit_to_Celsius, fn_fahrenheit_to_celsius, &dbl_degrees, &dbl_result);
							break;

						case Converter::Celsius_to_Kelvin:
							/* Capture the value in degrees 'Celsius'. */
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Celsius: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Celsius' to 'Kelvin'. */
							dbl_result = getCalculations<double>(Converter::Celsius_to_Kelvin, fn_celsius_to_kelvin, &dbl_degrees, &dbl_result);
							break;

						case Converter::Kelvin_to_Celsius:
							/* Capture the value in degrees 'Kelvin'. */
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Kelvin: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Kelvin' to 'Celsius'. */
							dbl_result = getCalculations<double>(Converter::Kelvin_to_Celsius, fn_kelvin_to_celsius, &dbl_degrees, &dbl_result);
							break;

						case Converter::Fahrenheit_to_Kelvin:
							/* Capture the value in degrees 'Fahrenheit'*/
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Fahrenheit: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Fahrenheit' to 'Kelvin'.*/
							dbl_result = getCalculations<double>(Converter::Fahrenheit_to_Kelvin, fn_fahrenheit_to_kelvin, &dbl_degrees, &dbl_result);
							break;

						case Converter::Kelvin_to_Fahrenheit:
							/* Capture the value in degrees 'Kelvin'*/
							try {dbl_degrees = enter_a_value<double>("Enter a value in degrees Kelvin: ", &dbl_degrees);}
							catch (const std::exception& e)
							{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

							/* Formula to convert from 'Kelvin' to 'Fahrenheit'.*/
							dbl_result = getCalculations<double>(Converter::Kelvin_to_Fahrenheit, fn_kelvin_to_fahrenheit, &dbl_degrees, &dbl_result);
							break;

						case Converter::Exit_Converter:
							std::cout << std::endl << "Leaving this program..." << std::endl;
							break;

						default:
							std::cout << std::endl << "Invalid option: [" << szt_option << "]. Correct it!" << std::endl << std::endl;
							break;
					}
			}

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
