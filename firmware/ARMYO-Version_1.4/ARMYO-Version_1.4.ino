/// El programa incluye:
//        *   Control de servomotores por medio del Myo.
//        *   Control de prótesis por medio de FSR de manera analógica.
//        *   Modo de bloqueo de prótesis.
//        *   Cambio de modo.
//        *   LCD indicador de conexion, cambio de modo, bloqueo y posicion.
//        *   Se debe realizar dos veces cada gesto para activar la mano (para evitar falsos positivos).
//        *   Pulsador para prender y apagar el LCD cuando se le plazca.
//        *   Movimientos requeridos por el usuario.

// Librerías:
 
#include <Servo.h>
#include <MyoBridge.h>
#include <SoftwareSerial.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Se inicializan las constantes, las variables y los objetos:
Servo ServoMenique;     // Meñique
Servo ServoAnular;      // Anular
Servo ServoMayor;       // Mayor
Servo ServoIndice;      // Índice
Servo ServoPulgar;      // Pulgar
int Pos=4;              // Bandera para evitar ir dos veces a la misma posicion.
int PosSeg=4;           // Bandera para evitar falsos positivos.
int grado=0;            // Variable para mover los dedos cuando se abre la mano.
int gradopulgar = 0;    // Variable para mover pulgar cuando se mide con los FSR.
int gradoindice = 0;    // Variable para mover indice cuando se mide con los FSR.
int gradomayor = 0;     // Variable para mover mayor cuando se mide con los FSR.
int gradoprension = 0;  // Variable para evitar que los motores se pasen de 10°.
const int Bloqueo = 8;  // Pin para pulsador de bloqueo.
const int Modo = 13;    // Pin para pulsador de cambio de modo.
const int LCD = 7;      // Pin para encendido y apagado de LCD.
int FSRPulgar = 0;      // Pin analogico de lectura de FSR en dedo pulgar.
int FSRIndice = 0;      // Pin analogico de lectura de FSR en dedo pulgar.
int FSRMayor = 0;       // Pin analogico de lectura de FSR en dedo pulgar.
int BloqueoFlag = 0;    // Bandera para ver si el dispositivo se encuentra bloqueado.
int ModoFlag = 0;       // Bandera para cambiar el modo.
int LCDflag = 0;        // Bandera para determinar si apagar el backlight.
int flagpulgar = 0;     // Variable para determinar que el FSR del pulgar esta sensando.
int flagindice = 0;     // Variable para determinar que el FSR del indice esta sensando.
int flagmayor = 0;      // Variable para determinar que el FSR del mayor esta sensando.
int flagFSR = 0;        // Variable para determinar que todos los FSR estan sensando.

SoftwareSerial bridgeSerial(2,4);   //Se utilizan los pines 2 y 4 como Tx y Rx.
MyoBridge bridge(bridgeSerial);     //Se inicializa el objeto Myobridge.
LiquidCrystal_I2C lcd(0x27, 16, 2); //Se inicializa la pantalla lcd.

/*------------Funcion para manejar los gestos------------*/
void handlePoseData(MyoPoseData& data) {
  
  MyoPose pose;  //Se convierten los datos de gestos a MyoPose.
  pose = (MyoPose)data.pose;

  Serial.println(bridge.poseToString(pose)); // Se imprime el gesto 
  String posa=bridge.poseToString(pose);     // y se lo convierte a string.

/*----------MODO PRENSION FINA----------*/
  if (ModoFlag==0)
  {
   lcd.setCursor(0,0);
   lcd.print("Modo: Prens Fina"); //Se notifica el modo en el que se encuentra.

/*//////////Cordones//////////*/
//Se comprueba si el gesto es el requerido y si no se encuentra en esa posición.
   if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0)
   {
    if(PosSeg==0) //Se verifica que el gesto ya se haya realizado anteriormente.
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cordones"); //Se notifica que el movimiento se va a realizar.

     ServoMenique.write(180);  //Se abren los dedos.
     ServoAnular.write(180);
     ServoMayor.write(180);
     ServoIndice.write(180);
     ServoPulgar.write(180);

     delay(1000);
     gradopulgar = 180; //Se establece el grado desde donde comienzan los servos a moverse.
     gradoindice = 180;
     gradoprension = 180;
     flagFSR = 0;       //Se reinicia la variable para compararla.
      
     while (flagFSR<2)  //El loop se realiza mientras la bandera no supere 2
     {
      FSRPulgar = analogRead(0);  //Se miden los FSR del pulgar
      FSRIndice = analogRead(1);  //y del indice.

      if(FSRPulgar<300)  //Mientras el FSR del pulgar no sense presion, 
      {                  //el pulgar disminuira 10°
       gradopulgar = gradopulgar - 10;   //Se dismiuye la variable
       ServoPulgar.write(gradopulgar);   //y se indica al pulgar que vaya a esa posición.
       flagpulgar=0;
       }
      else if(FSRPulgar>300)  //Si el FSR sensa, se levanta la bandera del pulgar 
      {                       //y se deja de mover
       flagpulgar=1;
       }
        
      if(FSRIndice<300)  //Se realiza el mismo sistema que para el pulgar.
      {
       gradoindice = gradoindice - 10;
       ServoIndice.write(gradoindice);
       flagindice = 0;        
       }
      else if(FSRIndice>300)
      {
       flagindice=1;
       }  
//Se suman las banderas de ambos dedos, cuando las dos esten en alto, el movimiento cesa.       
      flagFSR = flagpulgar + flagindice;
//Se disminuye la variable para evitar que los motores se pasen de 10°       
      gradoprension = gradoprension - 10; 
                                          
      if (gradoprension == 20)  //Si la variable gradoprension, llega a 20°
      {                         //se levanta la bandera del FSR cesando el movimiento
       flagFSR=4;               
       }
      delay (100);              
      }
     Pos=0; //Se iguala la bandera de posicion a 0 para evitar realizar el mismo movimento.
     }
    else if(PosSeg!=0)  //En caso que sea la primera vez, se avisa por pantalla.
    {
     PosSeg=0;           // Se agrega una vibracion para que el usuario
     bridge.vibrate(1);  // sepa que se ha sensado el movimiento.
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cordones...");
     }    
    }
  
/*//////////Cartas//////////*/
   if(posa.equals("MYO_POSE_WAVE_IN")  && Pos!=1) //Cartas
   {
    if(PosSeg==1)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cartas");
      
     ServoMenique.write(180);
     ServoAnular.write(180);
     ServoMayor.write(180);
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(1000);
      
     gradopulgar = 180;
     gradoindice = 180;
     gradomayor = 180;
     gradoprension = 180;
     flagFSR = 0;
      
     while (flagFSR<3)
     {
      FSRPulgar= analogRead(0);
      FSRIndice = analogRead(1);
      FSRMayor = analogRead(2);
               
      if(FSRPulgar<300)
      {
       gradopulgar = gradopulgar - 10;
       ServoPulgar.write(gradopulgar);
       flagpulgar = 0;
       }
      else if(FSRPulgar>300)
      {
       flagpulgar=1;
       }
        
      if(FSRIndice<300)
      {
       gradoindice = gradoindice - 10;
       ServoIndice.write(gradoindice);
       flagindice = 0;        
       }
      else if(FSRIndice>300)
      {
       flagindice=1;
       }
        
      if(FSRMayor<300)
      {
       gradomayor = gradomayor - 10;
       ServoMayor.write(gradomayor);
       flagmayor = 0;       
       }
      else if(FSRMayor>300)
      {
       flagmayor = 1;
       }     
      
      flagFSR = flagpulgar + flagmayor + flagindice; 
      gradoprension = gradoprension - 10;
                   
      if (gradoprension == 20)
      {
       flagFSR=4;               
       }
      delay (100);
      }
     bridge.vibrate(1);
     Pos=1;
     }
    else if(PosSeg!=1)
    {
     PosSeg=1;
     bridge.vibrate(1);
     delay(200);
     bridge.vibrate(2);
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cartas...");      
     }
    }

/*//////////Mano Abierta//////////*/  
   if(posa.equals("MYO_POSE_FINGERS_SPREAD")  && Pos!=2)  //Mano Abierta
   {
    if (PosSeg==2)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta"); 
         
      for(grado=10;grado<=180;grado=grado+10)
      {
       ServoMenique.write(grado);
       ServoAnular.write(grado);
       ServoMayor.write(grado);
       ServoIndice.write(grado);
       ServoPulgar.write(grado);
       }
      Pos=2;
      }
    else if(PosSeg!=2)
    {
     PosSeg=2;
     bridge.vibrate(2);
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta...");
     }
    }

/*//////////Broche//////////*/      
   if(posa.equals("MYO_POSE_FIST") && Pos!=3)  //Broche
   {  
    if(PosSeg==3)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Broche");
          
     ServoMenique.write(180);  // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);   // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);    // debo partir desde la mano abierta.
     ServoIndice.write(180);
     ServoPulgar.write(180);

     gradopulgar = 180;
     gradoindice = 180;
     gradomayor = 180;
     gradoprension = 180;
     flagFSR = 0;
      
     while (flagFSR<3)
     {
      FSRPulgar= analogRead(0);
      FSRIndice = analogRead(1);
      FSRMayor = analogRead(2);
               
      if(FSRPulgar<300)
      {
       gradopulgar = gradopulgar - 10;
       ServoPulgar.write(gradopulgar);
       flagpulgar = 0;
       }
      else if(FSRPulgar>300)
      {
       flagpulgar=1;
       }
        
      if(FSRIndice<300)
      {
       gradoindice = gradoindice - 10;
       ServoIndice.write(gradoindice);
       flagindice = 0;        
       }
      else if(FSRIndice>300)
      {
       flagindice=1;
       }

      if(FSRMayor<300)
      {
       gradomayor = gradomayor - 10;
       ServoMayor.write(gradomayor);
       flagmayor = 0;       
       }
      else if(FSRMayor>300)
      {
       flagmayor = 1;
       }     
      flagFSR = flagpulgar + flagmayor + flagindice; 
      gradoprension = gradoprension - 10;
                   
      if (gradoprension == 20)
      {
       flagFSR=4;           
       }
      delay(100);
      }
     Pos=3;
     }
    else if(PosSeg!=3)
    {
     PosSeg=3;  
     bridge.vibrate(2);
     delay(200);
     bridge.vibrate(1);
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Broche...");    
     }
    }
   }
/*----------MODO CASA----------*/  
  else if (ModoFlag==1)
  {
   lcd.setCursor(0,0);
   lcd.print("Modo: Casa      ");

/*//////////Taza//////////*/  
   if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0)  //Taza
   {  
    if(PosSeg==0)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Taza");
          
     ServoMenique.write(180);  // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);   // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);    // debo partir desde la mano abierta.
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(1000);
     ServoMenique.write(10);
      
     gradoindice = 180;
     gradomayor = 180;
     gradoprension = 180;
     flagFSR = 0;
      
     while (flagFSR<3)
     {
      FSRIndice = analogRead(1);
      FSRMayor = analogRead(2);
        
      if(FSRIndice<300)
      {
       gradoindice = gradoindice - 10;
       ServoIndice.write(gradoindice);
       flagindice = 0;        
       }
      else if(FSRIndice>300)
      {
       flagindice=1;
       }
        
      if(FSRMayor<300)
      {
       gradomayor = gradomayor - 10;
       ServoMayor.write(gradomayor);
       ServoAnular.write(90); //El anular se cierra a 90° 
       flagmayor = 0;         //para evitar que choque con el mayor.
       }
      else if(FSRMayor>300)
      {
       flagmayor = 1;
       }     
      flagFSR = flagmayor + flagindice; 
      gradoprension = gradoprension - 10;
                   
      if (gradoprension == 20)
      {
       flagFSR=4;
       }
      delay(100);
      }
     Pos=0;
     }
    else if(PosSeg!=0)
    {
     PosSeg=0;
     bridge.vibrate(1);  // sepa que se ha sensado el movimiento.       
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Taza...");    
     }
    }

/*//////////Recipiente//////////*/  
   if(posa.equals("MYO_POSE_WAVE_IN") && Pos!=1) //Recipiente
   {  
    if(PosSeg==1)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Recipiente");
          
     ServoMenique.write(180);   // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);    // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);     // debo partir desde la mano abierta.
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(1000);

     ServoMenique.write(135);
     ServoAnular.write(135);
     delay(100);
     ServoMayor.write(135);
     ServoIndice.write(135);
     delay(100);
     ServoPulgar.write(135);
     delay(200);
     ServoMenique.write(90);
     ServoPulgar.write(90);

     Pos=1;
     }
    else if(PosSeg!=1)
    {
     PosSeg=1;
     bridge.vibrate(1);
     delay(200);
     bridge.vibrate(2);       
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Recipiente...");    
     }
    }

/*//////////Mano Abierta//////////*/  
   if(posa.equals("MYO_POSE_FINGERS_SPREAD")  && Pos!=2)  //Mano Abierta
   {
    if (PosSeg==2)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta"); 
         
     for(grado=10;grado<=180;grado=grado+10)
     {
      ServoMenique.write(grado);
      ServoAnular.write(grado);
      ServoMayor.write(grado);
      ServoIndice.write(grado);
      ServoPulgar.write(grado);
      }
     Pos=2;
     }
    else if(PosSeg!=2)
    {
     PosSeg=2;
     bridge.vibrate(2);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta...");
     }
    }

/*//////////Sarten//////////*/  
   if(posa.equals("MYO_POSE_FIST") && Pos!=3)  //Sarten 
   {  
    if(PosSeg==3)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Sarten");
          
     ServoMenique.write(180);   // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);    // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);     // debo partir desde la mano abierta
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(1000);
      
     gradopulgar = 180;
     gradoindice = 180;
     gradomayor = 180;
     gradoprension = 180;
     flagFSR = 0;
      
     while (flagFSR<2)
     {
      FSRIndice = analogRead(1);
      FSRMayor = analogRead(2);
        
      if(FSRIndice<300)
      {
       gradoindice = gradoindice - 10;
       ServoIndice.write(gradoindice);
       flagindice = 0;        
       }
      else if(FSRIndice>300)
      {
       flagindice=1;
       }
        
      if(FSRMayor<300)
      {
       gradomayor = gradomayor - 10;

       ServoAnular.write(90);
       ServoMenique.write(90); 
       ServoMayor.write(gradomayor);
       flagmayor = 0;       
       }
      else if(FSRMayor>300)
      {
       flagmayor = 1;
       }     
      flagFSR =flagmayor + flagindice; 
      gradoprension = gradoprension - 10;
                   
      if (gradoprension == 20)
      {
       flagFSR=4;
       ServoMenique.write(10);              
       }
      delay(100);
      }
     delay(250);
     ServoPulgar.write(10);
     delay(100); 
     Pos=3;          
     }
    else if(PosSeg!=3)
    {
     PosSeg=3;  
     bridge.vibrate(2);
     delay(200);
     bridge.vibrate(1);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Sarten...");    
     }    
    }
   }
/*----------MODO DIA A DIA----------*/  
  else if (ModoFlag==2)
  {
   lcd.setCursor(0,0);
   lcd.print("Modo: Dia a Dia ");    

/*//////////Celular//////////*/  
   if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0)  //Celular
   {  
    if(PosSeg==0)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Celular");
          
     ServoMenique.write(180);  // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);   // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);    // debo partir desde la mano abierta
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(1000);

     ServoMenique.write(90);
     ServoAnular.write(90);
     delay(200);
     ServoMayor.write(150);
     delay(500);
     ServoPulgar.write(90);
      
     Pos=0;
     }
    else if(PosSeg!=0)
    {
     PosSeg=0;
     bridge.vibrate(1);  // sepa que se ha sensado el movimiento.       
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Celular...");    
     }
    }

/*//////////Libro//////////*/  
   if(posa.equals("MYO_POSE_WAVE_IN") && Pos!=1)  //Libro
   {  
    if(PosSeg==1)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Libro");
          
     ServoMenique.write(180);   // Abro completamente la mano previo a cerrarla.
     ServoAnular.write(180);    // Esto lo hago ya que para agarrar algo,
     ServoMayor.write(180);     // debo partir desde la mano abierta.
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(500);

     ServoPulgar.write(10);
     delay(200);
     ServoMayor.write(10);
     Pos=1;
     }
    else if(PosSeg!=1)
    {
     PosSeg=1;  
     bridge.vibrate(1); //Se realiza un juego de vibracion como feedback
     delay(200);        //con una vibracion corta y una media.
     bridge.vibrate(2);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Libro...");    
     }
    }

/*//////////Mano Abierta/////////*/  
   if(posa.equals("MYO_POSE_FINGERS_SPREAD")  && Pos!=2)  //Mano Abierta
   {
    if (PosSeg==2)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta"); 
         
     for(grado=10;grado<=180;grado=grado+10)
     {
      ServoMenique.write(grado);
      ServoAnular.write(grado);
      ServoMayor.write(grado);
      ServoIndice.write(grado);
      ServoPulgar.write(grado);
      }
     Pos=2;
     }
    else if(PosSeg!=2)
    {
     PosSeg=2;          //Se realiza una vibracion media
     bridge.vibrate(2); //como feedback para el usuario
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Mano Abierta...");
     }
    }

/*//////////Tipeo//////////*/
   if(posa.equals("MYO_POSE_FIST") && Pos!=3) //Tipeo
   {
    if(PosSeg==3)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Tipeo");
     if (Pos==0)          // Si la mano esta en posicion de celular, 
     {                    // debo mover todos los dedos salvo el indice
      ServoMenique.write(10);
      ServoAnular.write(90);
      ServoMayor.write(10);
      ServoPulgar.write(10);
      }
     else if (Pos==2)    // Si la mano esta abierta, 
     {                   // debo mover todos los dedos salvo el indice 
      ServoMenique.write(10);
      ServoAnular.write(90);
      ServoMayor.write(10);
      ServoPulgar.write(10);
      }
     else if (Pos==1)    // Si la mano esta en posicion de libro,
     {                   // debo mover el meñique anular y pulgar
      ServoMenique.write(10);
      ServoAnular.write(90);
      ServoPulgar.write(10);
      }
     else if (Pos==4)   // Es la posicion de arranque de la mano, 
     {                  // muevo todos los dedos menos el indice
      ServoMenique.write(10);
      ServoAnular.write(90);
      ServoMayor.write(10);
      ServoPulgar.write(10);
      ServoIndice.write(180);
      }
     Pos=3;  
     }
    else if(PosSeg!=3)
    {
     PosSeg=3;
     bridge.vibrate(2); //Se realiza un juego de vibracion como feedback
     delay(200);        //con una vibracion media y luego una corta.
     bridge.vibrate(1);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Tipeo...");
     }
    }
   }
/*----------MODO SEÑAS----------*/  
  else if (ModoFlag==3)
  {
   lcd.setCursor(0,0);
   lcd.print("Modo: Senas");

/*//////////Cuernitos//////////*/
   if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0) //Cuernitos
   {
    if(PosSeg==0)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cuernitos");

     ServoPulgar.write(180);
     delay(200);
     ServoMenique.write(180);
     ServoAnular.write(90);
     delay(200);
     ServoMayor.write(10);
     ServoIndice.write(180);
     delay(200);
     ServoPulgar.write(10);
     Pos=0;
     }
    else if(PosSeg!=0)
    {
     PosSeg=0;
     bridge.vibrate(1);  // sepa que se ha sensado el movimiento.
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Cuernitos...");
     }
    }

/*//////////Fuck You//////////*/
   if(posa.equals("MYO_POSE_WAVE_IN")  && Pos!=1) //Fuck You
   {
    if(PosSeg==1)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Fuck you!");

     ServoPulgar.write(180);
     delay(500);
     ServoMenique.write(10);
     ServoAnular.write(90);
     ServoMayor.write(180);
     ServoIndice.write(10);
     delay(500);
     ServoPulgar.write(10);
     bridge.vibrate(1);
     Pos=1;
     }
    else if(PosSeg!=1)
    {
     PosSeg=1;
     bridge.vibrate(1);
     delay(200);
     bridge.vibrate(2);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Fuck you!...");
     }
    }

/*//////////Paz//////////*/
   if(posa.equals("MYO_POSE_FINGERS_SPREAD")   && Pos!=2)  //Paz
   {
    if(PosSeg==2)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Paz");
            
     ServoMenique.write(10);
     ServoAnular.write(90);
     delay(200);
     ServoMayor.write(180);
     ServoIndice.write(180);
     ServoPulgar.write(180);
     delay(500);
     ServoPulgar.write(10);
     bridge.vibrate(1);
     Pos=2;
     }
    else if(PosSeg!=2)
    {
     PosSeg=2;
     bridge.vibrate(2);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("Paz...");
     }              
    }
    
/*//////////OK//////////*/    
   if(posa.equals("MYO_POSE_FIST") && Pos!=3)   //Ok
   {
    if(PosSeg==3)
    {
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("OK");

     ServoPulgar.write(180);
     delay(200);      
     ServoMenique.write(10);
     ServoAnular.write(90);
     delay(200);
     ServoMayor.write(10);
     ServoIndice.write(10);
     bridge.vibrate(1);
     Pos=3;
     }
    else if(PosSeg!=3)
    {
     PosSeg=3;
     bridge.vibrate(2);
     delay(200);
     bridge.vibrate(1);     
     lcd.setCursor(0,1);
     lcd.print("                ");
     lcd.setCursor(0,1);
     lcd.print("OK...");
     }         
    }
   }
  }
/*------------Funcion de configuracion------------*/
void setup() {
    
  lcd.begin();                 //Se inicializa el LCD.
  lcd.backlight();             //Se enciende el backlight.

  ServoMenique.write(180);     //Se inicializan los servomotores
  ServoAnular.write(180);      //con la mano abierta.    
  ServoMayor.write(180);
  ServoIndice.write(180);
  ServoPulgar.write(180);   
  
  ServoMenique.attach(10);     //Se agregan los servos al arduino
  ServoAnular.attach(9);       //como salidas PWM 
  ServoMayor.attach(6);
  ServoIndice.attach(5);
  ServoPulgar.attach(3);
  pinMode(Bloqueo,INPUT);      //Se configuran los botones de bloqueo,
  pinMode(Modo,INPUT);         //de cambio de modo
  pinMode(LCD,INPUT);          //y para el backlight 

  Serial.begin(115200);        //Se inicializan las dos conexiones serial
  bridgeSerial.begin(115200);

  lcd.print("Buscando a Myo...");  //Se espera hasta que MyoBridge 
  bridge.begin();                  //encuentre al Myo y se conecte 
  lcd.setCursor(0,1);
  lcd.print("Conectado!");

  bridge.setPoseEventCallBack(handlePoseData); //Se setea la funcion que maneja los eventos de gestos
  bridge.enablePoseData();   //Se establece que se quieren datos de gestos
  bridge.unlockMyo();        //Se asegura que el Myo este desbloqueado
  
//Es necesario realizar el gesto de sincronizacion para obtener datos de gestos
  lcd.setCursor(0,0);
  lcd.clear();
  lcd.print("Armyo esperando");
  bridge.vibrate(2);
 }
/*------------Funcion principal------------*/
void loop() {
  
  if(digitalRead(LCD)==HIGH) //Pulsador de backlight
  {
   delay(200);
   if (LCDflag==0) //Verifico la bandera para saber si esta encendido
   {    
    LCDflag=1;
    lcd.noBacklight();
    }
   else if (LCDflag==1)
   {
    LCDflag=0;
    lcd.backlight();
    }
   }
  
  if(digitalRead(Bloqueo)==HIGH) //Pulsador bloqueo
  {
   delay(200);
   if (BloqueoFlag==0) //Verifico si esta bloqueado o no, con la bandera
   {
    BloqueoFlag=1;
    lcd.clear();
    lcd.print("ArMyo Bloqueado");
    }
   else if (BloqueoFlag==1)
   {
    BloqueoFlag=0;
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ArMyo listo!");
    }
   }
  
  if(digitalRead(Modo)==HIGH) //Pulsador de cambio de modo
  {
   delay(200);
   if (ModoFlag==0) //Si nos encontramos en modo prension Fina
   {
    lcd.clear();
    lcd.print("Modo: Casa");
    ModoFlag=1;
    Pos=4;        
    }
   else if (ModoFlag==1) //Si nos encontramos en modo Casa
   {
    lcd.clear();
    lcd.print("Modo: Dia a Dia");
    ModoFlag=2;
    Pos=4;      
    }
   else if (ModoFlag==2) //Si nos encontramos en modo Dia a Dia
   {
    lcd.clear();
    lcd.print("Modo: Senas");
    ModoFlag=3;
    Pos=4;
    }
   else if (ModoFlag==3) //Si nos encontramos en modo Señas
   {
    lcd.clear();
    lcd.print("Modo: Prens Fina");
    ModoFlag=0;
    Pos=4;        
    }
   }

  if (BloqueoFlag==0) //Si la bandera de bloqueo esta baja
  {
   bridge.update();  //Actualizamos la conexion con el Myo
   }
  }
