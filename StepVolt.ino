 #include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 12, 11, 9, 10);
const int led = 3;
long x = 0, y = 0;
const int led1 = 1;
const int sensor = A5;
float input_voltage = 0.0;
float last_input = 0.0;
float temp = 0.0;
float r1 = 100000.0;
float r2 = 10000.0;
int a = 0;
void setup()
{
  Serial.begin(9600); //  opens serial port, sets data rate to 9600 bps
  pinMode(led, OUTPUT);
  pinMode(led1, OUTPUT);
  lcd.begin(16, 2);      // set up the LCD's number of columns and rows:
  lcd.print(" FootStep Power ");
  lcd.setCursor(0, 1);
  lcd.print("   Generator    ");
  delay(2000);
  lcd.clear();
  lcd.print("Voltage: ");
  lcd.print(input_voltage);
  lcd.print(" V ");
  lcd.setCursor(0, 1);
  lcd.print("Step Count: ");
  lcd.print(a);
}
void loop()
{

  int analog_value = analogRead(sensor );
  
  temp = (analog_value * 5.0) / 1024.0;
  input_voltage = temp / (r2 / (r1 + r2));

  if (input_voltage < 0.1)
  {
    input_voltage = 0.0;
  }
  if ((last_input < input_voltage ) && (input_voltage > 5 ))
  {
    lcd.clear();
    y = millis();
    digitalWrite(led1, HIGH);
    digitalWrite(led, LOW);
    if (last_input == 0)
    {
      a = a + 1;
    }
    last_input = input_voltage;
    Serial.print("v= ");
    Serial.println(input_voltage);
    //lcd.setCursor(0, 1);
    lcd.print("Voltage: ");
    lcd.print(input_voltage);
    lcd.print(" V ");
    lcd.setCursor(0, 1);
    lcd.print("Step Count: ");
    lcd.print(a);
  }
  if (millis() > y + 1000)
  {
    last_input = 0;
    digitalWrite(led, HIGH);
    digitalWrite(led1, LOW);
  }
}
