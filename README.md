/*
 * Name: övningsprojekt
 * Author: Kervenbashy Charyev
 * Date: 2025-10-8
 * Description: This project uses a DS3231 RTC to measure time and temperature and displays the time on a 1306 OLED.
 * Temperature controls a 9g servo and a piezo buzzer, and triggers a relay for a DC motor with a propeller 
 * to cool down RTC and LED when a threshold is reached.
 * * Components:
 * - DS3231 RTC: time & temperature
 * - 1306 OLED: displays time, temperature, and warnings
 * - 9g Servo: mapped to temperature (pin 9)
 * - Piezo Buzzer: sounds when temperature >=26C (pin 10)
 * - DC Motor with Relay: turns on when temperature >=26C (relay pin 11)
 * - LED: visual warning (pin 8)
 * - Resistor 330 Ohm for buzzer
 * - LED RING: to show temp visually
 */
