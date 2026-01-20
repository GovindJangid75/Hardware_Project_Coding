#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;

const String password = "1234";
String input = "";

const byte rows = 4;
const byte cols = 4;

char keys[rows][cols] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[rows] = {9,8,7,6};
byte colPins[cols] = {5,4,3,2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, rows, cols);

int greenLED = 10;
int redLED = 11;
int buzzer = 12;

void setup() {
  lcd.init();
  lcd.backlight();

  myServo.attach(13);
  myServo.write(0);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lcd.setCursor(0,0);
  lcd.print("Enter Password");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    if (key == '#') {
      checkPassword();
      input = "";
    } else if (key == '*') {
      input = "";
      lcd.clear();
      lcd.print("Cleared");
      delay(1000);
      lcd.clear();
      lcd.print("Enter Password");
    } else {
      input += key;
      lcd.setCursor(0,1);
      lcd.print(input);
    }
  }
}

void checkPassword() {
  lcd.clear();
  if (input == password) {
    lcd.print("Access Granted");
    digitalWrite(greenLED, HIGH);
    myServo.write(90);
    delay(3000);
    myServo.write(0);
    digitalWrite(greenLED, LOW);
  } else {
    lcd.print("Access Denied");
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, HIGH);
    delay(2000);
    digitalWrite(redLED, LOW);
    digitalWrite(buzzer, LOW);
  }
  lcd.clear();
  lcd.print("Enter Password");
}
