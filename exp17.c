#include <reg51.h>

void serial_ISR(void) interrupt 4 {
    if (RI) {
        P1 = SBUF; // Display ASCII value of received byte on Port 1
        RI = 0;    // Clear receive interrupt flag
    }
}

void main() {
    TMOD = 0x20; // Timer 1 Mode 2 (8-bit auto-reload)
    TH1  = 0xFD; // 9600 baud rate @ 11.0592 MHz
    SCON = 0x50; // UART Mode 1, 8-bit, REN enabled
    TR1  = 1;    // Start Timer 1
    ES   = 1;    // Enable serial interrupt
    EA   = 1;    
    
    while (1);   // Wait for interrupt
}
