/* The primary purpose of this program is to invoke a variadic function
   that is compile-time variadic template to accept any
   number of arguments—each potentially of a different type—and
   to automatically select the most appropriate type for its return value. */

/* Standard Work Libraries.  */
#include <cstdint>
#include <iostream>

/* Defined symbolic constant macros. */
#define	V_ONE		1
#define	V_TWO		2
#define	V_THREE		3
#define	V_FOUR		4
#define	V_FIVE		5
#define	V_SIX		6

/* Symbolic Work Constants. */
template <typename T>
inline constexpr T V_ZERO	{static_cast<T>(0)};

/* A function that calculates, by means of a formula, the sum of the values ​​of the arguments passed to it. */
template <typename T>
requires std::integral<T>
static constexpr auto auto_sum(T x) noexcept
	{
		return (x * (x + V_ONE)) / V_TWO;
	}

/* Variadic template that returns an 'average' of a given number of arguments... */
template <typename... Arguments>
requires (sizeof...(Arguments) > V_ZERO<std::size_t>) &&
((std::integral<Arguments> || std::floating_point<Arguments>) && ...)
constexpr auto average(Arguments... arguments) noexcept
	{
		/* Validation of automatic data type inference. */
		using CommonType = std::common_type_t<Arguments...>;
		using ResultType = std::conditional_t<std::floating_point<CommonType>, CommonType, double>;

		/* Check the number of arguments provided to avoid division by zero. */
		if constexpr(sizeof...(arguments) == V_ZERO<std::size_t>)
			return V_ZERO<ResultType>;
		else
			return (static_cast<ResultType>(arguments) + ...) / ResultType(sizeof...(arguments));
	}

/* Definition of a concept for restricting the return type of data types in C++. */
template <typename T> concept Arithmetic = std::integral<T> || std::floating_point<T>;

/* A function responsible for 'counting' the number of arguments passed at compile time. */
template <Arithmetic... Arguments>
requires (sizeof...(Arguments) > V_ZERO<std::size_t>)
constexpr std::size_t count(Arguments... arguments) noexcept
	{
		if constexpr(sizeof...(arguments) == V_ZERO<std::size_t>)
			return V_ZERO<std::size_t>;
		else
			return size_t(sizeof...(arguments));
	}

/* A function that serves as a 'base' or 'exit' case to determine the 'maximum' value from a series of arguments. */
template <Arithmetic T, Arithmetic U>
constexpr auto maximum(T x, U y)
	{
		/* Validation of automatic data type inference. */
		using CommonType = std::common_type_t<T, U>;
		using ResultType = std::conditional_t<std::floating_point<CommonType>, CommonType, double>;

		return (static_cast<ResultType>(x) > static_cast<ResultType>(y)) ? static_cast<ResultType>(x) : static_cast<ResultType>(y);
	}

/* Variadic template that returns a 'maximum' of a given number of arguments... */
template <Arithmetic T, Arithmetic U, Arithmetic... Arguments>
constexpr auto maximum(T x, U y, Arguments... arguments) noexcept
	{
		return maximum(x, maximum(y, arguments...));
	}

/* A function that serves as a 'base' or 'exit' case to determine the 'minimum' value from a series of arguments. */
template <Arithmetic T, Arithmetic U>
constexpr auto minimum(T x, U y)
	{
		/* Validation of automatic data type inference. */
		using CommonType = std::common_type_t<T, U>;
		using ResultType = std::conditional_t<std::floating_point<CommonType>, CommonType, double>;

		return (static_cast<ResultType>(x) < static_cast<ResultType>(y)) ? static_cast<ResultType>(x) : static_cast<ResultType>(y);
	}

/* Variadic template that returns a 'minimum' of a given number of arguments... */
template <Arithmetic T, Arithmetic U, Arithmetic... Arguments>
constexpr auto minimum(T x, U y, Arguments... arguments) noexcept
	{
		return minimum(x, minimum(y, arguments...));
	}

/* Variadic template that returns a 'product' of a given number of arguments... */
template <Arithmetic... Arguments>
requires (sizeof...(Arguments) > V_ZERO<std::size_t>)
constexpr auto product(Arguments... arguments) noexcept
	{
		/* Validation of automatic data type inference. */
		using CommonType = std::common_type_t<Arguments...>;
		using ResultType = std::conditional_t<std::floating_point<CommonType>, CommonType, double>;

		/* Check the number of arguments provided to avoid absence of critical values. */
		if constexpr(sizeof...(arguments) == V_ZERO<std::size_t>)
			return V_ZERO<ResultType>;
		else
			return (static_cast<ResultType>(arguments) * ...);
	}

/* Variadic template that returns a 'summatory' of a given number of arguments... */
template <Arithmetic... Arguments>
requires (sizeof...(Arguments) > V_ZERO<std::size_t>)
constexpr auto summatory(Arguments... arguments) noexcept
	{
		/* Validation of automatic data type inference. */
		using CommonType = std::common_type_t<Arguments...>;
		using ResultType = std::conditional_t<std::floating_point<CommonType>, CommonType, double>;

		/* Check the number of arguments provided to avoid absence of critical values. */
		if constexpr(sizeof...(arguments) == V_ZERO<std::size_t>)
			return V_ZERO<ResultType>;
		else
			return (static_cast<ResultType>(arguments) + ...);
	}

//Main function.
int main()
	{
		/* Preliminary Working Variables. */
		int a {V_ONE};
		int8_t b {V_TWO};
		int16_t c {V_THREE};
		int32_t d {V_FOUR};
		int64_t e {V_FIVE};
		uint32_t f {V_SIX};

		/* Validate that the type is of type 'double'. */
		static_assert(std::same_as<decltype(average(a, b, c)), double>);

		/* Declaration of common automatic variables. */
		auto learnerAuto_Sum = auto_sum(f);
		auto learnerAverage = average(a, b, c, d, e, f);
		auto learnerCount = count(a, b, c, d, e, f);
		auto learnerMaximum = maximum(a, b, c, d, e, f);
		auto learnerMinimum = minimum(a, b, c, d, e, f);
		auto learnerProduct = product(a, b, c, d, e, f);
		auto learnerSummatory = summatory(a, b, c, d, e, f);

		/* Initial header message. */
		std::cout << "Calculate the \'average\', \'count\' & \'sum\' of variadic values." << std::endl;

		/* Output result generated. */
		std::cout << std::endl << "Output result values." << std::endl;
		std::cout << "+ 'a':\t\t(" << a << ")." << std::endl;
		std::cout << "+ 'b':\t\t(" << +b << ")." << std::endl;
		std::cout << "+ 'c':\t\t(" << c << ")." << std::endl;
		std::cout << "+ 'd':\t\t(" << d << ")." << std::endl;
		std::cout << "+ 'e':\t\t(" << e << ")." << std::endl;
		std::cout << "+ 'f':\t\t(" << f << ")." << std::endl;

		/* Result messages. */
		std::cout << std::endl << "Results." << std::endl;
		std::cout << "> AutoSum:\t[" << learnerAuto_Sum << "]." << std::endl;
		std::cout << "+ Average:\t[" << learnerAverage << "]." << std::endl;
		std::cout << "> Count:\t[" << learnerCount << "]." << std::endl;
		std::cout << "- Maximum:\t[" << learnerMaximum << "]." << std::endl;
		std::cout << "- Minimum:\t[" << learnerMinimum << "]." << std::endl;
		std::cout << "* Product:\t[" << learnerProduct << "]." << std::endl;
		std::cout << "* Summatory:\t[" << learnerSummatory << "]." << std::endl;

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;

		return EXIT_SUCCESS;
	}
