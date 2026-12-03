#define Sensor 8
void setup()
{pinMode(Sensor,INPUT);
pinMode(13,OUTPUT);
}
void loop()
{int s=digitalRead(Sensor);
if(s==1)
{digitalWrite(13,HIGH);}
else
{digitalWrite(13,LOW);}
}
