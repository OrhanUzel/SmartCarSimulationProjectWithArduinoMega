#include <DHT.h>
#include <LiquidCrystal.h>//import işlemleri

const int deneme_motor_1=39;
const int deneme_motor_2=40;

bool motor_calisiyor=false;
bool yakit_bitti=false;
bool yakit_yeterli=false;

int pot_val;//for potantiometer
float temp;// for tempareture
int temp_int;
int ldr_value;//The value from ldr sensor for headlight control
bool headlight_open=false;
bool air_condition_on=false;

// LED Işıklar
const int led_red=30;
const int led_blue=32;
const int led_yellow=34;
const int led_reds=46;

const int led_rgb_red=35;
const int led_rgb_green=36;
const int led_rgb_blue=37;

int basildimi_motor_calistira=0;
//button ve switchler
const int switch_kapilar=51;
const int switch_emniyet_kemeri=52;
const int button_motoru_calistir =53;
int button_status=0;
//sensörler

const int sensor_ldr_pin=A0;
const int DHT11_PIN=50;
DHT dht(DHT11_PIN,DHT11);

//LCD Ekran
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// DC Motor
const int motor_pin_1=22;//Motor için  
const int motor_pin_2= 23;//motor için

const int motor_klima_pin_1=24;//Klima motoru için
const int motor_klima_pin_2=25;


//Buzzer
const int buzzer_pin=38;

//Potensiyometre
const int potensiyometre_pin=A6;

//const int lm35_pin=A9;


void setup() {
  // Seri port başlatma (hata ayıklama için)
  Serial.begin(9600);

  pinMode(button_motoru_calistir,INPUT_PULLUP);
  pinMode(led_blue,OUTPUT);

  pinMode(switch_emniyet_kemeri, INPUT_PULLUP);
  pinMode(switch_kapilar, INPUT_PULLUP);
  pinMode(led_yellow,OUTPUT);
  pinMode(led_red, OUTPUT);
  pinMode(led_reds, OUTPUT);
  
  pinMode(led_rgb_red, OUTPUT);
  pinMode(led_rgb_green,OUTPUT);
  pinMode(led_rgb_blue, OUTPUT);
  
  // LCD başlatma
  lcd.begin(16, 2);
  lcd.clear();
  //lcd.setCursor(0, 0);

  //sensör başlatma 
  dht.begin();
  

  //motor başlatma 
  pinMode(deneme_motor_1, OUTPUT);
  pinMode(deneme_motor_2, OUTPUT);

  pinMode(motor_pin_1, OUTPUT);
  pinMode(motor_pin_2, OUTPUT);
  
  pinMode(motor_klima_pin_1,OUTPUT);//klima motoru tanımlama
  pinMode(motor_klima_pin_2,OUTPUT);

  //Buzzer tanımlama
  pinMode(buzzer_pin, OUTPUT);
  
  // Potensiyometre tanımlama
  pinMode(potensiyometre_pin, INPUT);

}

void loop() {
   
  //digitalWrite(deneme_motor_1, HIGH);
  //digitalWrite(deneme_motor_2,HIGH);
  seat_belt_check();
  doors_closed_check();
  air_condition();
  pot_val=analogRead(potensiyometre_pin);
  fuel_status(pot_val);
  
  if(digitalRead(button_motoru_calistir)==1){
    delay(300);
    start_engine(pot_val);
    digitalWrite(led_reds, HIGH);

  }
  else{
    digitalWrite(led_reds, LOW);
  }
  
  headlight();//for car headlight autocontrol
  
  
}//LOOP END
     
    //Starting engine process
void start_engine(int pot_val){
  
  if(motor_calisiyor==false){
    delay(50);
  //pot_val=analogRead(potensiyometre_pin);

    if(pot_val==0){
      motor_calisiyor=false;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Yakit Bitti");
      lcd.setCursor(0,1);
      lcd.print("Motor Calisamaz");
      delay(2500);
    }
    else if (digitalRead(switch_kapilar)==0 && digitalRead(switch_emniyet_kemeri)==0 && pot_val!=0) {
        delay(5);
        motor_calisiyor=true;
        digitalWrite(led_reds, HIGH);
        digitalWrite(deneme_motor_1, HIGH);
        delay(50);//önceden yoktu delay işlemi//500 idi
       // digitalWrite(motor_pin_2, LOW); 
        
        
    }
    else if(digitalRead(switch_kapilar)==1 && digitalRead(switch_emniyet_kemeri)==1){
      delay(5);
      motor_calisiyor=false;
      digitalWrite(buzzer_pin, HIGH);//buzzer çalsın
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Kemerini Tak!");
      lcd.setCursor(0,1);
      lcd.print("Kapilari Kapat!");
      delay(5000);
      digitalWrite(buzzer_pin, LOW);//buzzer çalsın    
    }
    else if(digitalRead(switch_kapilar)==1){
      delay(5);
      motor_calisiyor=false;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Uyari: Kapi Acik");
      lcd.setCursor(0,1);
      lcd.print("Motor Calismaz");
      delay(5000); 
    }
    else if(digitalRead(switch_emniyet_kemeri)==1){
      delay(5);
      motor_calisiyor=false;
      digitalWrite(buzzer_pin, HIGH);//buzzer çalsın
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Emniyet Kemeri");
      lcd.setCursor(0,1);
      lcd.print("Takili Degil!");
      delay(5000);
      digitalWrite(buzzer_pin,LOW);

    }
    else{
      motor_calisiyor=false;
    }

  }
 



}
    //Checking for seat belt 
void seat_belt_check(){
  delay(50);
  if(digitalRead(switch_emniyet_kemeri)==0){
    digitalWrite(led_red, LOW);
    digitalWrite(buzzer_pin, LOW);  // Buzzer çalmasın
  }
  else{ //emniyet kemeri takılı değil
    if(yakit_bitti==false){
      digitalWrite(led_red, HIGH);
      if(motor_calisiyor==true){
       digitalWrite(buzzer_pin, HIGH);// motor çalışıyorken emniyet kemeri çıkartılırsa buzzer çalsın
       lcd.clear();
       lcd.setCursor(0,0);
       lcd.print("Emniyet Kemerinizi");
       lcd.setCursor(0,1);
       lcd.print("   Takiniz !");
       delay(2000);
      }
    //digitalWrite(led_red, HIGH);
    //digitalWrite(buzzer_pin, HIGH);//buzzer çalsın
    
    }
    
  }
}
    //Checking for are doors closed
void doors_closed_check(){
  delay(50);
  if(digitalRead(switch_kapilar)==0){
    analogWrite(led_rgb_red, 0);   
    analogWrite(led_rgb_green, 0); 
    analogWrite(led_rgb_blue, 0);      
  }
  else{
    if(yakit_bitti==false){
    analogWrite(led_rgb_red, 255);   
    analogWrite(led_rgb_green, 0); 
    analogWrite(led_rgb_blue, 150);
    }  
  }
  
}

    //For stop the car engine
void stop_engine(){
   delay(50);
   if(motor_calisiyor==true){
     digitalWrite(deneme_motor_1,LOW);//motor_pin_1 idi
     //digitalWrite(motor_pin_2, LOW);
     motor_calisiyor=false;
     yakit_bitti=true;
   }
}

    //Fuel state control section
void fuel_status(int pot_val){
    //pot_val=analogRead(potensiyometre_pin);
    delay(50);
    if(pot_val<50 && pot_val!=0){
      yakit_bitti=false;
      digitalWrite(led_yellow, HIGH);
      delay(500);
      digitalWrite(led_yellow,LOW);
      //delay(400);
      lcd.clear();
      lcd.setCursor(0,0); 
      lcd.print("Kritik: Yakit"); 
      lcd.setCursor(0,1);
      lcd.print("Cok Az %");
      lcd.print(pot_val/10);
      delay(1000);     
    }
    else if(pot_val<100 && pot_val!=0){
      yakit_bitti=false;
      digitalWrite(led_yellow, HIGH);
      lcd.clear();
      lcd.setCursor(0,0); 
      lcd.print("Uyari: Yakit Se");
      lcd.setCursor(0,1);
      lcd.print("viyesi Dusuk %");
      lcd.print(pot_val/10);
      delay(1000);  
    }
    else if(pot_val==0){
      yakit_bitti=true;
      digitalWrite(led_yellow,LOW);//ledleri söndürme
      stop_engine();//Motoru durdurma
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Yakit Bitti");
      lcd.setCursor(0,1);
      lcd.print("Motor Durdu");
      
      delay(1000);
      //delay(2000);
    }
    else{ // düzeltilebilir
      
      yakit_bitti=false;
      //yakit_yeterli=true;
      digitalWrite(led_yellow, LOW);
     // lcd.clear();
     // lcd.setCursor(0,0);
     // lcd.print("yakit seviyesi");
     // lcd.setCursor(0,1);     
     // lcd.print("%");
     // lcd.print(pot_val/10);
     // delay(1000);  
      
    }
     
}
    //Air condition section
void air_condition(){
  delay(5);
  temp=dht.readTemperature();
  temp_int=temp;
  if(temp>25){
    air_condition_on=true;
    digitalWrite(deneme_motor_2,HIGH);// motor_klima_pin_1 idi
    lcd.clear();  
    lcd.setCursor(0,0); 
    lcd.print("Sicaklik:");
    lcd.print(temp_int);
    lcd.write("\xDF");//derece işareti için
    lcd.print("C");
    lcd.setCursor(0,1);
    lcd.print("Klima Acildi");
    delay(1000);
    digitalWrite(motor_klima_pin_2,LOW);
    
    //delay(1000);
  }
  else{
    if(air_condition_on==true){
      air_condition_on=false;
      digitalWrite(deneme_motor_2,LOW); //motor_klima_pin_1 idi
      //digitalWrite(motor_klima_pin_2,LOW);
      lcd.clear();  
      lcd.setCursor(0,0); 
      lcd.print("Klima Kapatildi");
      delay(3000);
      
    }
  }
  
  //float hum=dht.readHumidity();

   

}
    //Automatic headlight control with ldr sensor
void headlight(){
  //LDR sensörü işlemleri
   
   ldr_value = analogRead(sensor_ldr_pin); // 0 (karanlık) - 1023 (aydınlık)
   delay(10);
   // lcd.print(ldr_value);
   // delay(4000);
    if(yakit_bitti==true){
       digitalWrite(led_blue,LOW);
       headlight_open=false;
    }
    else{

    
    if(ldr_value<=250 && headlight_open==false){//yakıt var
    headlight_open=true;
    digitalWrite(led_blue,HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Farlar Acik");
    delay(2000);
    //digitalWrite(led_blue, HIGH);
    }
    else{
      if(ldr_value>250 && headlight_open==true){
        digitalWrite(led_blue,LOW);
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Farlar Kapandi");
        headlight_open=false;
        delay(2000);
        
        }
      }


   } 
}





