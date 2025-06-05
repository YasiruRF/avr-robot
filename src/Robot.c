#include "Robot.h"

uint8_t sensor_read(uint16_t *sensor_value, uint8_t *distance);
void servo_setup();

int main(void)
{
  serial0_init();
  serial2_init();
  milliseconds_init();
  adc_init();
  _delay_ms(20);

  char buffer[50]; 

  uint32_t current_ms = 0;
  uint32_t last_send_ms = 0;

  uint8_t databyte1 = 0;
  uint8_t databyte2 = 0;
  uint8_t databyte3 = 1; // Constant byte to be sent

  uint16_t sensor_value = 0;
  uint8_t distance = 0;

  uint32_t joystickX = 0;
  int dutyCycle = 0;

  servo_setup();

  while (1)
  {
    current_ms = milliseconds_now();

    // === Receiving Section ===
    if (serial2_available())
    {
      uint8_t recv_buffer[1];
      serial2_get_data(recv_buffer, 1);

      uint8_t low_byte = recv_buffer[0];
      joystickX = low_byte * 4;

      sprintf(buffer, "X: %lu\r\nSensor: %u\r\n", joystickX, adc_read(1)/4);
      for (int i = 0; buffer[i] != '\0'; i++)
      {
        serial0_write_byte(buffer[i]);
      }

      dutyCycle = 0.978 * joystickX + 1000;
      OCR1A = dutyCycle;
    }

    // === Sending Section ===
    if ((current_ms - last_send_ms) >= 50)
    {
      databyte1 = sensor_read(&sensor_value, &distance);
      databyte2 = adc_read(1) / 4;
      databyte3 = 1; // constant

      serial2_write_bytes(3, databyte1, databyte2, databyte3);

      last_send_ms = current_ms;
    }
  }

  return 1;
}

// Sensor read function
uint8_t sensor_read(uint16_t *sensor_value, uint8_t *distance)
{
  *sensor_value = adc_read(0);

  float distance_float = (-0.04 * (*sensor_value)) + 14.9;

  if (distance_float < 0)
    *distance = 0;
  else if (distance_float > 255)
    *distance = 255;
  else
    *distance = (uint8_t)distance_float;

  return *distance;
}

// Servo setup
void servo_setup()
{
  DDRB |= (1 << PB5);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1A |= (1 << WGM11);
  TCCR1B |= (1 << WGM13);

  TCCR1A |= (1 << COM1A1);
  TCCR1A &= ~(1 << COM1A0);

  TCCR1B |= (1 << CS11);

  ICR1 = 20000;
  OCR1A = 1500;
}
