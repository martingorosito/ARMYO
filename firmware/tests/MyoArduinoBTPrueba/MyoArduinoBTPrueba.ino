 
// Librerías:
 
#include <Servo.h>
#include <MyoBridge.h>
#include <SoftwareSerial.h>

// Se inicializan las constantes, las variables y los objetos:
 
  Servo ServoMenique;                // Meñique
  Servo ServoAnular;               // Anular
  Servo ServoMayor;               // Mayor
  Servo ServoIndice;               // Índice
  Servo ServoPulgar1;               // Pulgar 1
  Servo ServoPulgar2;               // Pulgar 2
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
  
  if(ModoFlag==0)
  {

  if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0) //Tipeo
  {
    ServoMenique.write(10);
    ServoAnular.write(10);
    ServoMayor.write(10);
    ServoIndice.write(180);
    ServoPulgar1.write(10);
    ServoPulgar2.write(10);    
    Pos=0;
  }
  if(posa.equals("MYO_POSE_WAVE_IN")  && Pos!=1) //Prension
  {
    ServoMenique.write(180);
    ServoAnular.write(180);
    ServoMayor.write(180);
    ServoIndice.write(10);
    ServoPulgar1.write(10);
    ServoPulgar2.write(10);
    bridge.vibrate(1);
    Pos=1;
  }
  if(posa.equals("MYO_POSE_FINGERS_SPREAD")  && Pos!=2)  //Mano Abierta
  {
    ServoMenique.write(180);
    ServoAnular.write(180);
    ServoMayor.write(180);
    ServoIndice.write(180);
    ServoPulgar1.write(180);
    ServoPulgar2.write(180);
    bridge.vibrate(1);
    Pos=2;
  }
  if(posa.equals("MYO_POSE_FIST") && Pos!=3)  //Mano Cerrada
  {  
    ServoMayor.write(10);
    ServoIndice.write(10);
    delay(50);                            // Delay para que el cierre de la mano sea mas real
    ServoMenique.write(10);
    ServoAnular.write(10);
    delay(100);                           // Delay para que el pulgar cierre despues de que cerraron todos los otros dedos.
    ServoPulgar1.write(10);
    ServoPulgar2.write(10);
    bridge.vibrate(1);
    bridge.vibrate(1);
    Pos=3;
  }

  }
  else if (ModoFlag==1)
  {
    if(posa.equals("MYO_POSE_WAVE_OUT") && Pos!=0) //Cuernitos
  {
    ServoMenique.write(180);
    ServoAnular.write(10);
    ServoMayor.write(10);
    ServoIndice.write(180);
    ServoPulgar1.write(10);
    ServoPulgar2.write(10);    
    Pos=0;
  }
  if(posa.equals("MYO_POSE_WAVE_IN")  && Pos!=1) //Fuck You
  {
    ServoMenique.write(10);
    ServoAnular.write(10);
    ServoMayor.write(180);
    ServoIndice.write(10);
    ServoPulgar1.write(10);
    ServoPulgar2.write(10);
    bridge.vibrate(1);
    Pos=1;
  }
  }
 
}

void setup() {

   ServoMenique.attach(3);     //Agregamos los servos al arduino como salidas
   ServoAnular.attach(5);
   ServoMayor.attach(6);
   ServoIndice.attach(9);
   ServoPulgar1.attach(10);
   ServoPulgar2.attach(11);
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
  
  if(digitalRead(Modo)==HIGH) //Pulsador de cambio de modo
  {
    delay(200);
    if (ModoFlag==0) //Se utiliza una bandera y un led para saber si esta "bloqueado" o no
    {
      ModoFlag=1;
      }
    else if (ModoFlag==1)
    {
      ModoFlag=0;
      }
   }
  
  if (BloqueoFlag==0) //El "bloqueo" consiste en que la conexion BT no se actualice, el Myo sigue sensando
  {
  //Actualizamos la conexion con el Myo
  bridge.update();
  }
  }
  
  

