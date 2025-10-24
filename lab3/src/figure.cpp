#include "../include/figure.h"


ostream& operator<<(ostream& os, const Figure& fig) {
    fig.print(os); 
    return os;
}

istream& operator>>(istream& is, Figure& fig) {
    fig.read(is); 
    return is;
}

bool operator==(const Figure& a, const Figure& b) {
    return a.isEqual(b); 
}

bool operator!=(const Figure& a, const Figure& b) {
    return !(a == b);
}

