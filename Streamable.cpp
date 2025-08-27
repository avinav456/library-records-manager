
#include "Streamable.h"
#include <iostream>

namespace sdds {

    std::ostream& operator<<(std::ostream& os, const Streamable& s) {
        if (s) {
            s.write(os);
        }

        return os;
    }

    std::istream& operator>>(std::istream& is, Streamable& s) {
        s.read(is);
        return is;
    }
} 