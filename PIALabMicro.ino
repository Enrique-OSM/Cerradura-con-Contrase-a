// Incluimos la librería para manejar el teclado
#include <Keypad.h>

const byte ROWS = 4;
const byte COLUMNS = 4;
char keys[ROWS][COLUMNS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'},
};
byte rowsPins[ROWS] = {9, 8, 7, 6};
byte columnsPins[COLUMNS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowsPins, columnsPins, ROWS, COLUMNS);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial.println("Teclado iniciado. Presiona una tecla:");
}

void loop() {
  // put your main code here, to run repeatedly:
  // Guardamos en la variable 'key' el valor de la tecla presionada
  char key = keypad.getKey();

  // Si se presionó alguna tecla (es decir, 'key' no está vacío), la imprimimos
  if (key) {
    Serial.print("Tecla presionada: ");
    Serial.println(key);
  }
}
