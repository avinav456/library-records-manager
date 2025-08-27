

#ifndef SENECA_STREAMABLE_H__
#define SENECA_STREAMABLE_H__

#include <iostream>

namespace sdds {

	class Streamable {

	public:
		virtual std::ostream& write(std::ostream& os = std::cout) const = 0;

		virtual std::istream& read(std::istream& is = std::cin) = 0;

		virtual bool conIO(std::ios& io) const = 0;

		virtual operator bool() const = 0;

		~Streamable() {}
	};

	std::ostream& operator<<(std::ostream& os, const Streamable& s);

	std::istream& operator>>(std::istream& is, Streamable& s);

} 

#endif