#include <reg51.h>
#include <stdio.h>

void serial_ISR(void) interrupt 4 {
    char ch;
    if (RI) {
        RI = 0;    // Clear receive interrupt flag
        ch = SBUF; // Read received character
        // Simple direct write to SBUF to echo character back without calling printf in ISR
        SBUF = ch;
        while (!TI);
        TI = 0;
    }
}

void delay(void) {
    unsigned int i;
    for (i = 0; i < 50000; i++);
}

void main(void) {
    SCON = 0x50; // UART Mode 1, 8-bit, REN enabled
    TMOD = 0x20; // Timer 1 Mode 2 (8-bit auto-reload)
    TH1  = 0xFD; // 9600 baud rate @ 11.0592 MHz
    TR1  = 1;    // Start Timer 1
    IE   = 0x90; // EA=1, ES=1 (Enable serial interrupt)
    TI   = 1;    // Enable initial transmit
    
    while (1) {
        printf("Hello World\n");
        delay();
    }
}
