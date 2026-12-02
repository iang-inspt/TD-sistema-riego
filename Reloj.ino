// VARIABLES DEL RELOJ

int currentHour = 0;
int currentMinute = 0;
int currentSecond = 0;

static unsigned long lastClockUpdate = 0;

// RELOJ
void updateClock()
{
    unsigned long now = millis();
    if(now-lastClockUpdate>=1000)
    {
        lastClockUpdate = now;
        currentSecond++;
        if(currentSecond>=60)
        {
            currentSecond=0;
            currentMinute++;
            if(currentMinute>=60)
            {
                currentMinute=0;
                currentHour++;
                if(currentHour>=24)
                    currentHour=0;
            }
        }
    }
}

void setClock(int hour, int minute)
{
    currentHour = hour;
    currentMinute = minute;
    currentSecond = 0;
    lastClockUpdate = millis();
}
