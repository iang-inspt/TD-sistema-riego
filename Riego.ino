const int relayPin = A5;

const int HUMIDITY_THRESHOLD = 50;

// VARIABLES DEL RIEGO (horario de riego automático)

int wateringHour = 12;
int wateringMinute = 0;
int wateringDuration = 2;

bool isWatering = false;

unsigned long wateringStartTime = 0;
unsigned long wateringCycleDuration = 0;
bool scheduledCycleChecked = false;

void setupWatering()
{
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, LOW);
}

// CONTROL DEL RIEGO

void stopWatering()
{
    digitalWrite(relayPin, LOW);
    isWatering = false;
}

void updateWatering(int humidity)
{
    unsigned long now = millis();
    if (isWatering && (humidity >= HUMIDITY_THRESHOLD ||
                       now - wateringStartTime >= wateringCycleDuration))
        stopWatering();

    bool scheduledTime =
        currentHour == wateringHour &&
        currentMinute == wateringMinute;

    if (!scheduledTime)
    {
        scheduledCycleChecked = false;
        return;
    }

    if (scheduledCycleChecked || currentSecond >= 5)
        return;

    scheduledCycleChecked = true;
    if (isWatering || humidity >= HUMIDITY_THRESHOLD)
        return;

    wateringStartTime = now;
    wateringCycleDuration = (unsigned long)wateringDuration * 60000UL;
    isWatering = true;
    digitalWrite(relayPin, HIGH);
}
