#include <Servo.h>
#include <Keypad.h>
#include <EEPROM.h>

// --- Definición de Pines y Dimensiones ---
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

// --- Variables de los leds, la bocina y el motor ---
int ledVerde = 12;
int ledRojo = A0;
int buzzer = 11;
int servoPin = 10;
int servoPos=0;
int servoOpen=90;
Servo myServo;

// --- Variables del Sistema de Contraseñas ---
char passwordActual[10] = "1234"; // Contraseña por defecto
byte longitudPassword = 4;

char inputPassword[10];           // Guarda lo que el usuario va tecleando
byte indiceInput = 0;             // Posición actual en el input

byte intentosFallidos = 0;
const byte MAX_INTENTOS = 3;      // Límite antes de que suene la alarma

byte contadorGato = 0;            // Contador de veces seguidas que se presiona '#'
bool modoCambioPassword = false;  // Bandera de estado del sistema

// --- Declaración de Funciones Preparadas ---
void abrirPuerta();
void errorPassword();
void activarAlarma();
void guardarPassword(char nuevaPassword[], byte longitud);
byte leerPassword(char passwordRecuperada[]);

void setup() {
  Serial.begin(9600);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  pinMode(buzzer, OUTPUT);
  myServo.attach(servoPin);
  myServo.write(servoPos);
  // Intentamos leer la contraseña guardada
  longitudPassword = leerPassword(passwordActual);
  
  if (longitudPassword == 0) {
    // Si no había nada guardado en EEPROM, usamos la por defecto (1234)
    strcpy(passwordActual, "1234");
    longitudPassword = 4;
    guardarPassword(passwordActual, longitudPassword);
    Serial.println("Primera ejecucion: Password guardada por defecto (1234)");
  } else {
    Serial.print("Password cargada de EEPROM: ");
    Serial.print(longitudPassword);
    Serial.println(" digitos.");
  }
  
  Serial.println("Teclado iniciado. Ingrese el PIN:");
}

void loop() {
  char key = keypad.getKey();

  // Si se presionó alguna tecla
  if (key) {
    
    // Contamos si es un '#' consecutivo
    if (key == '#') {
      contadorGato++;
      if (contadorGato >= 4) {
        Serial.println("\n\n--- MODO CAMBIO DE PASSWORD ACTIVADO ---");
        Serial.println("Ingrese su nuevo PIN de 4 digitos:");
        modoCambioPassword = true;
        contadorGato = 0;           // Reiniciamos contadores
        indiceInput = 0;
        inputPassword[0] = '\0';
        return; // Detenemos la logica del loop actual
      }
    } else {
      contadorGato = 0; // Si fue cualquier otra tecla, reiniciamos el contador de gato
    }

    // Manejo de cancelación explicita o reinicio de input
    if (key == '*' || key == '#') {
      if (key == '*') { // Solo mostramos mensaje explícito si es '*'
        Serial.println("\n[Entrada cancelada]");
        if (modoCambioPassword) {
           Serial.println("Cambio de password cancelado. Ingrese su PIN normal:");
           modoCambioPassword = false;
        }
      }
      // Reiniciamos los intentos de escritura actuales (sirve tambien de forma oculta para '#')
      indiceInput = 0;
      inputPassword[0] = '\0';
      
    } else {
      Serial.print("*"); // Mostramos asteriscos por seguridad
      
      // Guardamos la tecla en el arreglo
      inputPassword[indiceInput] = key;
      indiceInput++;
      inputPassword[indiceInput] = '\0'; // Aseguramos que sea un string válido

      // Verificamos si ya ingresó la cantidad correcta de dígitos
      if (indiceInput == longitudPassword) {
        Serial.println(); // Salto de línea
        
        if (modoCambioPassword) {
          // Estamos configurando una nueva contraseña!
          strcpy(passwordActual, inputPassword);
          guardarPassword(passwordActual, longitudPassword);
          Serial.println("¡Contrasena cambiada con exito!");
          Serial.println("Ingrese el nuevo PIN para habilitar el sistema:");
          modoCambioPassword = false; // Volver al modo regular
          
        } else {
          // Comparamos el input con la contraseña guardada (modo regular)
          if (strcmp(inputPassword, passwordActual) == 0) {
            intentosFallidos = 0; // Reiniciar intentos
            abrirPuerta();
          } else {
            intentosFallidos++;
            if (intentosFallidos >= MAX_INTENTOS) {
              activarAlarma();
              // Despues de la alarma, podemos resetear los intentos fallidos
              intentosFallidos = 0; 
            } else {
              errorPassword();
              Serial.print("Intentos restantes: ");
              Serial.println(MAX_INTENTOS - intentosFallidos);
            }
          }
        }
        
        // Al terminar de verificar, limpiamos el input para la siguiente vez
        indiceInput = 0;
        inputPassword[0] = '\0';
      }
    }
  }
}

// --- Funciones Preparadas para Hardware (Cuerpo vacío por ahora) ---

void abrirPuerta() {
  Serial.println("Contrasena CORRECTA. Abriendo puerta...");
  myServo.write(servoOpen);
  digitalWrite(ledVerde, HIGH);
  delay(2000);
  myServo.write(servoPos);
  digitalWrite(ledVerde, LOW);
}

void errorPassword() {
  Serial.println("Contrasena INCORRECTA.");
  // TODO: Agregar logica de Buzzer (beep corto)
  digitalWrite(ledRojo, HIGH);
  tone(buzzer, 440);
  delay(1000);
  digitalWrite(ledRojo, LOW);
  noTone(buzzer);
  // TODO: Agregar logica de LED Rojo (parpadeo rápido)
}

void activarAlarma() {
  Serial.println("¡ALARMA! 3 intentos fallidos. Sistema bloqueado temporalmente.");
  digitalWrite(ledRojo, HIGH);
  tone(buzzer, 494);
  delay(5000);
  digitalWrite(ledRojo, LOW);
  noTone(buzzer);
}

// --- Funciones de EEPROM ---

void guardarPassword(char nuevaPassword[], byte longitud) {
  // 1. Guardamos el tamaño de la contraseña en el slot 0
  EEPROM.update(0, longitud); 
  
  // 2. Guardamos cada carácter a partir del slot 1
  for (byte i = 0; i < longitud; i++) {
    EEPROM.update(i + 1, nuevaPassword[i]); 
  }
  
  Serial.print("Guardada password de ");
  Serial.print(longitud);
  Serial.println(" digitos.");
}

byte leerPassword(char passwordRecuperada[]) {
  // 1. Leemos el tamaño guardado en el slot 0
  byte longitud = EEPROM.read(0); 
  
  if (longitud == 255) {
    longitud = 0;
  }

  // 2. Leemos los caracteres a partir del slot 1
  for (byte i = 0; i < longitud; i++) {
    passwordRecuperada[i] = EEPROM.read(i + 1); 
  }
  passwordRecuperada[longitud] = '\0'; 
  
  return longitud;
}
