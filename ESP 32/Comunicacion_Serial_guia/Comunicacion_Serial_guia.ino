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
unsigned int indice = 0;

void setup()
{
  Serial.begin(9600);
  pinMode(led_azul,OUTPUT);
  pinMode(led_verde,OUTPUT);
  pinMode(led_esp32,OUTPUT);
  pinMode(potenciometro,INPUT);

  Serial.printf("hola Zahi!! \r\n");
  delay(700);
  Serial.printf("Comenzamos la comunicacion: \r\n");
  delay(700);
 // Serial.onReceive(OnReceiveCb function)
}

void loop() 
{
  if (Serial.available()>0)         //si se activa la bandera de recepcion del buffer de USART de 8 bits, entonces entra.
  {   
      Serial.printf("Numero de bytes recibidos: %d\r\n", Serial.available());   // Serial.available retorna la cantidad de caracteres disponibles.
      delay(100);                          
      while (Serial.available()>0  &&  indice<63) // mientras halla un caracter por leer y el indice no ha llegado al maximo... 
      {
        char c = Serial.read();
        if (c != '\n' && c != '\r') 
        {
          buffer_rx[indice] = c;
          indice++;
        } 
        else 
        {
          // Si encontramos el final, terminamos la cadena y salimos del bucle
          buffer_rx[indice] = '\0'; // Agrega el terminador nulo
          Serial.printf("Comando recibido: %s\r\n", buffer_rx);

          while (Serial.available()>0) 
          {
            Serial.read();   // mientras halla caracteres basura adelante por leer, agotalos o gastalos para vaciar al buffer... 
          }
      
          delay(1000);
          if (strcmp(buffer_rx, "hola") == 0) 
          { 
            Serial.printf("FELICITACIONES! \r\n");
            delay(1500);
          }
          indice = 0; // Reinicia el índice para la próxima cadena
          break; // Sal del bucle while
        }
      }
    }


  

  Serial.printf("Valor del adc: %u \r\n",analogRead(potenciometro));
  delay(100);
}
