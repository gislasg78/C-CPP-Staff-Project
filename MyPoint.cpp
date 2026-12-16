/* This program creates a parent or base class called 'Point2D'
   and exemplifies different features of Object Oriented Programming in C++. */

/* Common work libraries. */
#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>

/* Character constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{T('\n')};
template <typename T>
constexpr T TABULATOR		{T('\t')};

/* Symbolic work constants. */
template <typename T>
constexpr T V_ONE		{T(1)};
template <typename T>
constexpr T V_ZERO		{T(0)};

/* Forward declaration of the 'Point2D' base class prototype. */
template <typename T>
class Point2D;
/* Forward declaration of the 'Point3D' derived class prototype. */
template <typename T>
class Point3D;
/* Function that displays a base class 'Point2D' and its derived class 'Point3D'. */
template <typename T>
void displayResults (const Point2D<T> *const &point2D);

/* Base or parent class of the 'Point2D' type. */
template <typename T>
class Point2D
	{
		static_assert(std::is_arithmetic<T>::value, "Point2D type 'T' requires an arithmetic type!");

		private:
			const int id {V_ZERO<int>};
			T x {V_ZERO<T>}, y {V_ZERO<T>};

			friend std::istream &operator>> (std::istream& in, Point2D<T> &point2D)
				{point2D.capture(); return in;}
			friend std::ostream& operator<< (std::ostream &out, const Point2D<T>& point2D)
				{point2D.print(); return out;}

		protected:
			static std::size_t counter;

		public:
			Point2D() : id(V_ZERO<int>), x(V_ZERO<T>), y(V_ZERO<T>)
				{this->counter++; this->capture();}
			Point2D(const int &_id) : id(_id), x(V_ZERO<T>), y(V_ZERO<T>)
				{(*this).counter++;}
			Point2D(const T &_x, const T &_y) : id(V_ZERO<int>), x(_x), y(_y)
				{(*this).counter++;}
			Point2D(const int &_id, const T &_x, const T &_y) : id(_id), x(_x), y(_y)
				{this->counter++;}

			Point2D(const Point2D<T>& point2D) : id(point2D.id), x(point2D.x), y(point2D.y)
				{this->counter++;}
			Point2D(Point2D<T>&& point2D) : id(point2D.id), x(point2D.x), y(point2D.y)
				{(*this).counter++; point2D.reset();}

			Point2D<T>& operator=(const T& value)
				{(*this).x = (*this).y = value; return *this;}
			Point2D<T>& operator=(const Point2D<T> &point2D)
				{
					if (this != &point2D)
						this->copy(point2D);

					return *this;
				}
			Point2D<T>& operator=(Point2D<T> &&point2D)
				{
					if (this != &point2D)
						{
							(*this).copy(point2D);
							point2D.reset();
						}

					return *this;
				}

			Point2D<T>& operator()()
				{
					std::cout << "Show the current values ​​of a 'Point2D' object." << std::endl;
					this->see(); this->view(); this->watch(); return *this;
				}

			const T operator[](const T& index) const
				{
					return (index) ? (*this).y : (*this).x;
				}

			Point2D<T> operator+() const
				{return *this;}
			Point2D<T> operator+(const Point2D<T>& point2D) const
				{return Point2D<T>((*this).x + point2D.x, (*this).y + point2D.y);}
			Point2D<T> operator+(const T& value) const
				{return Point2D<T>(this->x + value, this->y + value);}
			Point2D<T>& operator+=(const Point2D<T>& point2D)
				{this->x += point2D.x; this->y += point2D.y; return *this;}
			Point2D<T>& operator+=(const T& value)
				{(*this).x += value; (*this).y += value; return *this;}

			Point2D<T>& operator++()	{++this->x; ++this->y; return *this;}
			Point2D<T> operator++(int)	{const Point2D<T> point2D {*this}; (*this).x++; (*this).y++; return point2D;}
			Point2D<T>& operator--()	{--(*this).x; --(*this).y; return *this;}
			Point2D<T> operator--(int)	{const Point2D<T> point2D {*this}; this->x--; this->y--; return point2D;}

			Point2D<T> operator-() const
				{return Point2D<T>(-this->x, -this->y);}
			Point2D<T> operator-(const Point2D<T>& point2D) const
				{return Point2D<T>((*this).x - point2D.x, (*this).y - point2D.y);}
			Point2D<T> operator-(const T& value) const
				{return Point2D<T>(this->x - value, this->y - value);}
			Point2D<T>& operator-=(const Point2D<T>& point2D)
				{(*this).x -= point2D.x; (*this).y -= point2D.y; return *this;}
			Point2D<T>& operator-=(const T& value)
				{this->x -= value; this->y -= value; return *this;}

			Point2D<T> operator*(const Point2D<T>& point2D) const
				{return Point2D<T>((*this).x * point2D.x, (*this).y * point2D.y);}
			Point2D<T> operator*(const T& value) const
				{return Point2D<T>(this->x * value, this->y * value);}
			Point2D<T>& operator*=(const Point2D<T>& point2D)
				{this->x *= point2D.x; this->y *= point2D.y; return *this;}
			Point2D<T>& operator*=(const T& value)
				{(*this).x *= value; (*this).y *= value; return *this;}

			Point2D<T> operator/(const Point2D<T>& point2D) const
				{
					Point2D<T> object_point2D(point2D.getX(), point2D.getY());
					object_point2D.x = (point2D.x) ? (*this).x / point2D.x : V_ZERO<T>;
					object_point2D.y = (point2D.y) ? (*this).y / point2D.y : V_ZERO<T>;
					return object_point2D;
				}
			Point2D<T> operator/(const T& value) const
				{
					Point2D<T> object_point2D(this->x, this->y);
					object_point2D.x = (value) ? (*this).x / value : V_ZERO<T>;
					object_point2D.y = (value) ? (*this).y / value : V_ZERO<T>;
					return object_point2D;
				}
			Point2D<T>& operator/=(const Point2D<T>& point2D)
				{
					this->x = (point2D.x) ? this->x / point2D.x : V_ZERO<T>;
					this->y = (point2D.y) ? this->y / point2D.y : V_ZERO<T>;
					return *this;
				}
			Point2D<T>& operator/=(const T& value)
				{
					(*this).x = (value) ? (*this).x / value : V_ZERO<T>;
					(*this).y = (value) ? (*this).y / value : V_ZERO<T>;
					return *this;
				}

			Point2D<T> operator%(const Point2D<T>& point2D) const
				{
					Point2D<T> object_point2D(point2D.x, point2D.y);
					object_point2D.x = (point2D.x) ? static_cast<int>((*this).x) % static_cast<int>(point2D.x) : V_ZERO<T>;
					object_point2D.y = (point2D.y) ? static_cast<int>((*this).y) % static_cast<int>(point2D.y) : V_ZERO<T>;
					return object_point2D;
				}
			Point2D<T> operator%(const T& value) const
				{
					Point2D<T> object_point2D(this->x, this->y);
					object_point2D.x = (value) ? static_cast<int>((*this).x) % static_cast<int>(value) : V_ZERO<T>;
					object_point2D.y = (value) ? static_cast<int>((*this).y) % static_cast<int>(value) : V_ZERO<T>;
					return object_point2D;
				}
			Point2D<T>& operator%=(const Point2D<T>& point2D)
				{
					this->x = (point2D.x) ? static_cast<int>((*this).x) % static_cast<int>(point2D.x) : V_ZERO<T>;
					this->y = (point2D.y) ? static_cast<int>((*this).y) % static_cast<int>(point2D.y) : V_ZERO<T>;
					return *this;
				}
			Point2D<T>& operator%=(const T& value)
				{
					(*this).x = (value) ? static_cast<int>((*this).x) % static_cast<int>(value) : V_ZERO<T>;
					(*this).y = (value) ? static_cast<int>((*this).y) % static_cast<int>(value) : V_ZERO<T>;
					return *this;
				}

			bool operator!=(const Point2D<T>& point2D) const
				{return ((this->id != point2D.id) || (this->x != point2D.x) || (this->y != point2D.y));}
			bool operator==(const Point2D<T>& point2D) const
				{return ((this->id == point2D.id) && (this->x == point2D.x) && (this->y == point2D.y));}
			bool operator>(const Point2D<T>& point2D) const
				{return (((*this).x > point2D.x) || ((*this).y > point2D.y));}
			bool operator>=(const Point2D<T>& point2D) const
				{return (((*this).x >= point2D.x) || ((*this).y >= point2D.y));}
			bool operator<(const Point2D<T>& point2D) const
				{return (((*this).x < point2D.x) || ((*this).y < point2D.y));}
			bool operator<=(const Point2D<T>& point2D) const
				{return (((*this).x <= point2D.x) || ((*this).y <= point2D.y));}

			const T operator>>(Point2D<T>& point2D) const
				{point2D.x = this->x; point2D.y = this->y; return this->id;}
			const T operator>>(T& value) const
				{value = (*this).id; return this->id;}
			Point2D<T>& operator<<(const Point2D<T>& point2D)
				{(*this).x = point2D.x; (*this).y = point2D.y; return *this;}
			Point2D<T>& operator<<(const T& value)
				{this->x = this->y = value; return *this;}

			operator T() const
				{
					return (std::is_integral<T>::value) ? this->id : (std::is_floating_point<T>::value)
					? (this->y) ? static_cast<T>((*this).x) / static_cast<T>((*this).y) : V_ZERO<T> : V_ZERO<T>;
				}

			virtual void capture()
				{
					std::cout << "Capture the coordinates of a 'Point2D' object." << std::endl;

					std::cout << "+ X Coord = ";
					try {(*this).x = (*this).enter_a_data(&this->x);}
					catch (const std::exception& e)
					{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

					std::cout << "+ Y Coord = ";
					try {this->y = this->enter_a_data(&(*this).y);}
					catch (const std::exception& e)
					{std::cout << "Exception: [" << e.what() << "]." << std::endl;}
				}

			template <typename C = T>
			const Point2D<C> convert() const
				{
					Point2D<C> converted_point2D(V_ZERO<T>, V_ZERO<T>);
					converted_point2D.setX(static_cast<C>(this->x));
					converted_point2D.setY(static_cast<C>(this->y));
					return converted_point2D;
				}

			template <typename C = T>
			const Point2D<C> convert(const Point2D<T>& point2D) const
				{
					Point2D<C> converted_point2D(V_ZERO<T>, V_ZERO<T>);
					converted_point2D.x = static_cast<C>(point2D.x);
					converted_point2D.y = static_cast<C>(point2D.y);
					return converted_point2D;
				}

			virtual Point2D<T>& copy(const Point2D<T> &point2D)
				{
					if (this != &point2D)
						{
							this->x = point2D.x;
							this->y = point2D.y;
						}

					return *this;
				}

			static const T &enter_a_data(T *const& ptr_data)
				{
					static T t_storage {};

					if (ptr_data)
						{
							if (std::cin >> *ptr_data)
								{
									std::cout << "Characters:\t[" << std::cin.gcount() << "]." << std::endl;
									std::cout << "Value entered:\t[" << *ptr_data << "]. OK!" << std::endl;
								}
							else
								{
									*ptr_data = V_ZERO<T>;
									std::cerr << "Error! The input does not have a valid value." << std::endl;
									std::cerr << "Default value assigned to the variable: [" << *ptr_data << "]." << std::endl;

									if (std::cin.fail())
										{
											std::cin.clear();
											std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);
										}

									throw std::invalid_argument("Invalid captured value!");
								}
						}
					else
						{
							std::cerr << "A valid memory address was not provided." << std::endl;
							throw std::runtime_error("The memory location must be valid and not a null pointer.");
						}

					std::cin.clear();
					std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);

					return (ptr_data) ? *ptr_data : t_storage;
				};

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

			virtual void explore()
				{std::cout << *this << std::endl; std::cin >> *this; std::cout << *this << std::endl;}

			const std::size_t& getCounter()	const	{return (*this).counter;}
			const int& getId()		const	{return this->id;}

			template <typename U = T>
			typename std::enable_if<std::is_floating_point<T>::value, U>::type
			getValue()			const	{return ((this->y) ? (static_cast<U>((*this).x) / static_cast<U>((*this).y)) : V_ZERO<T>);}

			template <typename U = T>
			typename std::enable_if<std::is_integral<T>::value, U>::type
			getValue()			const	{return this->id;}

			const T& getX()			const	{return this->x;}
			const T& getY()			const	{return this->y;}

			T& getX()				{return (*this).x;}
			T& getY()				{return (*this).y;}

			virtual bool isitme(Point2D<T>& point2D) const
				{return (this == &point2D);}

			virtual Point2D<T>& move(Point2D<T> &&point2D)
				{
					if (this != &point2D)
						{
							this->copy(point2D);
							point2D.reset();
						}

					return *this;
				}

			virtual void print() const
				{
					std::cout << "Display the current values ​​of a 'Point2D' object." << std::endl;
					(*this).see(); (*this).view(); (*this).watch();
				}

			virtual void reset()			{this->x = this->y = V_ZERO<T>;}

			void setXY(const T &_x = V_ZERO<T>, const T &_y = V_ZERO<T>)
				{(*this).x = _x; (*this).y = _y;}

			void setX(const T &_x = V_ZERO<T>)	{this->x = _x;}
			void setY(const T &_y = V_ZERO<T>)	{this->y = _y;}

			virtual void see() const
				{
					std::cout << "Brief information about the 'Point2D' object." << std::endl;
					std::cout << "+ ID:\t\t[" << (*this).id << "]." << std::endl;
					std::cout << "+ Counter:\t[" << this->counter << "]." << std::endl;
					std::cout << "+ X Coord:\t[" << (*this).x << "]." << std::endl;
					std::cout << "+ Y Coord:\t[" << (*this).y << "]." << std::endl << std::endl;
				}

			virtual void swap()		{T temp = (*this).x; (*this).x = (*this).y; (*this).y = temp;}

			virtual void view() const
				{
					std::cout << "Extended information about the 'Point2D' object." << std::endl;
					std::cout << "+ ID:\t\t[" << (*this).id << "]\t:\t[" << this->id << "]\t=\t";
					std::cout << "[" << typeid((*this).id).name() << "]\t:\t[" << typeid(this->id).name() << "]." << std::endl;
					std::cout << "+ Counter:\t[" << (*this).counter << "]\t:\t[" << this->counter << "]\t=\t";
					std::cout << "[" << typeid((*this).counter).name() << "]\t:\t[" << typeid(this->counter).name() << "]." << std::endl;
					std::cout << "+ X Coord:\t[" << (*this).x << "]\t:\t[" << this->x << "]\t=\t";
					std::cout << "[" << typeid((*this).x).name() << "]\t:\t[" << typeid(this->x).name() << "]." << std::endl;
					std::cout << "+ Y Coord:\t[" << (*this).y << "]\t:\t[" << this->y << "]\t=\t";
					std::cout << "[" << typeid((*this).y).name() << "]\t:\t[" << typeid(this->y).name() << "]." << std::endl << std::endl;
				}

			virtual void watch() const
				{
					std::cout << "Specific information about the 'Point2D' object." << std::endl;
					std::cout << "(ID = [" << this->id << "], ";
					std::cout << "Counter = [" << this->counter << "])." << TABULATOR<char>;
					std::cout << "(X Coord = [" << this->x << "], ";
					std::cout << "Y Coord = [" << this->y << "])." << std::endl << std::endl;
				}

			using value_type = T;

			template <typename U>
			friend void displayResults (const Point2D<U> *const &point2D);

			virtual ~Point2D()		{counter--;};
	};

/* Initialization of the static accounting variable of the 'Point2D' class. */
template <typename T>
std::size_t Point2D<T>::counter = V_ZERO<size_t>;

/* Derived class of the 'Point2D' type thru 'Point3D' class. */
template <typename T>
class Point3D final : public Point2D<T>
	{
		static_assert(std::is_arithmetic<T>::value, "Point3D type 'T' requires an arithmetic type!");

		private:
			Point2D<T> base;
			T z {V_ZERO<T>};

			friend std::istream &operator>> (std::istream& in, Point3D<T> &point3D)
				{point3D.capture(); return in;}
			friend std::ostream& operator<< (std::ostream &out, const Point3D<T>& point3D)
				{point3D.print(); return out;}

		public:
			Point3D() : Point2D<T>(V_ZERO<T>, V_ZERO<T>), z(V_ZERO<T>)
				{this->capture();}
			Point3D(const T &_z) : Point2D<T>(V_ZERO<T>, V_ZERO<T>), z(_z)
				{}
			Point3D(const T &_x, const T &_y) : Point2D<T>(_x, _y), z(V_ZERO<T>)
				{}
			Point3D(const T &_x, const T &_y, const T &_z) : Point2D<T>(_x, _y), z(_z)
				{}
			Point3D(const int &_id, const T &_x, const T &_y, const T &_z) : Point2D<T>(_id, _x, _y), z(_z)
				{}

			Point3D(const Point2D<T>& point2D) : Point2D<T>{point2D.getId(), point2D.getX(), point2D.getY()}, z{V_ZERO<T>}
				{}
			Point3D(const Point2D<T>& point2D, const T& _z) : Point2D<T>(point2D.getId(), point2D.getX(), point2D.getY()), z(_z)
				{}
			Point3D(const int &_id, const Point2D<T>& point2D, const T& _z) : Point2D<T>{_id, point2D.getX(), point2D.getY()}, z(_z)
				{}

			Point3D(const Point3D<T>& point3D) : Point2D<T>(point3D.getId(), point3D.getX(), point3D.getY()), z(point3D.getZ())
				{}
			Point3D(Point3D<T>&& point3D) : Point2D<T>(point3D.getId(), point3D.getX(), point3D.getY()), z(point3D.getZ())
				{point3D.reset();}

			Point3D<T>& operator=(const T& value)
				{(*this).getX() = (*this).getY() = (*this).z = value; return *this;}
			Point3D<T>& operator=(const Point3D<T> &point3D)
				{
					if (this != &point3D)
						this->copy(point3D);

					return *this;
				}
			Point3D<T>& operator=(Point3D<T> &&point3D)
				{
					if (this != &point3D)
						{
							(*this).copy(point3D);
							point3D.reset();
						}

					return *this;
				}

			Point3D<T>& operator()()
				{
					std::cout << "Show the current values ​​of a 'Point3D' object." << std::endl;
					this->see(); this->view(); this->watch(); return *this;
				}

			const T operator[](const T& index) const
				{
					return (index) ? (*this).getZ() : static_cast<int>((*this).getId());
				}

			Point3D<T> operator+() const
				{return *this;}
			Point3D<T> operator+(const Point3D<T>& point3D) const
				{return Point3D<T>((*this).getX() + point3D.getX(), (*this).getY() + point3D.getY(), (*this).z + point3D.z);}
			Point3D<T> operator+(const T& value) const
				{return Point3D<T>(this->getX() + value, this->getY() + value, this->z + value);}
			Point3D<T>& operator+=(const Point3D<T>& point3D)
				{(*this).getX() += point3D.getX(); (*this).getY() += point3D.getY(); this->z += point3D.z; return *this;}
			Point3D<T>& operator+=(const T& value)
				{this->getX() += value; this->getY() += value; this->z += value; return *this;}

			Point3D<T>& operator++()	{++this->getX(); ++this->getY(); ++this->z; return *this;}
			Point3D<T> operator++(int)	{const Point3D<T> point3D {*this}; this->getX()++; this->getY()++; (*this).z++; return point3D;}
			Point3D<T>& operator--()	{--this->getX(); --this->getY(); --(*this).z; return *this;}
			Point3D<T> operator--(int)	{const Point3D<T> point3D {*this}; this->getX()--; this->getY()--; this->z--; return point3D;}

			Point3D<T> operator-() const
				{return Point3D<T>(-(*this).getX(), -(*this).getY(), -(*this).z);}
			Point3D<T> operator-(const Point3D<T>& point3D) const
				{return Point3D<T>((*this).getX() - point3D.getX(), (*this).getY() - point3D.getY(), (*this).z - point3D.z);}
			Point3D<T> operator-(const T& value) const
				{return Point3D<T>(this->getX() - value, this->getY() - value, this->z - value);}
			Point3D<T>& operator-=(const Point3D<T>& point3D)
				{(*this).getX() -= point3D.getX(); (*this).getY() -= point3D.getY(); this->z -= point3D.z; return *this;}
			Point3D<T>& operator-=(const T& value)
				{this->getX() -= value; this->getY() -= value; this->z -= value; return *this;}

			Point3D<T> operator*(const Point3D<T>& point3D) const
				{return Point3D<T>((*this).getX() * point3D.getX(), (*this).getY() * point3D.getY(), (*this).z * point3D.z);}
			Point3D<T> operator*(const T& value) const
				{return Point3D<T>(this->getX() * value, this->getY() * value, this->z * value);}
			Point3D<T>& operator*=(const Point3D<T>& point3D)
				{(*this).getX() *= point3D.getX(); (*this).getY() *= point3D.getY(); this->z *= point3D.z; return *this;}
			Point3D<T>& operator*=(const T& value)
				{this->getX() *= value; this->getY() *= value; this->z *= value; return *this;}

			Point3D<T> operator/(const Point3D<T>& point3D) const
				{
					Point3D<T> object_point3D(point3D.getX(), point3D.getY(), point3D.z);
					object_point3D.getX() = (point3D.getX()) ? (*this).getX() / point3D.getX() : V_ZERO<T>;
					object_point3D.getY() = (point3D.getY()) ? (*this).getY() / point3D.getY() : V_ZERO<T>;
					object_point3D.z = (point3D.z) ? (*this).z / point3D.z : V_ZERO<T>;
					return object_point3D;
				}
			Point3D<T> operator/(const T& value) const
				{
					Point3D<T> object_point3D((*this).getX(), (*this).getY(), this->z);
					object_point3D.getX() = (value) ? this->getX() / value : V_ZERO<T>;
					object_point3D.getY() = (value) ? this->getY() / value : V_ZERO<T>;
					object_point3D.z = (value) ? this->z / value : V_ZERO<T>;
					return object_point3D;
				}
			Point3D<T>& operator/=(const Point3D<T>& point3D)
				{
					(*this).getX() = (point3D.getX()) ? this->getX() / point3D.getX() : V_ZERO<T>;
					(*this).getY() = (point3D.getY()) ? this->getY() / point3D.getY() : V_ZERO<T>;
					this->z = (point3D.z) ? this->z / point3D.z : V_ZERO<T>;
					return *this;
				}
			Point3D<T>& operator/=(const T& value)
				{
					this->getX() = (value) ? (*this).getX() / value : V_ZERO<T>;
					this->getY() = (value) ? (*this).getY() / value : V_ZERO<T>;
					this->z = (value) ? (*this).z / value : V_ZERO<T>;
					return *this;
				}

			Point3D<T> operator%(const Point3D<T>& point3D) const
				{
					Point3D<T> object_point3D(point3D.getX(), point3D.getY(), point3D.z);
					object_point3D.getX() = (point3D.getX()) ? static_cast<int>((*this).getX()) % static_cast<int>(point3D.getX()) : V_ZERO<T>;
					object_point3D.getY() = (point3D.getY()) ? static_cast<int>((*this).getY()) % static_cast<int>(point3D.getY()) : V_ZERO<T>;
					object_point3D.z = (point3D.z) ? static_cast<int>((*this).z) % static_cast<int>(point3D.z) : V_ZERO<T>;
					return object_point3D;
				}
			Point3D<T> operator%(const T& value) const
				{
					Point3D<T> object_point3D((*this).getX(), (*this).getY(), this->z);
					object_point3D.getX() = (value) ? static_cast<int>(this->getX()) % static_cast<int>(value) : V_ZERO<T>;
					object_point3D.getY() = (value) ? static_cast<int>(this->getY()) % static_cast<int>(value) : V_ZERO<T>;
					object_point3D.z = (value) ? static_cast<int>(this->z) % static_cast<int>(value) : V_ZERO<T>;
					return object_point3D;
				}
			Point3D<T>& operator%=(const Point3D<T>& point3D)
				{
					(*this).getX() = (point3D.getX()) ? static_cast<int>(this->getX()) % static_cast<int>(point3D.getX()) : V_ZERO<T>;
					(*this).getY() = (point3D.getY()) ? static_cast<int>(this->getY()) % static_cast<int>(point3D.getY()) : V_ZERO<T>;
					this->z = (point3D.z) ? static_cast<int>(this->z) % static_cast<int>(point3D.z) : V_ZERO<T>;
					return *this;
				}
			Point3D<T>& operator%=(const T& value)
				{
					this->getX() = (value) ? static_cast<int>((*this).getX()) % static_cast<int>(value) : V_ZERO<T>;
					this->getY() = (value) ? static_cast<int>((*this).getY()) % static_cast<int>(value) : V_ZERO<T>;
					this->z = (value) ? static_cast<int>((*this).z) % static_cast<int>(value) : V_ZERO<T>;
					return *this;
				}

			bool operator!=(const Point3D<T>& point3D) const
				{return ((this->getId() != point3D.getId()) || (this->getX() != point3D.getX()) || (this->getY() != point3D.getY()) || (this->z != point3D.z));}
			bool operator==(const Point3D<T>& point3D) const
				{return ((this->getId() == point3D.getId()) && (this->getX() == point3D.getX()) && (this->getY() == point3D.getY()) && (this->z != point3D.z));}
			bool operator>(const Point3D<T>& point3D) const
				{return ((*this).z > point3D.z);}
			bool operator>=(const Point3D<T>& point3D) const
				{return ((*this).z >= point3D.z);}
			bool operator<(const Point3D<T>& point3D) const
				{return ((*this).z < point3D.z);}
			bool operator<=(const Point3D<T>& point3D) const
				{return ((*this).z <= point3D.z);}

			const T operator>>(Point3D<T>& point3D) const
				{point3D.setX(this->getX()); point3D.setY(this->getY()); point3D.z = this->z; return this->getId();}
			const T operator>> (T& value) const
				{value = this->z; return this->z;}
			Point3D<T>& operator<<(const Point3D<T>& point3D)
				{(*this).setX(point3D.getX()); (*this).setY(point3D.getY()); (*this).z = point3D.z; return *this;}
			Point3D<T>& operator<<(const T& value)
				{(*this).setX(value); (*this).setY(value); (*this).z = value; return *this;}

			operator T() const
				{
					return (std::is_integral<T>::value) ? (*this).z : (std::is_floating_point<T>::value)
					? ((*this).getY()) ? static_cast<T>((*this).getX()) / static_cast<T>((*this).getY()) : V_ZERO<T> : V_ZERO<T>;
				}

			void capture() override
				{
					Point2D<T>::capture();

					std::cout << "Capture the coordinates of a 'Point3D' object." << std::endl;

					std::cout << "+ Z Coord = ";
					try {this->z = this->enter_a_data(&this->z);}
					catch (const std::exception& e)
					{std::cout << "Exception: [" << e.what() << "]." << std::endl;}
				}

			template <typename C = T>
			const Point3D<C> convert() const
				{
					Point3D<C> converted_point3D(V_ZERO<T>, V_ZERO<T>, V_ZERO<T>);
					converted_point3D.setX(static_cast<C>(this->getX()));
					converted_point3D.setY(static_cast<C>(this->getY()));
					converted_point3D.setZ(static_cast<C>(this->z));
					return converted_point3D;
				}

			template <typename C = T>
			const Point3D<C> convert(const Point3D<T>& point3D) const
				{
					Point3D<C> converted_point3D(V_ZERO<T>, V_ZERO<T>, V_ZERO<T>);
					converted_point3D.getX() = static_cast<C>(point3D.getX());
					converted_point3D.getY() = static_cast<C>(point3D.getY());
					converted_point3D.z = static_cast<C>(point3D.z);
					return converted_point3D;
				}

			virtual Point3D<T>& copy(const Point3D<T> &point3D)
				{
					if (this != &point3D)
						{
							this->setX(point3D.getX());
							this->setY(point3D.getY());
							this->z = point3D.z;
						}

					return *this;
				}
			virtual Point3D<T>& copy(const Point2D<T> &point2D)
				{
					if (this != &point2D)
						{
							(*this).setX(point2D.getX());
							(*this).setY(point2D.getY());
						}

					return *this;
				}

			virtual void explore()
				{std::cout << *this << std::endl; std::cin >> *this; std::cout << *this << std::endl;}

			template <typename U = T>
			typename std::enable_if<std::is_floating_point<T>::value, U>::type
			getValue() const		{return (this->getY()) ? static_cast<U>(this->getX()) / static_cast<U>(this->getY()) : V_ZERO<T>;}

			template <typename U = T>
			typename std::enable_if<std::is_integral<T>::value, U>::type
			getValue() const		{return (*this).z;}

			const T& getZ() const		{return this->z;}
			T& getZ()			{return (*this).z;}

			bool isitme(Point2D<T>& point2D) const override
				{return (this == &point2D);}
			bool isitme(Point3D<T>& point3D) const
				{return (this == &point3D);}

			Point3D<T>& move(Point3D<T> &&point3D)
				{
					if (this != &point3D)
						{
							this->copy(point3D);
							point3D.reset();
						}

					return *this;
				}
			Point3D<T>& move(Point2D<T> &&point2D) override
				{
					if (this != &point2D)
						{
							(*this).copy(point2D);
							point2D.reset();
						}

					return *this;
				}

			void print() const override
				{
					std::cout << "Display the current values ​​of a 'Point3D' object." << std::endl;
					(*this).see(); (*this).view(); (*this).watch();
				}

			void reset() override			{Point2D<T>::reset(); this->z = V_ZERO<T>;}

			void setXYZ(const T& _x = V_ZERO<T>, const T& _y = V_ZERO<T>, const T& _z = V_ZERO<T>)
				{this->setX(_x); this->setY(_y); this->z = _z;}
			void setZ(const T &_z = V_ZERO<T>)	{(*this).z = _z;}

			void see() const override
				{
					std::cout << "Brief information about the 'Point3D' object." << std::endl;
					std::cout << "+ Z Coord:\t[" << this->z << "]." << std::endl << std::endl;
					Point2D<T>::see();
				}

			void view() const override
				{
					std::cout << "Extended information about the 'Point3D' object." << std::endl;
					std::cout << "+ Z Coord:\t[" << (*this).z << "]\t:\t[" << this->z << "]\t=\t";
					std::cout << "[" << typeid((*this).z).name() << "]\t:\t[" << typeid(this->z).name() << "]." << std::endl << std::endl;
					Point2D<T>::view();
				}

			void watch() const override
				{
					std::cout << "Specific information about the 'Point3D' object." << std::endl;
					std::cout << "(Z Coord = [" << this->z << "])." << std::endl << std::endl;
					Point2D<T>::watch();
				}

			template <typename U>
			friend void displayResults (const Point2D<U> *const &point2D);

			virtual ~Point3D() = default;
	};

/* A friend function displays the brief values ​​of both a base 'Point2D' class and a derived 'Point3D' class. */
template <typename U>
void displayResults (const Point2D<U> *const &point2D)
	{
		std::cout << std::endl << "'Point2D' Base Class Information." << std::endl;

		std::cout << "[" << (*point2D).counter << ", "
			  << (*point2D).id << ", " << (*point2D).x << ", " << (*point2D).y << "]." << std::endl;

		if (const Point3D<U> *const point3D = dynamic_cast<const Point3D<U> *const>(point2D))
			{
				std::cout << std::endl << "'Point3D' Derived Class Information." << std::endl;
				std::cout << "{" << (*point3D).z <<  "}." << std::endl;
			}
	}

//Main function.
int main()
	{
		/* Preliminary working variables. */
		std::size_t quantity {V_ZERO<size_t>};
		Point2D<int>::value_type x = {V_ZERO<int>}, y = {V_ZERO<int>}, z(V_ZERO<int>);

		/* Initial header messages. */
		std::cout << "Creating 'Point2D' objects on an array." << std::endl;
		std::cout << "How many 'Point2D' do you want to create? : ";
		try {quantity = Point2D<std::size_t>::enter_a_data(&quantity);}
		catch (const std::exception& e)
		{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

		/* The dynamic array of pointers to objects of type 'Point2D' is created. */
		Point2D<int> **array_Point2D = new Point2D<int>* [quantity];

		/* Each object of type 'Point2D' is created and stored in an array of pointers of the same type. */
		for (std::size_t idx {V_ZERO<size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "'Point2D' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;

				std::cout << "+ x = ";
				try {x = Point2D<int>::enter_a_value(&x);}
				catch (const std::exception& e)
				{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

				std::cout << "+ y = ";
				try {y = Point2D<int>::enter_a_value(&y);}
				catch (const std::exception& e)
				{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

				std::cout << "+ z = ";
				try {z = Point2D<int>::enter_a_value(&z);}
				catch (const std::exception& e)
				{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

				array_Point2D[idx] = new Point3D<int>(static_cast<int>(idx) + V_ONE<int>, x, y, z);

				std::cout << std::endl << "'Point3D' object created and assigned of 'Point2D' type." << std::endl;
				std::cout << "+ ID Value:\t[" << static_cast<int>(*array_Point2D[idx]) << "]." << std::endl;
				std::cout << "+ Values:\tId: [" << array_Point2D[idx]->getId() << "].\t(x = [" << (*array_Point2D[idx]).getX() << "], y = [" << (*array_Point2D[idx]).getY() << "])." << std::endl;
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				if (Point2D<int>* my_Point2D = dynamic_cast<Point2D<int>*>(*(array_Point2D + idx)))
					{
						std::cout << std::endl << "Convert a 'Point3D' object to 'Point2D' type." << std::endl;
						std::cout << "+ ID Value:\t[" << static_cast<int>(*my_Point2D) << "]." << std::endl;
						std::cout << "+ Point2D:\t[" << my_Point2D->getValue() << "]." << std::endl;
						Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
					}

				if (Point3D<int> *my_Point3D = dynamic_cast<Point3D<int>*>(array_Point2D[idx]))
					{
						std::cout << std::endl << "Convert a 'Point3D' object to 'Point3D' type." << std::endl;
						std::cout << "* Z Value:\t{" << (*my_Point3D).getZ() << "}." << std::endl;
						std::cout << "+ Z Value:\t[" << static_cast<int>(*my_Point3D) << "]." << std::endl;
						std::cout << "+ Point3D:\t[" << my_Point3D->getValue() << "]." << std::endl;
						Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
					}

				std::cout << "+ Point2D:\t[" << array_Point2D[idx]->getValue() << "]." << std::endl;
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << "+ Is it me?:\t[" << std::boolalpha << array_Point2D[idx]->isitme(*array_Point2D[idx]) << "]." << std::endl;
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* An internal method of the 'Point2D' object is used to display the assigned values. */
		for (std::size_t idx {V_ZERO<size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "'Point2D' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				array_Point2D[idx]->print();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* New values ​​are reassigned and captured to created objects of type 'Point2D' */
		std::cout << std::endl;
		for (std::size_t idx {V_ZERO<size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "'Point2D' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				std::cin >> *(*(array_Point2D + idx));
				std::cout << *array_Point2D[idx];
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* Using the overloaded increment and decrement operators in the 'Point2D' class. */
		std::cout << std::endl << "Increment and decrement the values ​​of the 'Point2D' class." << std::endl;
		for (std::size_t idx {V_ZERO<size_t>}; idx < quantity; idx++)
			{
				/* Display header. */
				std::cout << std::endl << "'Point2D' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				array_Point2D[idx]->print();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Different nomenclatures with pointer notation with 'Point2D' objects and array notation. */
				std::cout << std::endl << "Increment by one unit the coordinates of a '2D Point' object." << std::endl;
				(*array_Point2D[idx])++;
				(*array_Point2D[idx]).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Exchange values ​​in the units of the coordinates of a '2D Point' object." << std::endl;
				(*array_Point2D[idx]).swap();
				(*array_Point2D[idx]).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Decrement by one unit the coordinates of a '2D Point' object." << std::endl;
				(*array_Point2D[idx])--;
				(*array_Point2D[idx]).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Exchange values ​​in the units of the coordinates of a '2D Point' object." << std::endl;
				(*array_Point2D[idx]).swap();
				(*array_Point2D[idx]).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Increment by one unit the coordinates of a '2D Point' object." << std::endl;
				(*(*(array_Point2D + idx)))++;
				(*(*(array_Point2D + idx))).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Exchange values ​​in the units of the coordinates of a '2D Point' object." << std::endl;
				(*(*(array_Point2D + idx))).swap();
				(*(*(array_Point2D + idx))).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Decrement by one unit the coordinates of a '2D Point' object." << std::endl;
				(*(*(array_Point2D + idx)))--;
				(*(*(array_Point2D + idx))).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << std::endl << "Exchange values ​​in the units of the coordinates of a '2D Point' object." << std::endl;
				(*(*(array_Point2D + idx))).swap();
				(*(*(array_Point2D + idx))).watch();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				/* A friend function displays a base 'Circle' class and a derived 'Cylinder' class. */
				displayResults<int>(array_Point2D[idx]);
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Various ways to call methods on an array of object pointers (pointer of pointers). */
				std::cout << std::endl << "Initializing the values ​​in the units of the coordinates of a 'Point2D' object." << std::endl;
				array_Point2D[idx]->reset();
				(*array_Point2D[idx]).reset();
				(*(array_Point2D + idx))->reset();
				(*(*(array_Point2D + idx))).reset();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Observing initialized values ​​of the 'Circle' object. */
				std::cout << std::endl << "Observing initialized values ​​of the 'Point2D' object." << std::endl;
				array_Point2D[idx]->see();
				(*array_Point2D[idx]).see();
				(*(array_Point2D + idx))->see();
				(*(*(array_Point2D + idx))).see();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Calling in various ways to an overloaded operator. */
				std::cout << std::endl << "Succinct display of the coordinate values ​​of a 'Point2D' object." << std::endl;
				(*array_Point2D[idx])();
				(*(*(array_Point2D + idx)))();
				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* All dynamically created instances of objects of type 'Point2D' are purged. */
		std::cout << std::endl << "Clearing 'Point2D' objects..." << std::endl;
		for (std::size_t idx {V_ZERO<size_t>}; idx < quantity; idx++)
			{
				std::cout << "Deleting object 'Point2D' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;

				delete *(array_Point2D + idx);
				array_Point2D[idx] = nullptr;

				Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* Deleting the array of pointer objects of type 'Point2D'. */
		std::cout << "Deleting the array of pointers of type 'Point2D'..." << std::endl;
		delete [] array_Point2D;
		array_Point2D = nullptr;
		Point2D<int>::enter_a_pause("\nPress the ENTER key to continue...");

		/* Final program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		Point2D<int>::enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
