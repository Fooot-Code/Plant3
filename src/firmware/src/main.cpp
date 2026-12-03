#include <Arduino.h>
#include <pump.h>
#include <moistureSensor.h>

const int motorPin = 5;
Pump pump{motorPin};

const int moisturePin = A0;

const int dryValue = 677;
const int wetValue = 227; 

MoistureSensor mSensor{moisturePin, dryValue, wetValue};

const byte numChars = 32;
char receivedChars[numChars];
bool newData = false;

void setup() {
	Serial.begin(9600);
	mSensor.begin();
  Serial.println("------ Begin -------");
  
}

void loop() {
  int rawValue = mSensor.readSensor();
  Serial.print("High-res raw reading: ");
  Serial.println(rawValue);
  delay(1000);
}


void dataCheck() {
	char endMarker = '\n';
	char currentChar;
	static byte currentPos = 0;

  while (Serial.available() > 0) {
	currentChar = Serial.read();

	if (currentChar != endMarker) {
	  if (currentChar != '\r') {
		receivedChars[currentPos] = currentChar;
		currentPos++;

		if (currentPos >= numChars) {
		  currentPos = numChars - 1;
		}

	  }
	} 
	else {
	  receivedChars[currentPos] = '\0';
	  currentPos = 0;
	  newData = true;

	}
  }
}



// const byte numChars = 32;
// char receivedChars[numChars];
// boolean newData = false;

// unsigned long previousMillis = 0;
// const long sendInterval = 1000; // Send data every 1 second

// void setup() {
//   Serial.begin(9600);
//   pinMode(LED_BUILTIN, OUTPUT);
//   Serial.println("Ready. Send LED:1 or LED:0");
// }

// void loop() {
//   // 1. Continuously check for incoming bytes without blocking
//   receiveWithEndMarker();
  
//   // 2. Parse the message only when a full line has arrived
//   if (newData) {
//     parseData();
//     newData = false;
//   }

//   // 3. Periodically send outgoing data on a non-blocking timer
//   unsigned long currentMillis = millis();
//   if (currentMillis - previousMillis >= sendInterval) {
//     previousMillis = currentMillis;
//     sendSensorData();
//   }
// }

// void receiveWithEndMarker() {
//   static byte ndx = 0;
//   char endMarker = '\n';
//   char rc;

//   while (Serial.available() > 0 && newData == false) {
//     rc = Serial.read();

//     if (rc != endMarker) {
//       if (rc != '\r') { // Ignore carriage returns
//         receivedChars[ndx] = rc;
//         ndx++;
//         if (ndx >= numChars) {
//           ndx = numChars - 1; // Prevent buffer overflow
//         }
//       }
//     } else {
//       receivedChars[ndx] = '\0'; // Terminate the C-string
//       ndx = 0;
//       newData = true;
//     }
//   }
// }

// void parseData() {
//   if (strcmp(receivedChars, "LED:1") == 0) {
//     digitalWrite(LED_BUILTIN, HIGH);
//     Serial.println("ACK: LED ON");
//   } 
//   else if (strcmp(receivedChars, "LED:0") == 0) {
//     digitalWrite(LED_BUILTIN, LOW);
//     Serial.println("ACK: LED OFF");
//   } 
//   else {
//     Serial.print("Unknown command: ");
//     Serial.println(receivedChars);
//   }
// }

// void sendSensorData() {
//   int sensorValue = analogRead(A0);
//   Serial.print("SENSOR:");
//   Serial.println(sensorValue);
// }
