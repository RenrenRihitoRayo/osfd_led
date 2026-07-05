#include <avr/io.h>
#include <util/delay.h>

// OSFD/LED/Arduino syscalls
// syscall 1: select_pin
void select_pin(uint8_t pin) {
    if(pin < 8) DDRD |= (1 << pin);        // pins 0-7
    else if(pin < 14) DDRB |= (1 << (pin-8)); // pins 8-13
}

// syscall 2: toggle_pin
void toggle_pin(uint8_t pin) {
    if(pin < 8) PIND = (1 << pin);         // toggle by writing 1
    else if(pin < 14) PINB = (1 << (pin-8));
}

// helper: spell in morse
void delay_ms(int ms) { while(ms--) _delay_ms(1); }

void blink_dot() { toggle_pin(13); delay_ms(200); toggle_pin(13); delay_ms(200); }
void blink_dash() { toggle_pin(13); delay_ms(600); toggle_pin(13); delay_ms(200); }
void letter_space() { delay_ms(600); }

void spell_led(const char* msg) {
    select_pin(13); // Arduino built-in LED
    while(*msg) {
        if(*msg == 'L') { blink_dot(); blink_dash(); blink_dot(); blink_dot(); }
        if(*msg == 'O') { blink_dash(); blink_dash(); blink_dash(); }
        if(*msg == ' ') letter_space();
        letter_space();
        msg++;
    }
}

int main() {
    // OS boot message
    spell_led("LOL DIS IS AN OS");
    
    // OS idle loop. Peak scheduler
    while(1) {
        toggle_pin(13);
        delay_ms(1000);
    }
    return 0; // we never return
}