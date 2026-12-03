const int LDR_PIN = 34;  // ADC1 input-only pin
const int LED_PIN = 2;
const int DARK_THRESHOLD = 2000;
void setup()
{Serial.begin(115200);
pinMode(LED_PIN, OUTPUT);}

void loop()
{
    int ldrvalue=analogRead(LDR_PIN);
    Serial.print("LDR value: ");
    Serial.println(ldrvalue);

    if (ldrvalue < DARK_THRESHOLD)
    {
        digitalWrite(LED_PIN, HIGH);
    }
    else
    {
        digitalWrite(LED_PIN, LOW); 
    }

    delay(500);
}
