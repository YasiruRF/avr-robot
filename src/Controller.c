#include "Controller.h"

int main(void)
{
  serial0_init(); // To print to PC
  serial2_init();
  milliseconds_init();
  adc_init();
  lcd_init();
  _delay_ms(20);

  uint32_t current_ms = 0;
  uint32_t last_send_ms = 0;

  uint8_t low_byte = 0;
  uint16_t joystickX = 0;

  uint8_t distance = 0;
  uint8_t ldr = 0;
  uint32_t ldr_analog = 0;
  uint8_t constant_byte = 0;

  char lcd_string[33] = {0};
  char serial_string[64] = {0};

  lcd_clrscr();
  lcd_goto(0);
  _delay_ms(20);

  while (1)
  {
    current_ms = milliseconds_now();

    // === Receiving section ===
    if (serial2_available())
    {
      uint8_t receivedData[3] = {0};
      serial2_get_data(receivedData, 3);

      distance = receivedData[0];
      ldr = receivedData[1];
      constant_byte = receivedData[2];
      ldr_analog = ldr * 4;

      // Print to PC via serial0
      sprintf(serial_string, "Byte1: %u, Byte2: %u, Byte3: %u\r\n", distance, ldr, constant_byte);
      serial0_print_string(serial_string);

      // LCD output
      lcd_clrscr();
      lcd_goto(0);

      if (distance < 2)
      {
        lcd_puts("Object too close");
      }
      else if (distance > 10)
      {
        lcd_puts("Object too far");
      }
      else
      {
        sprintf(lcd_string, "Distance: %ucm", distance);
        lcd_puts(lcd_string);
      }

      lcd_goto(0x40);
      sprintf(lcd_string, "LDR:%lu C:%u", ldr_analog, constant_byte);
      lcd_puts(lcd_string);

      // Print received constant byte via serial0
      sprintf(serial_string, "Received const: %u\r\n", constant_byte);
      serial0_print_string(serial_string);
    }

    // === Sending section ===
    if ((current_ms - last_send_ms) >= 50)
    {
      joystickX = adc_read(0);      // ADC channel 0
      low_byte = joystickX / 4;     // Convert 10-bit to 8-bit
      serial2_write_bytes(1, low_byte); // Send 1 byte
      last_send_ms = current_ms;
    }
  }

  return 1;
}
