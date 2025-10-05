
/*
Tipo de Dato	Longitud en Bytes	Longitud en Bits	Rango (ejemplo)
bool              	1	                   8  true (1) o false (0)
char              	1	                   8	-128 a 127
unsigned char	      1	                   8	 0 a 255
byte	              1		                 8	0 a 255
short              	2		                16	-32,768 a 32,767
unsigned short	    2		                16	0 a 65,535
int	                4	                	32	-2,147,483,648 a 2,147,483,647
unsigned int	      4		                32	0 a 4,294,967,295
long	              4		                32	-2,147,483,648 a 2,147,483,647
unsigned long	      4		                32	0 a 4,294,967,295
float	              4		                32	3.4e-38 a 3.4e+38
double            	8	                	64	1.7e-308 a 1.7e+308
long long	          8		                64	-9e18 a 9e18
unsigned long long	8		                64	0 a 1.8e19

*/


// definimos constantes
const int led = 23;
const int pulsador = 22;
const int Adc = 15;
const int Pwm1 = 2;
const int Pwm2 = 16;
const int pe = 5;

// definimos variables globales
unsigned int adc=0;   // el adc es de 12 bits
unsigned int dac=0;    // el dac es de 8 bits
unsigned int pwm=0;
volatile bool PE = 0;   // volatile es un identificador para indicar que es una variable usada en una rutina de interrupcion
bool touch = false;


void IRAM_ATTR parada_emergencia() 
{

  PE=1;

}
void IRAM_ATTR boton_touch() 
{

  touch=true;

}



void parar()
{
  while(true)
  {
  digitalWrite(led, LOW);
  dacWrite(26,0); 
  analogWrite(Pwm1, 0);
  analogWrite(Pwm2, 0);
  delay(70);
  digitalWrite(led, HIGH);
  delay(70);
  }
}
void boton_touchh()
{
  analogWrite(Pwm1, 4095);
  analogWrite(Pwm2, 4095);
  dacWrite(26,255); 
  digitalWrite(led, HIGH);
   for(int h=0 ; h< 80 ; h++)
   {
    digitalWrite(led,HIGH);
    delay(50);
    digitalWrite(led,LOW);
    delay(50);
   }
   touch = false;
}







void setup() 
{
  
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  pinMode(pulsador,INPUT_PULLDOWN);
  pinMode(Adc,INPUT);
  // mas 2 pwm por los pines GPIO26 y GPIO16
  // mas 1 touch
  pinMode(pe,INPUT_PULLDOWN);

  // ledcAttachChannel(pin GPIO, freq, resolution, channel)
  //rangos de frecuencia:  0 - 40 MHz
  //rango de canales: 0 - 15 (los canales no son los pines, sino son modulos pwm independientes paralelos al procesador!!)
  //rango de resolucion: 1 - 16bits (si elegimos 8, entonces variamos de 0-255)

    ledcAttachChannel(Pwm1, 1000, 12, 0);         // pin: GPIO4. Frecuencia: 1khz. Resolucion: 12 bits (0-4095). Canal o modulo: 0
    ledcAttachChannel(Pwm2, 8000, 12, 1);         // pin: GPIO16. Frecuencia: 8khz. Resolucion: 12 bits (0-4095). Canal o modulo: 1

    //attachInterrupt(digitalPinToInterrupt(pinGPIO),nombre de la funcion, configuracion de cambio);
    // todos los pines del esp pueden funcionar como interrupciones externas!!.
    // las distintas configuraciones de cambio son: low (genera interrupcion cuando el pin se coloque en bajo)
                                                //  high (genera interrupcion cuando el pin se pone en alto)
                                                //  change (genera interrupcion tanto en flanco de subida como de bajada)
                                                //  falling (genera interrupcion en flanco de bajada)
                                                //  rising (genera interrupcion en flanco de subida)
    attachInterrupt(digitalPinToInterrupt(pe),parada_emergencia, RISING);      
    //detachInterrupt(pinGPIO);            // funcion que desabilidad la interrupcion de ese pin_GPIO 


    //touchRead(T0); // te da la lectura del sensor capacitivo (80-0) 
    touchInterruptSetThresholdDirection(false); // indica que interrumpe cuando sensor capacitivo baje del umbral (aumenta la capacitancia debido al dedo de la persona)
    touchAttachInterrupt(T0, boton_touch, 40);   // T0 es el touch0, es decir, el GPIO4 (ver pinout).
                              // el nombre de la funcion interrupcion por touch es "boton_touch()"
                              // el umbral de deteccion es de 40. Recordemos que el sensor capacitivo normalmente esta en 80 y cuando se toca baja a 10...                         
   //touchInterruptSetThresholdDirection(bool); // ver ejemplo del esp32...
                                   //   cuando el bool es "0" o false: El valor por defecto. La interrupción se dispara cuando el valor del sensor táctil cae por debajo del umbral (threshold). Esto es lo que sucede normalmente al tocar un pin, ya que el cuerpo humano tiene una capacitancia que reduce la lectura.
                                  //   cuando el bool es "1" o true: La interrupción se dispara cuando el valor del sensor táctil sube por encima del umbral. Esto podría ser útil si el sensor está en un ambiente ruidoso y quieres detectar un aumento en la capacitancia.
  

}





void loop() 
{

  if(digitalRead(pulsador) == 1)   // si pulsamos pulsador entramos
  {
      if(PE)
      {
        parar();
      }
      if(touch)
      {
        boton_touchh();
      }
      Serial.println("Pulsador Detectado \r\n");
      adc = analogRead(Adc);                       // leemos de 0 - 4096
      dac = adc/16;                               // escalamos de 0 - 256 
      pwm = adc;                             
      Serial.print("adc: ");
      Serial.println(adc);
      Serial.print("dac: ");
      Serial.println(dac);
     
      digitalWrite(led,HIGH);
      
      dacWrite(26,dac);                          // canal: 26 (GPIO 26), valor: dac.
    
      analogWrite(Pwm1, pwm);                     // pin: GPIO4. Duty: igual al valor del adc (12 bits) (0-4095);
      analogWrite(Pwm2, pwm);                     // pin: GPIO16. Duty: igual al valor del adc (12 bits);
      
      delay(100);
    
  }

  else
  {
     if(PE==1)
      {
        parar();
      }
       if(touch)
      {
        boton_touchh();
      }
      digitalWrite(led,LOW);
      dacWrite(26,0);
      
      analogWrite(Pwm1, 200);
      analogWrite(Pwm2, 200);
      delay(10);
      
  }
  

}
