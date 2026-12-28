/* The purpose of this program is to remove a specified element from
   a list of unique smart pointers, and it readjusts both the list and its iterator. */

/* Standard Work Libraries. */
#include <algorithm>
#include <iostream>
#include <limits>
#include <list>
#include <memory>

/* Symbolic Work Constants. */
template <typename T>
constexpr T CARRIAGE_RETURN	{static_cast<T>('\n')};
template <typename T>
constexpr T V_ZERO		{static_cast<T>(0)};

class A {};	//Void class.

/* Function to take breaks when strictly necessary. */
void enter_a_pause(const std::string& str_Message)
	{
		std::cout << str_Message;
		std::cin.clear();
		std::cin.get();
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), CARRIAGE_RETURN<char>);
	}

//Main function.
int main()
	{
		/* Preliminary Working Variables. */
		std::size_t szt_counter {};
		std::list<std::unique_ptr<A>> my_List {};
		std::unique_ptr<A> u_ptr_a {std::make_unique<A>()};
		std::unique_ptr<A> u_ptr_b {std::make_unique<A>()};
		std::unique_ptr<A> u_ptr_c {std::make_unique<A>()};

		A* p_target = u_ptr_b.get();	//Manual assignment of the item to be deleted from the list.

		/* Store unique smart pointers using move semantics. */
		my_List.emplace_back(std::move(u_ptr_a));
		my_List.emplace_back(std::move(u_ptr_b));
		my_List.emplace_back(std::move(u_ptr_c));

		/* Initial presentation headers. */
		std::cout << "List & Smart Pointers Example." << std::endl;
		std::cout << "+ Size: [" << my_List.size() << "]." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		/* Dump the stored memory addresses along with the objects they point to. */
		szt_counter = V_ZERO<size_t>;
		std::cout << std::endl << "Old list of smart pointers." << std::endl;
		for (std::list<std::unique_ptr<A>>::const_iterator itc_my_List {std::cbegin(my_List)}; itc_my_List != std::cend(my_List); ++itc_my_List)
			std::cout << "#: [" << szt_counter++ << "] = {" << (*itc_my_List).get() << "}." << std::endl;

		std::cout << "[" << szt_counter << "] Output results generated." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		/* Calculate the position of the element to be removed from the list of unique smart pointers. */
		std::list<std::unique_ptr<A>>::const_iterator itc_my_List = std::find_if(my_List.cbegin(), my_List.cend(),
			[p_target](const std::unique_ptr<A>& u_ptr){return u_ptr.get() == p_target;});

		/* If it returns a valid position, the element is removed from the list and its iterator is revalidated. */
		if (itc_my_List != my_List.cend()) itc_my_List = my_List.erase(itc_my_List);

		/* Initial presentation headers. */
		std::cout << std::endl << "List & Smart Pointers Example." << std::endl;
		std::cout << "+ Size: [" << my_List.size() << "]." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		/* Dump the stored memory addresses along with the objects they point to. */
		szt_counter = V_ZERO<size_t>;
		std::cout << std::endl << "New list of smart pointers." << std::endl;
		for (const std::unique_ptr<A>& u_ptr : my_List)
			std::cout << "#: [" << szt_counter++ << "] = {" << u_ptr.get() << "}." << std::endl;

		std::cout << "[" << szt_counter << "] Output results generated." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		/* Program termination messages. */
		std::cout << std::endl << "Done!" << std::endl;
		std::cout << "This program has ended." << std::endl;
		enter_a_pause("Press the ENTER key to continue...");

		return EXIT_SUCCESS;
	}
