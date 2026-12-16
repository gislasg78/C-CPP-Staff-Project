/* This program calculates the area and perimeter of an instantiated class called 'Circle'
   and this is used to calculate another instantiable class called 'Cylinder'. */

/* Classes and uniform initialization. */
#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>

/* Character constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{T('\n')};

/* Template constants. */
template <typename T>
constexpr T V_PI		{T(3.14159265359)};

/* Symbolic work constants. */
template <typename T>
constexpr T V_ONE		{T(1)};
template <typename T>
constexpr T V_TWO		{T(2)};
template <typename T>
constexpr T V_ZERO		{T(0)};

/* Forward declaration of the 'Circle' base class prototype. */
template <typename T>
class Circle;
/* Forward declaration of the 'Cylinder' derived class prototype. */
template <typename T>
class Cylinder;
/* Function that displays a base class 'Circle' and its derived class 'Cylinder'. */
template <typename T>
void displayResults (const Circle<T> *const &circle);

/* Circle Class. Base Class. */
template <typename T>
class Circle
	{
		static_assert(std::is_arithmetic<T>::value, "Circle type 'T' requires an arithmetic type!");

		private:
			const int id {V_ZERO<int>};
			const double PI {V_PI<double>};
			T radius {V_ZERO<T>};

			friend std::istream &operator>> (std::istream& in, Circle<T> &circle)
				{circle.capture(); return in;}
			friend std::ostream& operator<< (std::ostream &out, const Circle<T>& circle)
				{circle.print(); return out;}

		protected:
			static std::size_t counter;

		public:
			Circle() : id(V_ZERO<int>), radius(V_ZERO<T>)
				{(*this).counter++; this->capture();}
			Circle(const T &_radius) : id(V_ZERO<int>), radius(_radius)
				{this->counter++;}
			Circle(const int& _id, const T& _radius) : id(_id), radius(_radius)
				{this->counter++;}

			Circle(const Circle<T>& circle) : id(circle.id), radius(circle.radius)
				{(*this).counter++;};
			Circle(Circle<T>&& circle) : id(circle.id), radius(circle.radius)
				{this->counter++; circle.reset();}

			Circle<T>& operator=(const T& _radius)
				{this->radius = _radius; return *this;}
			Circle<T>& operator=(const Circle<T>& circle)
				{
					if (this != &circle)
						(*this).copy(circle);

					return *this;
				}
			Circle<T>& operator=(Circle<T>&& circle)
				{
					if (this != &circle)
						{
							this->copy(circle);
							circle.reset();
						}

					return *this;
				}

			Circle<T>& operator()()
				{
					std::cout << "Show the current values ​​of a 'Circle' object." << std::endl;
					this->see(); this->view(); this->watch(); return *this;
				}

			const T operator[](const T& index) const
				{
					return (index) ? this->radius : static_cast<T>(this->id);
				}

			Circle<T> operator+() const
				{return *this;}
			Circle<T> operator+(const Circle<T>& circle) const
				{return Circle<T>(this->radius + circle.radius);}
			Circle<T>& operator+=(const Circle<T>& circle)
				{(*this).radius += circle.radius; return *this;}
			Circle<T>& operator+=(const T& _radius)
				{this->radius += _radius; return *this;}

			Circle<T>& operator++()			{++this->radius; return *this;}
			Circle<T> operator++(int)		{const Circle<T> circle {*this}; (*this).radius++; return circle;}
			Circle<T>& operator--()			{--(*this).radius; return *this;}
			Circle<T> operator--(int)		{const Circle<T> circle {*this}; this->radius--; return circle;}

			Circle<T> operator-() const
				{return Circle<T>(-this->radius);}
			Circle<T> operator-(const Circle<T>& circle) const
				{return Circle<T>((*this).radius - circle.radius);}
			Circle<T>& operator-=(const Circle<T>& circle)
				{(*this).radius -= circle.radius; return *this;}
			Circle<T>& operator-=(const T& _radius)
				{this->radius -= _radius; return *this;}

			Circle<T> operator*(const Circle<T>& circle) const
				{return Circle<T>((*this).radius * circle.radius);}
			Circle<T> operator*(const T& value) const
				{return Circle<T>(this->radius * value);}
			Circle<T>& operator*=(const Circle<T>& circle)
				{this->radius *= circle.radius; return *this;}
			Circle<T>& operator*=(const T& value)
				{(*this).radius *= value; return *this;}

			Circle<T> operator/(const Circle<T>& circle) const
				{
					Circle<T> object_circle(circle.radius);
					object_circle.radius = (circle.radius) ? (*this).radius / circle.radius : V_ZERO<T>;
					return object_circle;
				}
			Circle<T> operator/(const T& value) const
				{
					Circle<T> object_circle(this->radius);
					object_circle.radius = (value) ? (*this).radius / value : V_ZERO<T>;
					return object_circle;
				}
			Circle<T>& operator/=(const Circle<T>& circle)
				{
					this->radius = (circle.radius) ? this->radius / circle.radius : V_ZERO<T>;
					return *this;
				}
			Circle<T>& operator/=(const T& value)
				{
					(*this).radius = (value) ? (*this).radius / value : V_ZERO<T>;
					return *this;
				}

			Circle<T> operator%(const Circle<T>& circle) const
				{
					Circle<T> object_circle(circle.radius);
					object_circle.radius = (circle.radius) ? static_cast<int>((*this).radius) % static_cast<int>(circle.radius) : V_ZERO<T>;
					return object_circle;
				}
			Circle<T> operator%(const T& value) const
				{
					Circle<T> object_circle(this->radius);
					object_circle.radius = (value) ? static_cast<int>((*this).radius) % static_cast<int>(value) : V_ZERO<T>;
					return object_circle;
				}
			Circle<T>& operator%=(const Circle<T>& circle)
				{
					this->radius = (circle.radius) ? static_cast<int>((*this).radius) % static_cast<int>(circle.radius) : V_ZERO<T>;
					return *this;
				}
			Circle<T>& operator%=(const T& value)
				{
					(*this).radius = (value) ? static_cast<int>((*this).radius) % static_cast<int>(value) : V_ZERO<T>;
					return *this;
				}

			bool operator!=(const Circle<T>& circle) const
				{return ((this->id != circle.id) || (this->PI != circle.PI) || (this->radius != circle.radius));}
			bool operator==(const Circle<T>& circle) const
				{return ((this->id == circle.id) && (this->PI == circle.PI) && (this->radius == circle.radius));}
			bool operator>(const Circle<T>& circle) const
				{return ((*this).radius > circle.radius);}
			bool operator>=(const Circle<T>& circle) const
				{return ((*this).radius >= circle.radius);}
			bool operator<(const Circle<T>& circle) const
				{return ((*this).radius < circle.radius);}
			bool operator<=(const Circle<T>& circle) const
				{return ((*this).radius <= circle.radius);}

			const T operator>>(Circle<T>& circle) const
				{circle.radius = this->radius; return this->radius;}
			const T operator>>(const T& value)
				{value = this->radius; return this->radius;}
			Circle<T>& operator<<(const Circle<T>& circle)
				{(*this).radius = circle.radius; return *this;}
			Circle<T>& operator<<(const T& _radius)
				{(*this).radius = _radius; return *this;}

			operator T() const
				{
					return (std::is_integral<T>::value) ? this->id :
					(std::is_floating_point<T>::value) ? this->radius : V_ZERO<T>;
				}

			virtual void capture()
				{
					std::cout << "Capture of the radius of the 'Circle' object." << std::endl;

					std::cout << "+ Enter the desired radius: ";
					try {(*this).radius = (*this).enter_a_data(&this->radius);}
					catch (const std::exception& e)
					{std::cout << "Exception: [" << e.what() << "]." << std::endl;}
				}

			template <typename C = T>
			const Circle<C> convert() const
				{
					Circle<C> converted_circle(V_ZERO<T>);
					converted_circle.setRadius(static_cast<C>(this->radius));
					return converted_circle;
				}

			template <typename C = T>
			const Circle<C> convert(const Circle<T> &circle) const
				{
					Circle<C> converted_circle(V_ZERO<T>);
					converted_circle.radius = static_cast<C>(circle.radius);
					return converted_circle;
				}

			virtual Circle<T>& copy(const Circle<T>& circle)
				{
					if (this != &circle)
						(*this).radius = circle.radius;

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

			const T getArea()		const	{return static_cast<T>(PI * this->radius * (*this).radius);}
			const T getPerimeter()		const	{return static_cast<T>(V_TWO<T> * PI * (*this).radius);}

			const std::size_t& getCounter()	const	{return (*this).counter;}
			const T	getDiameter()		const	{return (this->radius * V_TWO<T>);}
			const int &getId()		const	{return this->id;}
			const double& getPI()		const	{return this->PI;}
			const T& getRadius()		const	{return this->radius;}

			T& getRadius()				{return (*this).radius;}

			template <typename U = T>
			typename std::enable_if<std::is_floating_point<T>::value, U>::type
			getValue()				{return this->radius;}

			template <typename U = T>
			typename std::enable_if<std::is_integral<T>::value, U>::type
			getValue()				{return this->id;}

			virtual bool isitme(const Circle<T>& circle) const
				{return (this == &circle);};

			virtual Circle<T>& move(Circle<T>&& circle)
				{
					if (this != &circle)
						{
							this->copy(circle);
							circle.reset();
						}

					return *this;
				}

			virtual void print() const
				{
					std::cout << "Display the current values ​​of a 'Circle' object." << std::endl;
					(*this).see(); (*this).view(); (*this).watch();
				}

			virtual void reset()					{this->radius = V_ZERO<T>;}

			void setDiameter(const T& diameter = V_ZERO<T>)		{this->radius = diameter / V_TWO<T>;}
			void setRadius(const T &_radius = V_ZERO<T>)		{this->radius = _radius;}

			virtual void see() const
				{
					std::cout << "Brief information about the 'Circle' object." << std::endl;
					std::cout << "+ ID:\t\t[" << this->id << "]." << std::endl;
					std::cout << "+ Counter:\t[" << (*this).counter << "]." << std::endl;
					std::cout << "+ PI Value:\t[" << this->PI << "]." << std::endl;
					std::cout << "+ Diameter:\t[" << (*this).radius * V_TWO<T> << "]." << std::endl;
					std::cout << "+ Radius:\t[" << this->radius << "]." << std::endl;
					std::cout << "+ Area:\t\t[" << this->getArea() << "]." << std::endl;
					std::cout << "+ Perimeter:\t[" << (*this).getPerimeter() << "]." << std::endl << std::endl;
				}

			virtual void view() const
				{
					std::cout << "Extended information about the 'Circle' object." << std::endl;
					std::cout << "+ ID:\t\t[" << this->id << "]\t\t:\t[" << (*this).id << "]\t\t=\t";
					std::cout << "[" << typeid(this->id).name() << "]\t:\t[" << typeid((*this).id).name() << "]." << std::endl;
					std::cout << "+ Counter:\t[" << this->counter << "]\t\t:\t[" << (*this).counter << "]\t\t=\t";
					std::cout << "[" << typeid(this->counter).name() << "]\t:\t[" << typeid((*this).counter).name() << "]." << std::endl;
					std::cout << "+ PI Value:\t[" << this->PI << "]\t:\t[" << (*this).PI << "]\t=\t";
					std::cout << "[" << typeid(this->PI).name() << "]\t:\t[" << typeid((*this).PI).name() << "]." << std::endl;
					std::cout << "+ Diameter:\t[" << (*this).radius * V_TWO<T> << "]\t\t:\t[" << this->radius * V_TWO<T> << "]." << std::endl;
					std::cout << "+ Radius:\t[" << this->radius << "]\t\t:\t[" << (*this).radius << "]\t\t=\t";
					std::cout << "[" << typeid(this->radius).name() << "]\t:\t[" << typeid((*this).radius).name() << "]." << std::endl;
					std::cout << "+ Area:\t\t[" << this->getArea() << "]\t:\t[" << (*this).getArea() << "]." << std::endl;
					std::cout << "+ Perimeter:\t[" << this->getPerimeter() << "]\t:\t[" << (*this).getPerimeter() << "]." << std::endl << std::endl;
				}

			virtual void watch() const
				{
					std::cout << "Specific information about the 'Circle' object." << std::endl;
					std::cout << "(ID = [" << this->id << "], ";
					std::cout << "PI = [" << this->PI << "], ";
					std::cout << "Diameter = [" << (*this).radius * V_TWO<T> << "], ";
					std::cout << "Radius = [" << this->radius << "], ";
					std::cout << "Counter = [" << this->counter << "])." << std::endl;
					std::cout << "(Area = [" << this->getArea() << "], ";
					std::cout << "Perimeter = [" << this->getPerimeter() << "])." << std::endl << std::endl;
				}

			template <typename U>
			friend void displayResults (const Circle<U> *const &circle);

			using value_type = T;

			virtual ~Circle()					{counter--;}
	};

/* Initialization of the static accounting variable of the 'Circle' class. */
template <typename T>
std::size_t Circle<T>::counter = V_ZERO<std::size_t>;

/* Circle Class. Base Class. Cylinder Class. Derived Class.*/
template <typename T>
class Cylinder final : public Circle<T>
	{
		static_assert(std::is_arithmetic<T>::value, "Cylinder type 'T' requires an arithmetic type!");

		private:
			Circle<T> base;
			T height {V_ZERO<T>};

			friend std::istream &operator>> (std::istream& in, Cylinder<T> &cylinder)
				{cylinder.capture(); return in;}
			friend std::ostream& operator<< (std::ostream &out, const Cylinder<T>& cylinder)
				{cylinder.print(); return out;}

		public:
			Cylinder() : Circle<T>(V_ZERO<T>, V_ZERO<T>), height(V_ZERO<T>)
				{this->capture();}
			Cylinder(const T &_height) : Circle<T>(V_ZERO<T>, V_ZERO<T>), height(_height)
				{}
			Cylinder(const T &_height, const T &_radius) : Circle<T>(_radius), height(_height)
				{}
			Cylinder(const int &_id, const T &_height, const T &_radius) : Circle<T>(_id, _radius), height(_height)
				{}

			Cylinder(const Circle<T>& circle) : Circle<T>(circle.getRadius()), height(V_ZERO<T>)
				{}
			Cylinder(const Circle<T>& circle, const T& _height) : Circle<T>(circle.getRadius()), height(_height)
				{}
			Cylinder(const int& _id, const Circle<T>& circle, const T& _height) : Circle<T>(_id, circle.getRadius()), height(_height)
				{}

			Cylinder(const Cylinder<T>& cylinder) : Circle<T>(cylinder.getId(), cylinder.getRadius()), height(cylinder.getHeight())
				{};
			Cylinder(Cylinder<T>&& cylinder) : Circle<T>(cylinder.getId(), cylinder.getRadius()), height(cylinder.getHeight())
				{cylinder.reset();}

			Cylinder<T>& operator=(const T& _height)
				{(*this).height = _height; return *this;}
			Cylinder<T>& operator=(const Cylinder<T>& cylinder)
				{
					if (this != &cylinder)
						this->copy(cylinder);

					return *this;
				}
			Cylinder<T>& operator=(Cylinder<T>&& cylinder)
				{
					if (this != &cylinder)
						{
							(*this).copy(cylinder);
							cylinder.reset();
						}

					return *this;
				}

			Cylinder<T>& operator()()
				{
					std::cout << "Show the current values ​​of a 'Cylinder' object." << std::endl;
					this->see(); this->view(); this->watch(); return *this;
				}

			const T operator[](const T& index) const
				{
					return (index) ? Circle<T>::getRadius() : (*this).height;
				}

			Cylinder<T> operator+()	const
				{return *this;}
			Cylinder<T> operator+(const Cylinder<T>& cylinder) const
				{return Cylinder<T>((*this).height + cylinder.height, (*this).getRadius() + cylinder.getRadius());}
			Cylinder<T> operator+(const T& value) const
				{return Cylinder<T>((*this).height + value, (*this).getRadius() + value);}
			Cylinder<T>& operator+=(const Cylinder<T>& cylinder)
				{this->height += cylinder.height; (*this).getRadius() += cylinder.getRadius(); return *this;}
			Cylinder<T>& operator+=(const T& value)
				{this->height += value; this->getRadius() += value; return *this;}

			Cylinder<T>& operator++()		{++this->height; ++this->getRadius(); return *this;}
			Cylinder<T> operator++(int)		{const Cylinder<T> cylinder {*this}; (*this).height++; (*this).getRadius()++; return cylinder;}
			Cylinder<T>& operator--()		{--(*this).height; --(*this).getRadius(); return *this;}
			Cylinder<T> operator--(int)		{const Cylinder<T> cylinder {*this}; this->height--; this->getRadius()++; return cylinder;}

			Cylinder<T> operator-()	const
				{return Cylinder<T>(-(*this).height, -(*this).getRadius());}
			Cylinder<T> operator-(const Cylinder<T>& cylinder) const
				{return Cylinder<T>((*this).height - cylinder.height, (*this).getRadius() - cylinder.getRadius());}
			Cylinder<T> operator-(const T& value) const
				{return Cylinder<T>((*this).height - value, (*this).getRadius() - value);}
			Cylinder<T>& operator-=(const Cylinder<T>& cylinder)
				{this->height -= cylinder.height; (*this).getRadius() -= cylinder.getRadius(); return *this;}
			Cylinder<T>& operator-=(const T& value)
				{this->height -= value; (*this).getRadius() -= value; return *this;}

			Cylinder<T> operator*(const Cylinder<T>& cylinder) const
				{return Cylinder<T>((*this).height * cylinder.height, (*this).getRadius() * cylinder.getRadius());}
			Cylinder<T> operator*(const T& value) const
				{return Cylinder<T>(this->height() * value, this->getRadius() * value);}
			Cylinder<T>& operator*=(const Cylinder<T>& cylinder)
				{(*this).height *= cylinder.height; (*this).getRadius() *= cylinder.getRadius(); return *this;}
			Cylinder<T>& operator*=(const T& value)
				{this->height *= value; this->getRadius() *= value; return *this;}

			Cylinder<T> operator/(const Cylinder<T>& cylinder) const
				{
					Cylinder<T> object_cylinder(cylinder.height, cylinder.getRadius());
					object_cylinder.height = (cylinder.height) ? (*this).height / cylinder.height : V_ZERO<T>;
					object_cylinder.getRadius() = (cylinder.getRadius()) ? (*this).getRadius() / cylinder.getRadius() : V_ZERO<T>;
					return object_cylinder;
				}
			Cylinder<T> operator/(const T& value) const
				{
					Cylinder<T> object_cylinder((*this).height, (*this).getRadius());
					object_cylinder.height = (value) ? this->height() / value : V_ZERO<T>;
					object_cylinder.getRadius() = (value) ? this->getRadius() / value : V_ZERO<T>;
					return object_cylinder;
				}
			Cylinder<T>& operator/=(const Cylinder<T>& cylinder)
				{
					(*this).height = (cylinder.height) ? this->height / cylinder.height : V_ZERO<T>;
					(*this).getRadius() = (cylinder.getRadius()) ? this->getRadius() / cylinder.getRadius() : V_ZERO<T>;
					return *this;
				}
			Cylinder<T>& operator/=(const T& value)
				{
					this->height = (value) ? (*this).height / value : V_ZERO<T>;
					this->getRadius() = (value) ? (*this).getRadius() / value : V_ZERO<T>;
					return *this;
				}

			Cylinder<T> operator%(const Cylinder<T>& cylinder) const
				{
					Cylinder<T> object_cylinder(cylinder.height, cylinder.getRadius());
					object_cylinder.height = (cylinder.height) ? static_cast<int>((*this).height) % static_cast<int>(cylinder.height) : V_ZERO<T>;
					object_cylinder.getRadius() = (cylinder.getRadius()) ? static_cast<int>((*this).getRadius()) % static_cast<int>(cylinder.getRadius()) : V_ZERO<T>;
					return object_cylinder;
				}
			Cylinder<T> operator%(const T& value) const
				{
					Cylinder<T> object_cylinder((*this).height, (*this).getRadius());
					object_cylinder.height = (value) ? static_cast<int>(this->height) % static_cast<int>(value) : V_ZERO<T>;
					object_cylinder.getRadius() = (value) ? static_cast<int>(this->getRadius()) % static_cast<int>(value) : V_ZERO<T>;
					return object_cylinder;
				}
			Cylinder<T>& operator%=(const Cylinder<T>& cylinder)
				{
					(*this).height = (cylinder.height) ? static_cast<int>(this->height) % static_cast<int>(cylinder.height) : V_ZERO<T>;
					(*this).getRadius() = (cylinder.getRadius()) ? static_cast<int>(this->getRadius()) % static_cast<int>(cylinder.getRadius()) : V_ZERO<T>;
					return *this;
				}
			Cylinder<T>& operator%=(const T& value)
				{
					this->height = (value) ? static_cast<int>((*this).height) % static_cast<int>(value) : V_ZERO<T>;
					this->getRadius() = (value) ? static_cast<int>((*this).getRadius()) % static_cast<int>(value) : V_ZERO<T>;
					return *this;
				}

			bool operator!=(const Cylinder<T>& cylinder) const
				{return ((this->getId() != cylinder.getId()) || (this->getPI() != cylinder.getPI()) || (this->getRadius() != cylinder.getRadius()) || (this->height != cylinder.height));}
			bool operator==(const Cylinder<T>& cylinder) const
				{return ((this->getId() == cylinder.getId()) && (this->getPI() == cylinder.getPI()) || (this->getRadius() == cylinder.getRadius()) && (this->height == cylinder.height));}
			bool operator>(const Cylinder<T>& cylinder) const
				{return ((*this).height > cylinder.height);}
			bool operator>=(const Cylinder<T>& cylinder) const
				{return ((*this).height >= cylinder.height);}
			bool operator<(const Cylinder<T>& cylinder) const
				{return ((*this).height < cylinder.height);}
			bool operator<=(const Cylinder<T>& cylinder) const
				{return ((*this).height <= cylinder.height);}

			const T operator>>(Cylinder<T>& cylinder) const
				{cylinder.height = this->height; cylinder.setRadius((*this).getRadius()); return this->height;}
			const T operator>>(T& value) const
				{value = this->height; return this->height;}
			Cylinder<T>& operator<<(const Cylinder<T>& cylinder)
				{(*this).height = cylinder.height; (*this).setRadius(cylinder.getRadius()); return *this;}
			Cylinder<T>& operator<<(const T& _height)
				{(*this).height = _height; return *this;}

			operator T() const
				{
					return (std::is_integral<T>::value) ? Circle<T>::getId() :
					(std::is_floating_point<T>::value) ? this->height : V_ZERO<T>;
				}

			void capture() override
				{
					Circle<T>::capture();

					std::cout << "Capture of the height of the 'Cylinder' object." << std::endl;

					std::cout << "+ Enter the desired height: ";
					try{(*this).height = (*this).enter_a_data(&this->height);}
					catch(const std::exception& e)
					{std::cout << "Exception: [" << e.what() << "]." << std::endl;}
				}

			template <typename C = T>
			const Cylinder<C> convert() const
				{
					Cylinder<C> converted_cylinder(V_ZERO<T>);
					converted_cylinder.height = static_cast<C>(this->height);
					converted_cylinder.setRadius(static_cast<C>(this->getRadius()));
					return converted_cylinder;
				}

			template <typename C = T>
			const Cylinder<C> convert(const Cylinder<T>& cylinder) const
				{
					Cylinder<C> converted_cylinder(V_ZERO<T>);
					converted_cylinder.height = static_cast<C>(cylinder.height);
					converted_cylinder.getRadius() = static_cast<C>(cylinder.getRadius());
					return converted_cylinder;
				}

			Cylinder<T>& copy(const Cylinder<T>& cylinder)
				{
					if (this != &cylinder)
						{
							(*this).height = cylinder.height;
							Circle<T>::setRadius(cylinder.getRadius());
						}

					return *this;
				}
			Cylinder<T>& copy(const Circle<T>& circle) override
				{	if (this != &circle)
						this->getRadius() = circle.getRadius();

					return *this;
				}

			const T& getHeight() const		{return (*this).height;}
			T& getHeight()				{return this->height;}

			template <typename U = T>
			typename std::enable_if<std::is_floating_point<T>::value, U>::type
			getValue()				{return this->height;}

			template <typename U = T>
			typename std::enable_if<std::is_integral<T>::value, U>::type
			getValue()				{return Circle<T>::getId();}

			const T getVolume() const		{return static_cast<T>(this->getArea() * this->height);}

			void explore() override
				{std::cout << *this << std::endl; std::cin >> *this; std::cout << *this << std::endl;}

			bool isitme(const Cylinder<T>& cylinder) const
				{return (this == &cylinder);};
			bool isitme(const Circle<T>& circle) const override
				{return (this == &circle);};

			Cylinder<T>& move(Cylinder<T>&& cylinder)
				{
					if (this != &cylinder)
						{
							this->copy(cylinder);
							cylinder.reset();
						}

					return *this;
				}
			Cylinder<T>& move(Circle<T>&& circle) override
				{
					if (this != &circle)
						{
							(*this).copy(circle);
							circle.reset();
						}

					return *this;
				}

			void print() const override
				{
					std::cout << "Display the current values ​​of a 'Cylinder' object." << std::endl;
					(*this).see(); (*this).view(); (*this).watch();
					Circle<T>::print();
				}

			void reset() override
				{(*this).height = this->getRadius() = V_ZERO<T>;}

			void see() const override
				{
					std::cout << "Brief information about the object 'Cylinder'." << std::endl;
					std::cout << "+ Height:\t[" << (*this).height << "]." << std::endl;
					std::cout << "+ Volume:\t[" << (*this).getVolume() << "]." << std::endl << std::endl;
					Circle<T>::see();
				}

			void setHeight(const T& _height = V_ZERO<T>)	{this->height = _height;}
			void setHeightRadius(const T& _height = V_ZERO<T>, const T& _radius = V_ZERO<T>)
				{this->height = _height; this->getRadius() = _radius;}

			void swap()
				{T temp = this->height; this->getHeight() = this->getRadius(); this->setRadius(temp);}

			void view() const override
				{
					std::cout << "Extended information about the 'Cylinder' object." << std::endl;
					std::cout << "+ Height:\t[" << this->height << "]\t\t:\t[" << (*this).height << "]\t=\t";
					std::cout << "[" << typeid(this->height).name() << "]\t:\t[" << typeid((*this).height).name() << "]." << std::endl;
					std::cout << "+ Volume:\t[" << this->getVolume() << "]\t:\t[" << (*this).getVolume() << "]." << std::endl << std::endl;
					Circle<T>::view();
				}

			void watch() const override
				{
					std::cout << "Specific information about the 'Cylinder' object." << std::endl;
					std::cout << "(Height = [" << this->height << "], ";
					std::cout << "Volume = [" << this->getVolume() << "])." << std::endl << std::endl;
					Circle<T>::watch();
				}

			template <typename U>
			friend void displayResults (const Circle<U> *const &circle);

			~Cylinder() = default;
	};

/* A friend function displays the brief values ​​of both a base 'Circle' class and a derived 'Cylinder' class. */
template <typename U>
void displayResults (const Circle<U> *const &circle)
	{
		std::cout << std::endl << "'Circle' Base Class Information." << std::endl;

		std::cout << "[" << (*circle).counter << ", "
			  << (*circle).id << ", " << (*circle).PI << ", " << (*circle).radius << ", "
			  << (*circle).getArea() << ", " << (*circle).getPerimeter() << "]." << std::endl;

		if (const Cylinder<U> *const cylinder = dynamic_cast<const Cylinder<U> *const>(circle))
			{
				std::cout << std::endl << "'Cylinder' Derived Class Information." << std::endl;
				std::cout << "{" << (*cylinder).height << ", " << (*cylinder).getVolume() << "}." << std::endl;
			}
	}

//Main function.
int main ()
	{
		/* Preliminary working variables. */
		std::size_t quantity {V_ZERO<size_t>};
		Circle<double>::value_type height = {V_ZERO<double>}, radius(V_ZERO<double>);

		/* Initial header messages. */
		std::cout << "Creating 'Circle' objects on an array." << std::endl;
		std::cout << "How many 'Circle' do you want to create? : ";
		quantity = Circle<size_t>::enter_a_value(&quantity);

		/* The dynamic array of pointers to objects of type 'Circle' is created. */
		Circle<double> **array_Circle = new Circle<double>* [quantity];

		/* Each object of type 'Circle' is created and stored in an array of pointers of the same type. */
		for (std::size_t idx {V_ZERO<std::size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "'Cylinder' #: [" << idx + V_ONE<std::size_t> << "] of: [" << quantity << "]." << std::endl;

				std::cout << "Radius = ";
				try {radius = Circle<double>::enter_a_value(&radius);}
				catch (const std::exception& e)
				{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

				std::cout << "Height = ";
				try {height = Circle<double>::enter_a_value(&height);}
				catch (const std::exception& e)
				{std::cout << "Exception: [" << e.what() << "]." << std::endl;}

				array_Circle[idx] = new Cylinder<double>(static_cast<int>(idx) + V_ONE<int>, height, radius);

				std::cout << std::endl << "'Cylinder' object created and assigned of 'Circle' type." << std::endl;
				std::cout << "+ Radius:\t[" << static_cast<double>(*array_Circle[idx]) << "]." << std::endl;
				std::cout << "+ Values:\tId: [" << array_Circle[idx]->getId() << "].\t(Radius = [" << (*array_Circle[idx]).getRadius() << "])." << std::endl;
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				if (Circle<double>* my_Circle = dynamic_cast<Circle<double>*>(*(array_Circle + idx)))
					{
						std::cout << std::endl << "Convert a 'Cylinder' object to 'Circle' type." << std::endl;
						std::cout << "+ Radius:\t[" << static_cast<double>(*my_Circle) << "]." << std::endl;
						std::cout << "+ Circle:\t[" << my_Circle->getValue() << "]." << std::endl;
						Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
					}

				if (Cylinder<double> *my_Cylinder = dynamic_cast<Cylinder<double>*>(array_Circle[idx]))
					{
						std::cout << std::endl << "Convert a 'Cylinder' object to 'Cylinder' type." << std::endl;
						std::cout << "* Height:\t{" << (*my_Cylinder).getHeight() << "}." << std::endl;
						std::cout << "+ Height:\t[" << static_cast<double>(*my_Cylinder) << "]." << std::endl;
						std::cout << "+ Cylinder:\t[" << my_Cylinder->getValue() << "]." << std::endl;
						Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
					}

				std::cout << "+ Circle:\t[" << array_Circle[idx]->getValue() << "]." << std::endl;
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				std::cout << "+ Is it me?:\t[" << std::boolalpha << array_Circle[idx]->isitme(*array_Circle[idx]) << "]." << std::endl;
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* An internal method of the 'Circle' object is used to display the assigned values. */
		std::cout << std::endl << "Enlarged printout of information for a 'Circle' class." << std::endl;
		for (std::size_t idx {V_ZERO<std::size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "'Circle' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				array_Circle[idx]->print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* New values ​​are reassigned and captured to created objects of type 'Point2D' */
		std::cout << std::endl << "Capturing and modifying new values ​​to a 'Circle' class." << std::endl;
		for (std::size_t idx {V_ZERO<std::size_t>}; idx < quantity; idx++)
			{
				std::cout << std::endl << "Recapturing the information of a 'Circle' class." << std::endl;
				std::cout << std::endl << "'Circle' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				std::cin >> *(*(array_Circle + idx));
				std::cout << *array_Circle[idx];
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
			}

		/* Using the overloaded increment and decrement operators in the 'Circle' class. */
		std::cout << std::endl << "Increment and decrement the values ​​of the 'Circle' class." << std::endl;
		for (std::size_t idx {V_ZERO<std::size_t>}; idx < quantity; idx++)
			{
				/* Different nomenclatures with pointer notation and array notation. */
				std::cout << std::endl << "'Circle' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;
				array_Circle[idx]->print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Increase the radius of the 'Circle' object. */
				std::cout << std::endl << "Increase the radius of the 'Circle' object." << std::endl;
				(*array_Circle[idx])++;
				(*array_Circle[idx]).print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Initial exchange of values. */
				std::cout << std::endl << "Initial exchange of values." << std::endl;

				if (Cylinder<double>* my_cylinder = dynamic_cast<Cylinder<double>*>(array_Circle[idx]))
					(*my_cylinder).swap();

				array_Circle[idx]->print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Final exchange of values. */
				std::cout << std::endl << "Final exchange of values." << std::endl;
				if (Cylinder<double>* my_cylinder = dynamic_cast<Cylinder<double>*>(array_Circle[idx]))
					my_cylinder->swap();

				(*array_Circle[idx]).print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Decrease the radius of the 'Circle' object. */
				std::cout << std::endl << "Decrease the radius of the 'Circle' object." << std::endl;
				(*array_Circle[idx])--;
				(*array_Circle[idx]).print();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Increase the radius of the 'Circle' object. */
				std::cout << std::endl << "Increase the radius of the 'Circle' object." << std::endl;
				(*(*(array_Circle + idx)))++;
				(*(*(array_Circle + idx))).see();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Decrease the radius of the 'Circle' object. */
				std::cout << std::endl << "Decrease the radius of the 'Circle' object." << std::endl;
				(*(*(array_Circle + idx)))--;
				(*(*(array_Circle + idx))).see();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* A friend function displays a base 'Circle' class and a derived 'Cylinder' class. */
				displayResults<double>(array_Circle[idx]);
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Various ways to call methods on an array of object pointers (pointer of pointers). */
				std::cout << std::endl << "Initialize the radius of the 'Circle' object." << std::endl;
				array_Circle[idx]->reset();
				(*array_Circle[idx]).reset();
				(*(array_Circle + idx))->reset();
				(*(*(array_Circle + idx))).reset();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Observing initialized values ​​of the 'Circle' object. */
				std::cout << std::endl << "Observing initialized values ​​of the 'Circle' object." << std::endl;
				array_Circle[idx]->watch();
				(*array_Circle[idx]).watch();
				(*(array_Circle + idx))->watch();
				(*(*(array_Circle + idx))).watch();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

				/* Calling in various ways to an overloaded operator. */
				std::cout << std::endl << "Displaying information about the 'Circle' object." << std::endl;
				(*array_Circle[idx])();
				(*(*(array_Circle + idx)))();
				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
		}

		/* All dynamically created instances of objects of type 'Circle' are purged. */
		std::cout << std::endl << "Clearing 'Circle' objects..." << std::endl;
		for (std::size_t idx {V_ZERO<std::size_t>}; idx < quantity; idx++)
			{
				std::cout << "Deleting object 'Circle' #: [" << idx + V_ONE<size_t> << "] of: [" << quantity << "]." << std::endl;

				delete *(array_Circle + idx);
				array_Circle[idx] = nullptr;

				Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");
			}

                /* Deleting the array of pointer objects of type 'Circle'. */
		std::cout << "Deleting the array of pointers of type 'Circle'..." << std::endl;
		delete [] array_Circle;
		array_Circle = nullptr;
		Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

		/* Final program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		Circle<double>::enter_a_pause("\nPress the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
