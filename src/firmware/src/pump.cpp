#include <Arduino.h>
#include <pump.h>

Pump::Pump(int pin)
	: pin(pin) {}  

void Pump::begin() {
	pinMode(pin, OUTPUT);
	
}

void Pump::on() {
	digitalWrite(pin, HIGH);
	
}

void Pump::off() {
	digitalWrite(pin, LOW);
	
}

