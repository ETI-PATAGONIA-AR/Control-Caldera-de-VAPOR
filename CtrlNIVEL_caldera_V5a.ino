///////////////////////////////////////////////
// ASNARI SRL - Ing.Alejandro Martin Torres  //
//         prof.martintorres@educ.ar         //
//       alejandro.torres@asnari.com         //
//   Control de caldera de vapor DLS V5a     //
///////////////////////////////////////////////
//Librerias asociadas
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,20,4);

//Definicion de PUERTOS  I/O
const int PIN_SensorNIVEL_H2o_AN  =A0;
const int PIN_SensorNIVEL_TEMP_AN =A1;
const int PIN_PotNIVEL_TEMP_AN =A2;
const int Sensor_PRESION_DIF =2;
const int Sensor_PRESION_MAX =3;
const int Sensor_FLUJO =4;
const int PIN_SensorNIVEL_H2o_DIG =5;
const int PIN_SensorNIVEL_TEMP_DIG =6;

const int Relay_NIVEL_H2o =7;
const int Relay_NIVEL_TEMP =8;
const int Relay_PRESION =9;
const int Relay_FLUJO =10;

// Definicion de VARIABLES sensor TEMPERATURA
int VAR_SensorTEMP;
int VAR_PotTEMP;
int V_TEMP;
uint8_t val_SensorNIVEL_TEMP   = 0; //estado inicial

// Definicion de VARIABLES sensor NIVEL AGUA
int VAR_SensorNIVEL_H2o;
int V_SN;
uint8_t val_SensorNIVEL_H2o   = 0; //estado inicial

//variables Sensor Nivel Presion Diferencial
uint8_t val_SensorPRESION_DIF   = 0; //estado inicial

//variables Sensor Nivel Presion MAXIMA
uint8_t val_SensorPRESION_MAX   = 0; //estado inicial

//variables Sensor de FLUJO
uint8_t val_SensorFLUJO   = 0; //estado inicial

//////////////////////////////////////////////
//////////////////////////////////////////////
void setup() 
 {
 pinMode(PIN_SensorNIVEL_H2o_AN,INPUT);     //ADC SENSOR NIVEL DE AGUA
 pinMode(PIN_SensorNIVEL_TEMP_AN,INPUT);    //ADC SENSOR TERMOCUPLA TIPO J
 pinMode(PIN_PotNIVEL_TEMP_AN,INPUT);       //ADC Potenciometro Set TEMPERATURA 
 pinMode(PIN_SensorNIVEL_H2o_DIG,INPUT);    //PIN DIGITAL SENSOR NIVEL DE AGUA
 pinMode(PIN_SensorNIVEL_TEMP_DIG,INPUT);   //PIN DIGITAL SENSOR TERMOCUPLA TIPO J
 
 pinMode(Sensor_PRESION_DIF, INPUT_PULLUP); //SENSOR TODO/NADA PRESOSTATO DIFERENCIAL
 pinMode(Sensor_PRESION_MAX, INPUT_PULLUP); //SENSOR TODO/NADA PRESOSTATO PRESION MAXIMA
 pinMode(Sensor_FLUJO, INPUT_PULLUP);       //SENSOR TODO/NADA DETECTOR DE FLUJO DE AGUA
 
 pinMode(Relay_NIVEL_H2o, OUTPUT);          // SALIDA RELAY PARA LA SERIE DE SEGURIDAD
 pinMode(Relay_NIVEL_TEMP,OUTPUT);          // SALIDA RELAY PARA LA SERIE DE SEGURIDAD
 pinMode(Relay_PRESION,   OUTPUT);          // SALIDA RELAY PARA LA SERIE DE SEGURIDAD
 pinMode(Relay_FLUJO,     OUTPUT);          // SALIDA RELAY PARA LA SERIE DE SEGURIDAD
   
 lcd.init();
 lcd.backlight(); 
 Serial.begin(9600);
 lcd.setCursor(0,0);
 lcd.print("-----ASNARI SRL-----");
 lcd.setCursor(0,1);
 lcd.print("Control digital de  ");
 lcd.setCursor(0,2);
 lcd.print("  CALDERA de VAPOR  ");
 lcd.setCursor(0,3);
 lcd.print("--------V5.1--------");
 delay(1000);
 lcd.clear();
 }
////////////////////////////////////////////// 
////////////////////////////////////////////// 
void loop() 
    {
     lcd.setCursor(0,0);
     lcd.print("-----ASNARI SRL-----");  

     VAR_SensorNIVEL_H2o = analogRead(PIN_SensorNIVEL_H2o_AN);
     V_SN = map ( VAR_SensorNIVEL_H2o, 0, 1023, 100 ,0);
     lcd.setCursor(0,1);
     lcd.print("Niv:");
     CtrlNivelH2o();
    
     VAR_SensorTEMP = analogRead(PIN_SensorNIVEL_TEMP_AN);
     VAR_PotTEMP = analogRead(PIN_PotNIVEL_TEMP_AN);
     lcd.setCursor(12,1);
     lcd.print("Tem:");
     CtrlTEMPERATURA();

     val_SensorFLUJO = digitalRead(Sensor_FLUJO);  
     val_SensorPRESION_DIF = digitalRead(Sensor_PRESION_DIF);   
     val_SensorPRESION_MAX = digitalRead(Sensor_PRESION_MAX); 
     CtrlSERIE_SEGURIDAD();
     
     lcd.setCursor(0,3);
     lcd.print("-V5.1-------");
     delay(1000);
     lcd.clear();
     }
//////////////////////////////////////////////
////////////////////////////////////////////// 
void CtrlNivelH2o()
    { 
     if(V_SN < 70)
       { 
        lcd.setCursor(0,1);
        lcd.print("Nivel:BAJO");
        digitalWrite(Relay_NIVEL_H2o, HIGH);
       }
        else
        { 
        lcd.setCursor(0,1);
        lcd.print("Nivel:OK");
        digitalWrite(Relay_NIVEL_H2o, LOW);
        }
    }
////////////////////////////////////////////// 
//////////////////////////////////////////////    
void CtrlTEMPERATURA() 
{

float mV_SensorTEMP = (VAR_SensorTEMP * 5.0)/1024.0; 
  Serial.print("Sensor:"); 
  Serial.print(mV_SensorTEMP); 
  Serial.println("mV");
  float Ref_Temp_mV;

if (mV_SensorTEMP  >1.20 && mV_SensorTEMP< 1.60)
                   {Ref_Temp_mV= 0.0;} //1.40mV

if (mV_SensorTEMP  >1.61 && mV_SensorTEMP< 2.0)
                   {Ref_Temp_mV= 10.0;} //1.79mV                  
  
if (mV_SensorTEMP  >2.1 && mV_SensorTEMP< 2.40)
                   {Ref_Temp_mV= 20.0;} //2.18mV
                    
if (mV_SensorTEMP  >2.41 && mV_SensorTEMP< 2.87)
                   {Ref_Temp_mV= 30.0;} //2.57mV

if (mV_SensorTEMP  >2.88 && mV_SensorTEMP < 3.30)
                   {Ref_Temp_mV= 40.0;} //2.97mV

if (mV_SensorTEMP  >3.31 && mV_SensorTEMP < 3.76)
                   {Ref_Temp_mV= 50.0;} //3.37mV

if (mV_SensorTEMP  >3.77 && mV_SensorTEMP < 4.10)
                   {Ref_Temp_mV= 60.0;} //3.78mV                                                       

if (mV_SensorTEMP  >4.11 && mV_SensorTEMP < 4.50)
                   {Ref_Temp_mV= 70.0;} //4.19mV 

if (mV_SensorTEMP  >4.51 && mV_SensorTEMP < 4.80)
                   {Ref_Temp_mV= 80.0;} //4.60mV 

if (mV_SensorTEMP >4.81 && mV_SensorTEMP < 4.87)
                   {Ref_Temp_mV= 90.0;} //4.86mV

if (mV_SensorTEMP >4.88 && mV_SensorTEMP < 4.90)
                   {Ref_Temp_mV= 100.0;} //4.90mV

if (mV_SensorTEMP >4.90)
                   {Ref_Temp_mV= 110.0;} //4.91mV
 
  //lcd.setCursor(0,3);
  //lcd.print(VAR_PotTEMP);
  //lcd.setCursor(16,3);
  //lcd.print(VAR_SensorTEMP);
  Serial.print("Temperatura:"); 
  Serial.print(Ref_Temp_mV); 
  Serial.println("C"); 

float Ref_Temp_Pote;

if (VAR_PotTEMP  > 0 && VAR_PotTEMP < 90)
                   {Ref_Temp_Pote= 0.0;} //1.40mV

if (VAR_PotTEMP  > 91 && VAR_PotTEMP < 190)
                   {Ref_Temp_Pote= 10.0;} //1.79mV                  
  
if (VAR_PotTEMP  > 191 && VAR_PotTEMP < 290)
                   {Ref_Temp_Pote= 20.0;} //2.18mV
                    
if (VAR_PotTEMP  > 291 && VAR_PotTEMP < 398)
                   {Ref_Temp_Pote= 30.0;} //2.57mV

if (VAR_PotTEMP  > 399 && VAR_PotTEMP < 495)
                   {Ref_Temp_Pote= 40.0;} //2.97mV

if (VAR_PotTEMP  > 496 && VAR_PotTEMP < 597)
                   {Ref_Temp_Pote= 50.0;} //3.37mV

if (VAR_PotTEMP  > 598 && VAR_PotTEMP < 699)
                   {Ref_Temp_Pote= 60.0;} //3.78mV                                                       

if (VAR_PotTEMP  > 700 && VAR_PotTEMP < 810)
                   {Ref_Temp_Pote= 70.0;} //4.19mV 

if (VAR_PotTEMP  > 811 && VAR_PotTEMP < 920)
                   {Ref_Temp_Pote= 80.0;} //4.60mV 

if (VAR_PotTEMP > 921 && VAR_PotTEMP < 990)
                   {Ref_Temp_Pote= 90.0;} //4.86mV

if (VAR_PotTEMP > 991 && VAR_PotTEMP < 1005)
                   {Ref_Temp_Pote= 100.0;} //4.90mV

if (VAR_PotTEMP >1006)
                   {Ref_Temp_Pote= 110.0;} //4.91mV

lcd.setCursor(12,3);
lcd.print("Set:");
lcd.print(Ref_Temp_Pote);
     
if(Ref_Temp_mV <= Ref_Temp_Pote)
        { 
        lcd.setCursor(12,1);
        lcd.print("Tem:");
        lcd.print(Ref_Temp_mV);
        digitalWrite(Relay_NIVEL_TEMP, LOW);
        }
        else
        { 
        lcd.setCursor(12,1);
        lcd.print("Tem:ALTA");
        digitalWrite(Relay_NIVEL_TEMP, HIGH);
        }            
           
}
////////////////////////////////////////////// 
////////////////////////////////////////////// 
void CtrlSERIE_SEGURIDAD()
{
  ///////////////// FLUJO /////////////////
if (val_SensorFLUJO == LOW) 
       {
       digitalWrite(Relay_FLUJO, LOW); 
       lcd.setCursor(0,2);
       lcd.print("Flujo:SI");
       }
    else
       {
       digitalWrite(Relay_FLUJO, HIGH); 
       lcd.setCursor(0,2);
       lcd.print("Flujo:NO");
       }

  ///////////////// PRESION_DIFERENCIAL /////////////////
if (val_SensorPRESION_DIF == LOW) 
       {
       digitalWrite(Relay_PRESION, LOW);
       lcd.setCursor(12,2);
       lcd.print("Pre:OK"); 
       }
    else
       {
       digitalWrite(Relay_PRESION, HIGH);
       lcd.setCursor(12,2);
       lcd.print("Pre:OKCP"); 
       }

  ///////////////// PRESION_MAXIMA /////////////////
if (val_SensorPRESION_MAX == LOW) 
       {
       digitalWrite(Relay_PRESION, LOW); 
       lcd.setCursor(12,2);
       lcd.print("Pre:OK");
       }
    else
       {
       digitalWrite(Relay_PRESION, HIGH);
       lcd.setCursor(12,2);
       lcd.print("Pre:ALTA"); 
       }
}
////////////////////////////////////////////// 
////////////////////////////////////////////// 
