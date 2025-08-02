#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Keypad settings
#define ROWS 4
#define COLS 4
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {19, 18, 5, 17};
byte colPins[COLS] = {16, 4, 0, 2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Password settings
String password = "1234";
String input_password = "";

// Servo and buzzer
#define SERVO_PIN 13
#define BUZZER_PIN 12
Servo doorServo;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  doorServo.attach(SERVO_PIN);
  doorServo.write(0); // initially locked

  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(10, 20);
  display.print("Enter Password:");
  display.display();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      checkPassword();
    } else if (key == '*') {
      input_password = "";
      updateDisplay();
    } else {
      if (input_password.length() < 8) {
        input_password += key;
        updateDisplay();
      }
    }
  }
}

void updateDisplay() {
  display.clearDisplay();
  display.setCursor(10, 20);
  display.print("Enter Password:");
  display.setCursor(10, 40);
  for (int i = 0; i < input_password.length(); i++) {
    display.print("*");
  }
  display.display();
}

void checkPassword() {
  if (input_password == password) {
    display.clearDisplay();
    display.setCursor(20, 30);
    display.print("Access Granted");
    display.display();
    doorServo.write(90);  // unlock
    delay(3000);
    doorServo.write(0);   // lock
  } else {
    display.clearDisplay();
    display.setCursor(20, 30);
    display.print("Access Denied");
    display.display();
    digitalWrite(BUZZER_PIN, HIGH);
    delay(2000);
    digitalWrite(BUZZER_PIN, LOW);
  }
  input_password = "";
  delay(1000);
  updateDisplay();
}
void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
