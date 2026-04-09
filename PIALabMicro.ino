// Incluimos la librería para manejar el teclado
#include <Keypad.h>
#include <EEPROM.h>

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

void guardarPassword(char nuevaPassword[], byte longitud) {
  // 1. Guardamos el tamaño de la contraseña en el slot 0
  EEPROM.update(0, longitud); 
  
  // 2. Guardamos cada carácter a partir del slot 1
  for (byte i = 0; i < longitud; i++) {
    // Usamos (i + 1) para no sobreescribir el slot 0
    if(i==0){
      continue;
    }

    EEPROM.update(i, nuevaPassword[i]); 
  }
  
  Serial.print("Guardada password de ");
  Serial.print(longitud);
  Serial.println(" digitos.");
}

// --- FUNCIÓN PARA LEER ---
// Retornamos el tamaño (byte) por si lo necesitas usar en otra parte del código
byte leerPassword(char passwordRecuperada[]) {
  // 1. Leemos el tamaño guardado en el slot 0
  byte longitud = EEPROM.read(0); 
  
  // Pequeña validación de seguridad: 
  // Cuando una EEPROM es nueva de fábrica, todos sus valores son 255.
  // Si leemos 255, asumimos que no hay contraseña guardada.
  if (longitud == 255) {
    longitud = 0;
  }

  // 2. Leemos los caracteres a partir del slot 1
  for (byte i = 0; i < longitud; i++) {
    passwordRecuperada[i] = EEPROM.read(i + 1); 
  }
  
  // 3. Le agregamos el terminador nulo al final para que C++ sepa dónde acaba el texto
  passwordRecuperada[longitud] = '\0'; 
  
  return longitud; // Devolvemos el tamaño leído
}
