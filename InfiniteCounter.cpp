/* The purpose of this program is to create a class that returns
   the next element in a given range created by the user. */

/* Standard Work Libraries. */
#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>

/* Alphanumeric Work Constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{T('\n')};

/* Symbolic Work Constants. */
template <typename T>
constexpr T V_ONE		{T(1)};
template <typename T>
constexpr T V_ZERO		{T(0)};

/* Forward function prototypes. */
template <typename T>
class InfiniteCounter;

/* Example class of an infinite counter. */
template <typename T>
class InfiniteCounter
	{
		static_assert(std::is_arithmetic_v<T>, "InfiniteCounter type 'T' requires an arithmetic type!");

		private:
			T start {V_ZERO<T>};
			T step {V_ONE<T>};
			T stop {V_ONE<T>};
			T value {start};

			friend std::istream& operator>> (std::istream& in, InfiniteCounter<T> &infinite_counter)
				{infinite_counter.capture(); return in;}
			friend std::ostream& operator<< (std::ostream& out, const InfiniteCounter<T> &infinite_counter)
				{infinite_counter.print(); return out;}

		protected:
			static std::size_t counter;

		public:
			using value_type = T;

			InfiniteCounter() : start(V_ZERO<T>), step(V_ONE<T>), stop(V_ONE<T>), value(V_ZERO<T>)
				{this->counter++; this->capture();}
			InfiniteCounter(const T& _start, const T& _step, const T& _stop) : start(_start), step(_step), stop(_stop), value(_start)
				{(*this).counter++;}
			InfiniteCounter(const InfiniteCounter<T>& infinite_counter) : start(infinite_counter.start), step(infinite_counter.step), stop(infinite_counter.stop), value(infinite_counter.value)
				{this->counter++;}
			InfiniteCounter(InfiniteCounter<T>&& infinite_counter) : start(infinite_counter.start), step(infinite_counter.step), stop(infinite_counter.stop), value(infinite_counter.value)
				{(*this).counter++; infinite_counter.reset();}

			InfiniteCounter<T>& operator=(const InfiniteCounter<T>& infinite_counter)
				{
					if (this != &infinite_counter)
						this->copy(infinite_counter);

					return *this;
				}
			InfiniteCounter<T>& operator=(InfiniteCounter<T>&& infinite_counter)
				{
					if (this != &infinite_counter)
						{
							this->copy(infinite_counter);
							infinite_counter.reset();
						}

					return *this;
				}

			T operator()()
				{
					T _value {this->value};

					if ((this->value >= this->start && this->value <= this->stop) ||
					    (this->value >= this->stop && this->value <= this->start))
						this->value += this->step;
					else
						{
							_value = this->value = this->start;
							this->value += this->step;
						}

					return _value;
				}

			 T operator[](const std::size_t &index) const
				{
					std::size_t max_index = size_t(this->step) ? static_cast<size_t>((this->stop - this->start) / this->step) + V_ONE<size_t> : V_ONE<size_t>;
					std::size_t current_index = index % max_index;

					return static_cast<T>(static_cast<size_t>((*this).start) + current_index * static_cast<size_t>(this->step));
				}

			operator T()	const	{return this->value;}

			void capture()
				{
					std::cout << std::endl;
					std::cout << "Generator of infinite number series." << std::endl;

					std::cout << "Starting value of the series: ";
					(*this).start = InfiniteCounter<T>::enter_a_value(&this->start);

					std::cout << "Interval between each element: ";
					(*this).step = InfiniteCounter<T>::enter_a_value(&this->step);

					std::cout << "Stopping point value: ";
					(*this).stop = InfiniteCounter<T>::enter_a_value(&this->stop);

					this->value = this->start;
				}

			void copy(const InfiniteCounter<T>& infinite_counter)
				{
					if (this != &infinite_counter)
						{
							this->start = infinite_counter.start;
							this->step = infinite_counter.step;
							this->stop = infinite_counter.stop;
							this->value = infinite_counter.value;
						}
				}

			static void enter_a_pause(const std::string& str_Message)
				{
					std::cout << str_Message;
					std::cin.clear();
					std::cin.get();
					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);
				}

			static const T& enter_a_value(T *const &ptr_value)
				{
					static T t_storage {};

					if (ptr_value)
						{
							std::string str_value {std::string()};

							if (std::getline(std::cin >> std::ws, str_value))
								{
									str_value.erase(std::remove_if(str_value.begin(), str_value.end(), [](const unsigned char& c){return std::isspace(c);}), str_value.end());
									std::stringstream(str_value) >> *ptr_value;

									std::cout << "+ Value entered:\t[" << *ptr_value << "]. OK!" << std::endl;
								}
							else
								{
									std::cin.clear();
									std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);
								}
						}
					else
						std::cerr << std::endl << "A valid memory address was not provided!" << std::endl;

					return (ptr_value) ? *ptr_value : t_storage;
				}

			const std::size_t& getCounter()	const	{return (*this).counter;}

			const T& getStart()		const	{return this->start;}
			T& getStart()				{return (*this).start;}

			const T& getStep()		const	{return this->step;}
			T& getStep()				{return (*this).step;}

			const T& getStop()		const	{return this->stop;}
			T& getStop()				{return (*this).stop;}

			const T& getValue()		const	{return (*this).value;}

			void move(InfiniteCounter<T>&& infinite_counter)
				{
					if (this != &infinite_counter)
						{
							(*this).copy(infinite_counter);
							infinite_counter.reset();
						}
				}

			void print() const
				{
					std::cout << std::endl << "Current values ​​of the 'InfiniteCounter' class." << std::endl;
					std::cout << "* Counter:\t(" << (*this).counter << ")." << std::endl;
					std::cout << "+ Start:\t{" << this->start << "}." << std::endl;
					std::cout << "+ Step:\t\t{" << this->step << "}." << std::endl;
					std::cout << "+ Stop:\t\t{" << this->stop << "}." << std::endl;
					std::cout << "* Value:\t[" << (*this).value << "]." << std::endl << std::endl;
				}

			void reset()
				{
					this->start = this->value = V_ZERO<T>;
					this->step = this->stop = V_ONE<T>;
				}

			void setStart(const T& _start = V_ZERO<T>)	{this->start = this->value = _start;}
			void setStep(const T& _step = V_ONE<T>)		{this->step = _step;}
			void setStop(const T& _stop = V_ZERO<T>)	{this->stop = _stop;}

			void setValues(const T& _start = V_ZERO<T>, const T& _step = V_ONE<T>, const T& _stop = V_ZERO<T>)
				{
					this->start = _start;
					this->step = _step;
					this->stop = _stop;
					this->value = _start;
				}

			void validate() const
				{
					if (step == T{})
						throw std::invalid_argument("Step cannot be zero.");

					if (start < stop && step < T{})
						throw std::invalid_argument("Invalid ascending step.");

					if (start > stop && step > T{})
						throw std::invalid_argument("Invalid descending step.");
				}

			~InfiniteCounter()				{this->counter--;}
	};

/* Initialize counter of created class instances. */
template <typename T>
std::size_t InfiniteCounter<T>::counter = V_ZERO<T>;

//Main function.
int main()
	{
		/* Preliminary working variables. */
		int start {V_ZERO<int>}, step {V_ZERO<int>}, stop {V_ZERO<int>};
		std::size_t counter {V_ZERO<size_t>}, nums {V_ZERO<size_t>};

		/* Generate a range of infinite series of numbers. */
		std::cout << "Generator a range of infinite series of numbers." << std::endl;
		std::cout << "Number of elements: ";
		nums = InfiniteCounter<size_t>::enter_a_value(&nums);

		std::cout << "+ Start value: ";
		start = InfiniteCounter<int>::enter_a_value(&start);

		std::cout << "+ Step  value: ";
		step = InfiniteCounter<int>::enter_a_value(&step);

		std::cout << "+ Stop  value: ";
		stop = InfiniteCounter<int>::enter_a_value(&stop);

		/* Create a class with the overloaded 'int' operator to generate series of numbers. */
		InfiniteCounter<int> my_counter {InfiniteCounter<int>(start, step, stop)};
		my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* The latest updated values ​​are printed. */
		std::cout << my_counter;
		my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* The numbers within the specified range are generated one by one. */
		counter = V_ZERO<size_t>;
		std::cout << std::endl << "List of sequential numbers generated within a range." << std::endl;
		for (std::size_t idx {V_ZERO<size_t>}; idx < nums; idx++)
			std::cout << "#: [" << counter++ << "]\t=\t[" << my_counter() << "]." << std::endl;
		std::cout << "[" << counter << "] Output results generated." << std::endl;
		InfiniteCounter<int>::enter_a_pause("Press the ENTER key to continue...");

		/* The latest updated values ​​are printed. */
		my_counter.print();
		my_counter.enter_a_pause("Press the ENTER key to continue...");

		std::cout << std::endl << "* Last Value:\t{" << static_cast<int>(my_counter) << "}." << std::endl;
		my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* New values ​​are set for the object being treated. */
		InfiniteCounter<int> _my_counter {my_counter};
		_my_counter = my_counter;
		_my_counter.copy(my_counter);

		_my_counter.print();
		_my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* The latest updated values ​​are printed. */
		std::cout << std::endl << "Modification of the values ​​of the new object 'InfiniteCounter'." << std::endl;
		_my_counter.getStart() = my_counter.getStop();
		_my_counter.getStep() = -my_counter.getStep();
		_my_counter.getStop() = my_counter.getStart();

		std::cout << _my_counter;
		_my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* Numbers within the specified range are queried one by one by their index. */
		counter = V_ZERO<size_t>;
		std::cout << std::endl << "List of sequential numbers calculated within a range." << std::endl;
		for (std::size_t idx {V_ZERO<size_t>}; idx < nums; idx++)
			std::cout << "#: [" << counter++ << "]\t=\t[" << _my_counter[idx] << "]." << std::endl;
		std::cout << "[" << counter << "] Output results generated." << std::endl;
		InfiniteCounter<int>::enter_a_pause("Press the ENTER key to continue...");

		/* The latest updated values ​​are printed. */
		_my_counter.print();
		_my_counter.enter_a_pause("Press the ENTER key to continue...");

		std::cout << std::endl << "* Last Value:\t{" << static_cast<int>(_my_counter) << "}." << std::endl;
		_my_counter.enter_a_pause("Press the ENTER key to continue...");

		/* Notices of termination of this program. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		_my_counter.enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
