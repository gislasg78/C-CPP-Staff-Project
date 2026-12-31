/******** Luhn algorithm to validate credit card numbers. ********
 ** Source Code:        CreditCardNumber.cpp			**
 ** Author:             Gustavo Islas Gálvez.                   **
 ** Creation Date:      Thursday, December 31, 2026.		**
 ** Purpose:		The Luhn algorithm or Luhn formula,	**
 **			also known as "modulo 10 algorithm",	**
 **			is a checksum formula, used to validate **
 **			a variety of identification numbers;	**
 **			such as credit card numbers,		**
 **			IMEI numbers, etc.			**
 **								**
 **			His idea became the basis for one of	**
 **			the most important algorithms of our	**
 **			era, the hash/hash function as we know	**
 **			it today.				**
 **			+---|----+---|----+---|----+---|----+	**
 **			Luhn Algorithm.				**
 **				1. Double every second digit	**
 **				   from right to left.		**
 **					If doubled number is	**
 **					two digits, split them.	**
 **				2. Add all single digits	**
 **					from step one.		**
 **				3. All all odd numbered digits	**
 **					from right to left.	**
 **				4. Sum results from steps	**
 **					two & three.		**
 **				5. If step four is divisible	**
 **					by ten, # is valid.	**
 **			+===|====+===|====+===|====+===|====+	**
 **			Valid test values:			**
 **				1234 4321 1234 4321		**
 **				1234 1234 4321 4321		**
 **				4321 1234 4321 1234		**
 **                             1234 4321 4321 1234		**
 **				123  443  212  231  223		**
 **			+---|----+---|----+---|----+---|----+	**
 **			VISA.					**
 **				4507 9900 0000 4905		**
 **			 	123 	12-2026			**
 **			American Express (AMEX).		**
 **				3766 341249 71005		**
 **				1234 	12-2026			**
 **			Mastercard.				**
 **				5323 6222 7777 7785		**
 **				123	12-2026			**
*****************************************************************/
/* C++ Standard Libraries. */
#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>

/* Work Symbolic Constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{static_cast<T>('\n')};
template <typename T>
constexpr T V_CHAR_DIGIT_ZERO	{static_cast<T>('\x30')};

/* C++ Standard Symbolic Constants. */
template <typename T>
constexpr T V_ONE		{static_cast<T>(1)};
template <typename T>
constexpr T V_TEN		{static_cast<T>(10)};
template <typename T>
constexpr T V_TWO		{static_cast<T>(2)};
template <typename T>
constexpr T V_ZERO		{static_cast<T>(0)};

/* Credit Card Structure. */
template <typename T>
struct CreditCardInfo
	{
		/* It is verified that the 'template' type provided is an integer. */
		static_assert(std::is_integral<T>::value, "'CreditCardInfo' type 'T' struct requires an integer type!");

		/* Preliminary working character string variable. */
		std::string str_CreditCardNumber {};

		/* Initial declaration of work variables. */
		T counting_items {V_ZERO<T>}, counting_pos_items {V_ZERO<T>};
		T counting_odds {V_ZERO<T>}, counting_pos_odds {V_ZERO<T>};
		T counting_pairs {V_ZERO<T>}, counting_pos_pairs {V_ZERO<T>};

		/* Special work variables. */
		T sumOfEvens {V_ZERO<T>};
		T sumOfOdds {V_ZERO<T>};
		T sumTotal {V_ZERO<T>};
	};

/* Definition of function prototypes. */
void enter_a_pause(const std::string& str_Message);				//Pause after sending a message.
template <typename T>
const T& enter_a_value(const std::string& str_Message, T *const &ptr_value);	//Obtain an input value that is as well-validated as possible.
template <typename T>
T getADigit(const T& digit_number);						//Obtain a single digit if the value obtained is greater than 4.
template <typename T>
T sumOfDigits(struct CreditCardInfo<T>& credit_card_info);			//Add the digits of even and odd positions on the credit card.
template <typename T>
void viewCreditCardInfo(const struct CreditCardInfo<T>& credit_card_info);	//View all information regarding the credit card number.

/*****************************************************************
 ** Function:		int main().				**
 ** Explanation:	Luhn's algorithm detects any		**
 **			single-digit error, as well as almost	**
 **			all transpositions of adjacent digits.	**
 **			However, it cannot detect the		**
 **			transposition of the two-digit sequence	**
 **			09 to 90 (or vice versa).		**
 **			In that sense, it will detect seven of	**
 **			the 10 possible individual errors	**
 **			(it will not detect 22 ↔ 55, 33 ↔ 66	**
 **			or 44 ↔ 77).				**
 ** Input Parms:	None.					**
 ** Output Parms:	None.					**
 ** Result:		Because the algorithm operates on	**
 **			digits, from right to left, and zero	**
 **			digits affect the result only if they	**
 **			cause a change in one position, a string**
 **			of numbers padded with zeros at the	**
 **			beginning does not affect the		**
 **			calculation.				**
 **			Therefore, systems that pad a specific	**
 **			number of digits by converting from 1234**
 **			to 0.001.234 (for example), can perform	**
 **			Luhn validation before or after padding	**
 **			and achieve the same result.		**
 ****************************************************************/
int main()
	{
		/* Initial declaration of work variables. */
		std::size_t szt_result {V_ZERO<size_t>};
		struct CreditCardInfo<std::size_t> credit_card_info {};

		/* Welcome messages. */
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;
		std::cout << "+  Credit Cards Luhn Algorithm.   +" << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;

		/* Get the character string with the credit card number. */
		try {credit_card_info.str_CreditCardNumber = enter_a_value<std::string>("Enter a valid credit card number  # : ", &credit_card_info.str_CreditCardNumber);}
		catch (const std::exception& e)
		{std::cerr << std::endl << "Exception occurred: [" << e.what() << "]." << std::endl;}

		/* Pause after validating a message. */
		enter_a_pause("Press the ENTER key to continue...");

		/* Validate that it is not an empty string. */
		if (credit_card_info.str_CreditCardNumber.empty())
			std::cerr << std::endl << "Enter a credit card number that has values!" << std::endl;
		else
			{
				/* Call to function that adds the digits of even and odd positions of the credit card. */
				szt_result = sumOfDigits<std::size_t>(credit_card_info);

				/* View all information regarding the credit card number. */
				viewCreditCardInfo<std::size_t>(credit_card_info);

				/* Result of the validation of the entered card number. */
				std::cout << std::endl << "Results." << std::endl;
				std::cout << "Credit Card Number validated      # : [" << credit_card_info.str_CreditCardNumber << "] = ";

				/* If the remainder of dividing by ten the sum of digits of even and odd positions is zero, the card number is valid. */
				if (szt_result % V_TEN<size_t>)
					std::cout << "[is not valid]." << std::endl;
				else
					std::cout << "[is valid]." << std::endl;

				/* Pause after validating a message. */
				enter_a_pause("Press the ENTER key to continue...");
			}

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}

/* Function that pauses execution until a key is pressed to continue. */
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
				/* Function that returns a 'boolean' value to determine if the string of characters is purely numeric. */
				std::function<bool(const std::string&)> IsNumeric = [](const std::string& str_value) -> bool
					{
						return (str_value.empty()) ? false :
							std::all_of(str_value.begin(), str_value.end(), [](const unsigned char& c)
							{return std::isdigit(c);});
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
								std::cerr << "The credit card number\x3a\x20\x5b" << str_value << "\x5d must be exclusively numeric!" << std::endl;
								throw std::invalid_argument("There are an invalid and incorrect credit card number!");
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

/*****************************************************************
 ** Function:		template <typename T>			**
 **				T getADigit			**
 **				(const T& digit_number);	**
 ** Explanation:	Check Digit Calculation.		**
 **								**
 **			The above implementation checked the	**
 **			validity of an entry with a check digit.**
 **			The calculation of said digit requires	**
 **			a small adaptation of the above:	**
 **								**
 **			Change even/odd multiplication.		**
 **			If (sum mod 10) == 0, then the check	**
 **			digit is 0.				**
 **			Otherwise, the check digit is equal to	**
 **			(10 - (sum mod 10)).			**
 **								**
 ** Input Parms:	const T& digit_number.			**
 ** Output Parms:	None.					**
 **								**
 ** Result:		If the position is odd or even,		**
 **			respectively, only the digits are added	**
 **			as they are, or they are doubled and a	**
 **			single figure is extracted.		**
 ****************************************************************/
template <typename T>
T getADigit(const T& digit_number)
	{
		/* It is verified that the 'template' type provided is an integer. */
		static_assert(std::is_integral<T>::value, "'getADigit' type 'T' function requires an integer type!");

		/* Return the correctly extracted digit as the result. */
		return (digit_number % V_TEN<T> + (digit_number / V_TEN<T> % V_TEN<T>));
	}

/*****************************************************************
 ** Function:		template <typename T>			**
 **				T sumOfDigits			**
 **				(struct CreditCardInfo<T>&	**
 **					credit_card_info).	**
 ** Explanation:	The formula checks a number against its	**
 **			included check digit, which is usually	**
 **			added to a partial account number to	**
 **			generate the full account number.	**
 **			This account number must pass the	**
 **			following test:				**
 **								**
 **			Starting from the included check digit,	**
 **			which is to the right of the entire	**
 **			number, go from right to left doubling	**
 **			every second digit.			**
 **								**
 **			Add the digits of the result:		**
 **				(example: 10 = 1 + 0 = 1,	**
 **					14 = 1 + 4 = 5)		**
 **			together with the unduplicated digits	**
 **			of the original number.			**
 **								**
 **			If the total modulo 10 is equal to 0	**
 **			(if the total ends in zero), then	**
 **			the number is valid according to the	**
 **			Luhn formula, otherwise it is invalid.	**
 **								**
 ** Input Parms:	struct CreditCardInfo<T>&		**
 **				credit_card_info.		**
 ** Output Parms:	struct CreditCardInfo<T>&		**
 **				credit_card_info.		**
 ** Result:		The bank card number is the number found**
 **			on payment cards, credit cards, debit	**
 **			cards, prepaid cards, gift cards and	**
 **			other similar cards (stored value cards	**
 **			and other Similar cards Some card	**
 **			issuers refer to the card number with	**
 **			the primary account number or PAN	**
 **			(primary account number).		**
 **								**
 **			They have certain levels of internal	**
 **			structure and share a common numbering	**
 **			scheme.					**
 **								**
 **			Bank card numbers are assigned		**
 **			accordingly with ISO/IEC 7812 standard.	**
 ****************************************************************/
template <typename T>
T sumOfDigits(struct CreditCardInfo<T>& credit_card_info)
	{
		/* It is verified that the 'template' type provided is an integer. */
		static_assert(std::is_integral<T>::value, "'sumOfDigits' type 'T' function requires an integer type!");

		/* Preliminary declarations of variables. */
		T Current_Digit {V_ZERO<T>};

		/* Initial declaration of work variables. */
		credit_card_info.counting_items = V_ZERO<T>; credit_card_info.counting_pos_items = V_ZERO<T>;
		credit_card_info.counting_odds = V_ZERO<T>; credit_card_info.counting_pos_odds = V_ZERO<T>;
		credit_card_info.counting_pairs = V_ZERO<T>; credit_card_info.counting_pos_pairs = V_ZERO<T>;

		/* Special work variables. */
		credit_card_info.sumOfEvens = V_ZERO<T>;
		credit_card_info.sumOfOdds = V_ZERO<T>;
		credit_card_info.sumTotal = V_ZERO<T>;

		/* Array character string of type number. */
		const std::string str_TypeOfNumber[] = {"Pair", "Odd"};

		/* Welcome messages. */
		std::cout << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;
		std::cout << "+  Card Digit-by-digit Analysis.  +" << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;

		/* Cycle to go through each digit of the credit or debit card number from right to left. */
		for (T ind {V_ONE<T>}, idx = credit_card_info.str_CreditCardNumber.size() - V_ONE<T>; ind <= credit_card_info.str_CreditCardNumber.size() && idx >= V_ZERO<T>; ++ind, --idx)
			{
				/* Digit-by-digit accounting messages. */
				credit_card_info.counting_items++; credit_card_info.counting_pos_items++;
				Current_Digit = T(static_cast<T>(credit_card_info.str_CreditCardNumber[idx]) - V_CHAR_DIGIT_ZERO<T>);

				/* Interspersed analysis-control messages. */
				std::cout << "\x23\x20\x5b" << ind << "\x5d\t\x7b" << str_TypeOfNumber[ind & V_ONE<T>] << "\x7d\t\x28" << Current_Digit << "\x29\t\x7b"<< str_TypeOfNumber[Current_Digit % V_TWO<T>] << "\x7d\t\x5b" << idx + V_ONE<T> << "\x5d\x2e" << std::endl;

				/* Even and odd validation point. */
				if (ind % V_TWO<T>)
					{
						credit_card_info.counting_pos_odds++;
						credit_card_info.sumOfOdds += Current_Digit;
					}
				else
					{
						credit_card_info.counting_pos_pairs++;
						credit_card_info.sumOfEvens += getADigit(Current_Digit * V_TWO<T>);
					}

				/* Count 'even' and 'odd' digits within the credit card number with a bitwise logical operation. */
				if (Current_Digit & V_ONE<T>) credit_card_info.counting_odds++; else credit_card_info.counting_pairs++;
			}

		/* Step-by-step validation statistics performed. */
		std::cout << '\x5b' << credit_card_info.counting_pos_items << '\x5d' << '\x20' << "Generated output results." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		/* Result of the validation of the entered card number. */
		credit_card_info.sumTotal = credit_card_info.sumOfOdds + credit_card_info.sumOfEvens;

		/* Return the summed number of both odd and even digits. */
		return credit_card_info.sumTotal;
	}

/*****************************************************************
 ** Function:		template <typename T>			**
 **				viewCreditCardInfo		**
 **				(const struct CreditCardInfo<T>	**
 **				&credit_card_info).		**
 ** Explanation:	The purpose of this function is		**
 **			to display the full information		**
 **			structure of the previously analyzed	**
 **			credit card number, presenting it	**
 **			on screen in an orderly, organized,	**
 **			and visually appealing manner.		**
 ** Input Parms:	const struct CreditCardInfo<T>&		**
 **				credit_card_info.		**
 ** Output Parms:	None.					**
 ** Result:		This function displays all calculated	**
 **			output results on the screen		**
 **			to determine whether or not		**
 **			a credit card number is valid according	**
 **			to the Luhn algorithm.			**
 ****************************************************************/
template <typename T>
void viewCreditCardInfo(const struct CreditCardInfo<T>& credit_card_info)
	{
		/* It is verified that the 'template' type provided is an integer. */
		static_assert(std::is_integral<T>::value, "'viewCreditCardInfo' type 'T' function requires an integer type!");

		/* Output messages with detailed results. */
		std::cout << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;
		std::cout << "+ Validation Card Luhn Algorithm. +" << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;
		std::cout << "| > Credit Card Number: [" << credit_card_info.str_CreditCardNumber << "]." << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "+   Basic Content's Card Number.  +" << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "| + Items:\t[" << credit_card_info.counting_pos_items << "]\t(" << credit_card_info.counting_items << ")." << std::endl;
		std::cout << "| + Odds:\t[" << credit_card_info.counting_pos_odds << "]\t(" << credit_card_info.counting_odds << ")." << std::endl;
		std::cout << "| + Pairs:\t[" << credit_card_info.counting_pos_pairs << "]\t(" << credit_card_info.counting_pairs << ")." << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "+   Chain's General Information.  +" << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "| * Length:\t[" << credit_card_info.str_CreditCardNumber.length() << "]." << std::endl;
		std::cout << "| * Size:\t[" << credit_card_info.str_CreditCardNumber.size() << "]." << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "+ Digits sum by relative position.+" << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "| - Evens:\t[" << credit_card_info.sumOfEvens << "]." << std::endl;
		std::cout << "| - Odds:\t[" << credit_card_info.sumOfOdds << "]." << std::endl;
		std::cout << "+---|----+----|----+----|----+----|" << std::endl;
		std::cout << "| > Total:\t[" << credit_card_info.sumTotal << "]." << std::endl;
		std::cout << "+===|====+====|====+====|====+====|" << std::endl;
		enter_a_pause("Press the ENTER key to continue...");
	}
