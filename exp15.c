#include <reg51.h>

void main(void) {
    unsigned char hexa = 0xCF; // Added hex value (0xCF = 207) and semicolon
    unsigned char hundreds, tens, units;
    
    ACC = hexa;
    B = 10;
    ACC = ACC / B;
    units = B; // Remainder = units digit (7)
    
    B = 10;
    ACC = ACC / B;
    tens = B;       // Remainder = tens digit (0)
    hundreds = ACC; // Quotient = hundreds digit (2)
    
    P0 = units;    // Port 0 displays units (0x07)
    P1 = tens;     // Port 1 displays tens (0x00)
    P2 = hundreds; // Port 2 displays hundreds (0x02)
    
    while (1); // Keep output stable
}
