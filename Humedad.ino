const int sensorPin = A4;

// Calibracion del sensor capacitivo.
const int SOIL_DRY_RAW = 512; //valor en seco
const int SOIL_WET_RAW = 205; //valor con maxima humedad

void setupHumidity()
{
    pinMode(sensorPin, INPUT);
}

// SENSOR - Lectura de Humedad

int getHumidity()
{
    int raw = analogRead(sensorPin);
    int humidity = constrain(map(raw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100), 0, 100);

    static unsigned long lastSensorReport = 0;
    unsigned long now = millis();
    if (now - lastSensorReport >= 1000UL)
    {
        lastSensorReport = now;
        Serial.print(F("A4: "));
        Serial.print(raw);
        Serial.print(F(" | Humedad: "));
        Serial.print(humidity);
        Serial.println('%');
    }

    return humidity;
}
