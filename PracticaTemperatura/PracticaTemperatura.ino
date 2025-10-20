#incluede <Servo.h>

const int analogIn = A0;
const int servoPin = 9; // pin del servo
int temperatureLimit = 25; // Limite de temperatura inicial
int temperatureLimitSerial = -1; // valor -1 indica que no se ha revibido limite por serial

int RawValue = 0;
double Voltage = 0;
double tempC = 0;
double tempF = 0;
Servo Servo1;

void setup() {      
  Serial.begin(9600);
  Servo1.attach(servoPin);

}

void loop() {
  if(Serial.available()>0){
    //si hay datos disponibles en el puerto serial
    temeratureLimitSerial = Serial.parseInt(); // Lee el limite de temperatura serial
    Serial.println("Valor recibido");
    Serial.println(temperatureLimitSerial);
  }
  //lee el valor del sensor de temperatura
  RawValue = analogRead(analogIn);
  Voltage = (RawValue / 1023.0) * 5000; // 5000 para obtener milivoltios
  tempC = Voltage * 0.1; //ajsuta a grados celsius
  tempF = (tempC * 1.8) + 32; // convierte a fahreheit

  Serial.print("Temperatura (C): ");
  Serial.println(tempC, 1);

  //determina el limite a usar (Serial si fue recibido, de lo contrario local)
  int currentLimit = (temperatureLimitSerial != 1) ? temperatureLimitSerial : temperatureLimit;

  //controa el motor del servo a diferentes posiciones
  if(tempC > currentLimit){
    Servo.Write(0);
    delay(1000);
    Servo1.Write(90);
    delay(1000);
    Servo.write(180);
    delay(1000);
  }else{
    //si la temperatura es menor o igual al limite, el servo motor se mantiene en su posicion actual
    Servo1.Write(90);
  }
  delay(500);
}
S