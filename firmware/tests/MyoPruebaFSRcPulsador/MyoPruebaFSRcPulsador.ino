 
// Librerías:
 
#include <Servo.h>
#include <MyoBridge.h>
#include <SoftwareSerial.h>

// Se inicializan las constantes, las variables y los objetos:
 
  Servo ServoMenique;                // Meñique
  Servo ServoAnular;               // Anular
  Servo ServoMayor;               // Mayor
  Servo ServoIndice;               // Índice
  Servo ServoPulgar;               // Pulgar
  int Pos=0;                    //Bandera para evitar ir dos veces a la misma posicion
  const int Bloqueo = 12;
  const int Led = 13;
  const int Modo = 7;
  int BloqueoFlag = 0;
  int ModoFlag = 0;

//Utilizamos los pines 2 y 4 como Tx y Rx
SoftwareSerial bridgeSerial(2,4);

//Inicializamos el objeto Myobridge con la conexion software serial
MyoBridge bridge(bridgeSerial);

//Declaramos una funcion para manejar datos de gestos
void handlePoseData(MyoPoseData& data) {
  
  //Convertimos datos de gestos a MyoPose
  MyoPose pose;
  pose = (MyoPose)data.pose;

  //Imprimimos el gesto y la pasamos a string
  Serial.println(bridge.poseToString(pose));
  String posa=bridge.poseToString(pose);
  
 

  if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0) //Tipeo
  {
    ServoMenique.write(10);
    ServoAnular.write(10);
    ServoMayor.write(10);
    ServoIndice.write(180);
    ServoPulgar.write(10);
    Pos=0;
  }
  if(posa.equals("MYO_POSE_WAVE_IN")  && Pos!=1) //Prension
  {
    ServoMenique.write(180);
    ServoAnular.write(180);
    ServoMayor.write(180);
    ServoIndice.write(10);
    ServoPulgar.write(10);
    bridge.vibrate(1);
    Pos=1;
  }
  if(posa.equals("MYO_POSE_FINGERS_SPREAD")  && Pos!=2)  //Mano Abierta
  {
    ServoMenique.write(180);
    ServoAnular.write(180);
    ServoMayor.write(180);
    ServoIndice.write(180);
    ServoPulgar.write(180);
    bridge.vibrate(1);
    Pos=2;
  }
  if(posa.equals("MYO_POSE_FIST") && Pos!=3)  //Mano Cerrada
  {  
    if(digitalRead(Modo)==LOW)      //Para el caso de mano cerrada, movemos los motores cada 20 grados y testeamos si el pulsador fue tocado, en caso de que si, los motores frenan
    {
      ServoMayor.write(160);
      ServoIndice.write(160);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(160);
      ServoAnular.write(160);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(160);
      Pos=3;
    }

    if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(140);
      ServoIndice.write(140);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(140);
      ServoAnular.write(140);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(140);
      Pos=3;
    }
        if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(120);
      ServoIndice.write(120);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(120);
      ServoAnular.write(120);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(120);
      Pos=3;
    }
        if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(100);
      ServoIndice.write(100);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(100);
      ServoAnular.write(100);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(100);
      Pos=3;
    }
    if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(80);
      ServoIndice.write(80);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(80);
      ServoAnular.write(80);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(80);
      Pos=3;
    } 
    if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(60);
      ServoIndice.write(60);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(60);
      ServoAnular.write(60);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(60);
      Pos=3;
    }    
    if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(40);
      ServoIndice.write(40);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(40);
      ServoAnular.write(40);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(40);
      Pos=3;
    }
        if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(20);
      ServoIndice.write(20);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(20);
      ServoAnular.write(20);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(20);
      Pos=3;
    }     
    if(digitalRead(Modo)==LOW)
    {
      ServoMayor.write(10);
      ServoIndice.write(10);
      delay(50);                            // Delay para que el cierre de la mano sea mas real
      ServoMenique.write(10);
      ServoAnular.write(10);
      delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
      ServoPulgar.write(10);
      Pos=3;
    } 
    else if(digitalRead(Modo)==HIGH)
    {
      bridge.vibrate(1);
      Pos=3;
     }     
  } 
}

void setup() {

   ServoMenique.attach(3);     //Agregamos los servos al arduino como salidas
   ServoAnular.attach(5);
   ServoMayor.attach(6);
   ServoIndice.attach(9);
   ServoPulgar.attach(10);
   pinMode(Bloqueo,INPUT);
   pinMode(Led,OUTPUT);
   pinMode(Modo,INPUT);
  //Inicializamos las dos conexiones serial
  Serial.begin(115200);
  bridgeSerial.begin(115200);

  //Esperamos hasta que MyoBridge encuentre al Myo y se conecte
  Serial.println("Buscando a Myo...");
  bridge.begin();
  Serial.println("Conectado!");

  //Seteamos la funcion que maneja los eventos de gestos
  bridge.setPoseEventCallBack(handlePoseData);
  //Le decimos al Myo que queremos datos de gestos
  bridge.enablePoseData();
  //Nos aseguramos que el Myo se encuentre desbloqueado
  bridge.unlockMyo();
  //Es necesario realizar el gesto de sincronizacion para obtener datos de gestos

  bridge.vibrate(2);
}

void loop() {
  if(digitalRead(Bloqueo)==HIGH) //Pulsador
  {
    delay(200);
    if (BloqueoFlag==0) //Se utiliza una bandera y un led para saber si esta "bloqueado" o no
    {
      BloqueoFlag=1;
      }
    else if (BloqueoFlag==1)
    {
      BloqueoFlag=0;
      }
  }
 
  if (BloqueoFlag==0) //El "bloqueo" consiste en que la conexion BT no se actualice, el Myo sigue sensando
  {
  //Actualizamos la conexion con el Myo
  bridge.update();
  }
  }
  
  

