#include <Wire.h> // Library for I2C communication, used by the MPU6050 sensor and the LCD
#include <Adafruit_Sensor.h> //Base library for Adafruit sensors, required for MPU6050
#include <Adafruit_MPU6050.h> // Library for interfacing with the MPU6050 accelerometer/gyroscope sensor.
#include <LiquidCrystal_I2C.h> // Library for controlling the I2C LCD display

LiquidCrystal_I2C lcd(0x27, 16, 2); // Object for the 16x2 I2C LCD display, initialized with address 0x27
Adafruit_MPU6050 mpu; // Object to interact with the MPU6050 sensor.
const int buzzerPin = 8; // Pin 8, used to control the buzzer for audible alerts.
const int ledPin = 13; // Pin 13, used to control the LED for visual alerts.
const float threshold = 3.5; 

void setup() { // function runs, once the Arduino starts
  Serial.begin(9600); //Initializing serial communication at 9600 baud rate for debugging

  //setting the led and buzzer Pin as output pin
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  lcd.begin(16, 2); //Intializing the 16X2 LCD 
  lcd.backlight();  // Turns on the LCD backlight
  lcd.setCursor(0, 0);  //Setting the cursor to first column first row
  lcd.print("System Restarting..."); 

  //Attempts to initialize the MPU6050 if it fails the it'll run into an infinite loop until the condition becomes false.
  if (!mpu.begin()) {
    Serial.println("********** FAILED TO FIND THE MPU6050! ***********");
    lcd.setCursor(0, 0);
    lcd.print("************ SENSOR ERROR ! ************");
    while (1);
  }
  
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G); // Setting accelerometer range to ±8g (where g = 9.81 m/s^2)
  Serial.println("System Ready");
  lcd.clear();
  lcd.print("System OK");

  // 1 second delay to show the message
  delay(1000);
}

void loop() {
  //variables to store acceleration, gyroscope and temperature;
  sensors_event_t a, g, temp;

  // retrieving real-time data frmo the MPU6050 for the acceleration, gyroscope and temperature
  mpu.getEvent(&a, &g, &temp);
  
  // calculating total accelaration using pythagos theorem sqrt(x^2+y^2+z^2) for x, y, z accelaration components

  float accelerationMagnitude = sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2));

  //Subtracting gravity (9.81 m/s^2) and taking absolute value to get adjusted acceleration

  float adjustedAcceleration = abs(accelerationMagnitude - 9.81);

  //display accelartion value on serial monitor
  Serial.print("Acceleration: ");
  Serial.print(adjustedAcceleration);
  Serial.println(" m/s^2");

// display accelaration value on LCD display
  lcd.setCursor(0, 1);
  lcd.print("Accelaration:");
  lcd.print(adjustedAcceleration);
  lcd.print("m/s^2");

   //code to executes if accelaration value is greater than threshold
  if (adjustedAcceleration > threshold) { //checks if acceleration value is greater then threshold
    digitalWrite(ledPin, HIGH); // LED On
    digitalWrite(buzzerPin, HIGH); // Activate Buzzer
    Serial.println("Earthquake Detected!");
    lcd.setCursor(0, 0);
    lcd.print("Quake Detected! ");
    delay(500);
    digitalWrite(buzzerPin, LOW);
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println("No Activity");
    lcd.setCursor(0, 0);
    lcd.print("System OK");
  }
  delay(500);
}