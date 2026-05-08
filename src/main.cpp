#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <string.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const char senha_acesso[] = "1234";
char senha_digitada[100] = "";

const int pinoR = 10;
const int pinoG = 9;
const int pinoB = 6;

const byte ROWS = 4;
const byte COLS = 4;

const int pinoBuzzer = 13;

int posicaoAtual = 0;
int tentativasRestantes = 3;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {7, 6, 5, 4};
byte colPins[COLS] = {3, 2, A1, A0};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

Servo meuServo;

void inicioLcd() {

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Digite sua senha:");

}

void limpaLcd() {
  lcd.setCursor(0, 1);
  lcd.print("                ");
}

void setup() {

  inicioLcd();

  delay(500);

  meuServo.attach(11);

  pinMode(pinoR, OUTPUT);
  pinMode(pinoG, OUTPUT);
  pinMode(pinoB, OUTPUT);

  pinMode(pinoBuzzer, OUTPUT);
  
  Serial.begin(9600);
}


void setCor(int r, int g, int b) {
  analogWrite(pinoR, r);
  analogWrite(pinoG, g);
  analogWrite(pinoB, b);
}

void buzzer(int numero) {
  switch (numero){
    case 1:
        tone(pinoBuzzer, 2000);
        delay(80);
        noTone(pinoBuzzer);
      break;
    case 2:
        tone(pinoBuzzer, 1500);
        delay(150);
        tone(pinoBuzzer, 2000);
        delay(150);
        noTone(pinoBuzzer);
      break;
    case 3:
        tone(pinoBuzzer, 1000);
        delay(150);

        tone(pinoBuzzer, 900);
        delay(150);

        tone(pinoBuzzer, 700);
        delay(200);

        tone(pinoBuzzer, 850);
        delay(200);

        tone(pinoBuzzer, 1000);
        delay(300);

        noTone(pinoBuzzer);
      break;
    default:
      while (true){
        tone(pinoBuzzer, 1047);
        delay(200);

        tone(pinoBuzzer, 988);
        delay(200);

        tone(pinoBuzzer, 784);
        delay(200);

        tone(pinoBuzzer, 880);
        delay(200);

        tone(pinoBuzzer, 1047);
        delay(200);

        noTone(pinoBuzzer);
        delay(400);   
      }
  }
}

void acessoConcedido() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Acesso Concedido");
  setCor(0, 255, 0);
  buzzer(2);
  meuServo.write(0);
}

void sistemaBloqueado(){
  lcd.clear();
    
  lcd.setCursor(0, 0);
  lcd.print("Sistema bloqueado");
  buzzer(4);
}

void acessoNegado() {
  
  lcd.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("Acesso Negado");
  setCor(255, 0, 0);
  buzzer(3);
  lcd.setCursor(0, 1);
  delay(500);
  tentativasRestantes--;
  
  if(tentativasRestantes == 0) 
    sistemaBloqueado();
  
  lcd.print("Tentativas restantes:");
  lcd.print(tentativasRestantes);
  posicaoAtual = 0;
  delay(500);
  inicioLcd();
}

void resetSistema() {
  posicaoAtual = 0;
  tentativasRestantes = 3;
  char tecla;
  
  do {
    tecla = keypad.getKey();
    if (tecla)
      buzzer(1); 
  } while (tecla != 'D');

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Trancando...");
  delay(500);

  meuServo.write(90);
  inicioLcd();
  loop();
}

void loop() {

  setCor(255, 255, 0);

  char tecla = keypad.getKey();

  if (tecla) {
    buzzer(1);  
    if (tecla == 'C'){
      posicaoAtual = 0;
      limpaLcd();  
    } else {
      lcd.setCursor(posicaoAtual, 1);
      lcd.print(tecla);

      if (tecla == 'D') {
        if (strcmp(senha_digitada, senha_acesso) == 0) {\
          acessoConcedido();
          resetSistema();
        } else 
          acessoNegado();
      } else {
        senha_digitada[posicaoAtual] = tecla;

        posicaoAtual++;

        senha_digitada[posicaoAtual] = '\0';
      }
    }
  }
}