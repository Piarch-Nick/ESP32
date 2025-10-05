/*
%d	Entero con signo (int)	
%f	Punto flotante (float)	
%c	Carácter (char)	
%s	Cadena de caracteres (char*)	
%x	Entero en formato hexadecimal	
%u	Entero sin signo (unsigned int)	
*/

#define led_azul 23
#define led_verde 16
#define led_esp32 2
#define potenciometro 15

unsigned int adc;
char         buffer_rx [64];
volatile int indice = 0;
volatile char c=0;
volatile int flag_int=0;
volatile int flag_profundo=0;

// --- Rutina de Servicio de Interrupción (ISR) ---
// Se ejecuta cada vez que llega un byte por serial.
// La palabra clave 'IRAM_ATTR' es importante para que la funcion
// se ejecute desde una memoria de acceso rápido, lo que mejora la respuesta.
void IRAM_ATTR Interrupcion_RDA() 
{
        char c = Serial.read();          // Entra en cuando recibe 1 solo caracter, luego se sale y vuelve entrar rapidamente para el segundo caracter.
        if (c != '\n' && c != '\r') 
        {
          buffer_rx[indice] = c;
          indice++;
          flag_profundo=1;                 // flag que indica que estabamos recibiendo
        } 
        else                           // al encontrarse algun caracter \r\n entra aqui
        {
          if(flag_profundo==1)       // si apenas es el caracter que nos hizo dejar de recibir limpiamos el buffer_rx en el indice establecido!!.
          {
            buffer_rx[indice] = '\0'; // Agrega el terminador nulo
            flag_profundo=0;
          }

          while (Serial.available()>0) 
          {
            Serial.read();   // mientras halla caracteres basura adelante por leer, agotalos o gastalos para vaciar al buffer... 
          }
          
          indice = 0; // Reinicia el índice para la próxima cadena
          flag_int = 1;   //         indicar que se ha leido por una interrupcion.
        }
}
    
  
  




void setup()
{
  Serial.begin(9600);
  pinMode(led_azul,OUTPUT);
  pinMode(led_verde,OUTPUT);
  pinMode(led_esp32,OUTPUT);
  pinMode(potenciometro,INPUT);

  Serial.onReceive(Interrupcion_RDA);  // nombre de la funcion: Interrupcion_RDA
  
  
  Serial.printf("hola Zahi!! \r\n");
  delay(700);
  Serial.printf("Comenzamos la comunicacion: \r\n");
  delay(700);
  
}

void loop() 
{
  if(flag_int==1)
  {
  Serial.printf("Comando Recibido: %s \r\n",buffer_rx);
  Serial.printf("Valor del adc: %u \r\n",analogRead(potenciometro));
  delay(1000);
  flag_int=0;
  }
  delay(50);
}
