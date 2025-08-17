#include <avr/io.h>
#include <util/delay.h>

void setup_pwm()
{
    DDRD |= (1 << PD3) | (1 << PD5); //Таймеры 2 и 0
    DDRB |= (1 << PB2); //Таймер 1

    // Инициализация таймера 0
    TCCR0A |= (1 << COM0B1) | (1 << WGM00) | (1 << WGM01);
    TCCR0B |= (1 << CS01);

    // Инициализация таймера 1
    TCCR1A |= (1 << COM1B1) | (1 << WGM10);
    TCCR1B |= (1 << WGM12) | (1 << CS11);

    // Инициализация таймера 2
    TCCR2A |= (1 << COM2B1) | (1 << WGM20) | (1 << WGM21);
    TCCR2B |= (1 << CS21);
}

void set_color(uint8_t r, uint8_t g, uint8_t b)
{
    OCR0B = r; // Красный (PD5)
    OCR1B = g; // Зелёный (PB2)
    OCR2B = b; // Синий (PD3)
}

void rainbow()
{
    uint8_t r = 255, g = 0, b = 0;

    // Красный → Жёлтый
    for (g = 0; g < 255; g++) {
        set_color(r, g, b);
        _delay_ms(10);
    }

    // Жёлтый → Зелёный
    for (r = 255; r > 0; r--) {
        set_color(r, g, b);
        _delay_ms(10);
    }

    // Зелёный → Голубой
    for (b = 0; b < 255; b++) {
        set_color(r, g, b);
        _delay_ms(10);
    }

    // Голубой → Синий
    for (g = 255; g > 0; g--) {
        set_color(r, g, b);
        _delay_ms(10);
    }

    // Синий → Пурпурный
    for (r = 0; r < 255; r++) {
        set_color(r, g, b);
        _delay_ms(10);
    }

    // Пурпурный → Красный
    for (b = 255; b > 0; b--) {
        set_color(r, g, b);
        _delay_ms(10);
    }
}

int main()
{

    setup_pwm();

    while (1)
    {
        rainbow();
    }
    
    return 0;
}