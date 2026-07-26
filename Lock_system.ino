#include <Keypad.h>
#include <LiquidCrystal.h>
#include <Servo.h>

//---------------- LCD ----------------//
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);

//---------------- Servo ----------------//
Servo lockServo;

//---------------- Pins ----------------//
const int SERVO_PIN = A0;
const int BUZZER_PIN = A1;
const int COMPARATOR_PIN = A2;   // LM393 Digital Output

//---------------- Keypad ----------------//
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {7, 6, 5, 4};
byte colPins[COLS] = {3, 2, 1, 0};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

//---------------- Password ----------------//
String password = "1234";
String entered = "";

void setup() {

  lcd.begin(16,2);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(COMPARATOR_PIN, INPUT);

  lockServo.attach(SERVO_PIN);
  lockServo.write(0);     // Locked

  lcd.print("Analog Lock");
  lcd.setCursor(0,1);
  lcd.print("Enter Pass");
}

void loop() {

  char key = keypad.getKey();

  if(key){

    if(key >= '0' && key <= '9'){

      entered += key;

      lcd.setCursor(entered.length()-1,1);
      lcd.print("*");
    }

    if(key == '#'){

      checkPassword();

      entered = "";

      lcd.clear();
      lcd.print("Enter Pass");
      lcd.setCursor(0,1);
    }

    if(key == '*'){

      entered = "";

      lcd.clear();
      lcd.print("Cleared");
      delay(1000);

      lcd.clear();
      lcd.print("Enter Pass");
      lcd.setCursor(0,1);
    }

  }

}

void checkPassword(){

  lcd.clear();

  if(entered == password){

    if(digitalRead(COMPARATOR_PIN)==HIGH){

      lcd.print("Access");
      lcd.setCursor(0,1);
      lcd.print("Granted");

      lockServo.write(90);

      delay(5000);

      lockServo.write(0);

    }
    else{

      lcd.print("Analog Fail");

      buzz();

    }

  }
  else{

    lcd.print("Wrong");
    lcd.setCursor(0,1);
    lcd.print("Password");

    buzz();

  }

}

void buzz(){

  digitalWrite(BUZZER_PIN,HIGH);
  delay(1000);
  digitalWrite(BUZZER_PIN,LOW);

}