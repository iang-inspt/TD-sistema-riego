#include <LiquidCrystal.h>
#include <Keypad.h>

// Funciones
void setupHumidity();
int getHumidity();
void setupWatering();
void updateWatering(int humidity);
void stopWatering();
void setupInterface();
void showStartupScreen();
bool updateInterface();
void displayMainScreen(int humidity);

// Estado del riego consultado por la pantalla principal.
extern const int relayPin;
extern int wateringHour;
extern int wateringMinute;
extern int wateringDuration;
extern bool isWatering;
extern unsigned long wateringStartTime;
extern unsigned long wateringCycleDuration;

// Hora actual - Reloj.ino.
extern int currentHour;
extern int currentMinute;
extern int currentSecond;
void updateClock();
void setClock(int hour, int minute);

void setup()
{
    Serial.begin(9600);
    setupInterface();
    setupHumidity();
    setupWatering();
    showStartupScreen();
}

void loop()
{
    if (!updateInterface())
    {
        if (isWatering)
            stopWatering();
        return;
    }

    updateClock();
    int humidity = getHumidity(); //desde Humedad.ino
    updateWatering(humidity); // desde Riego.ino
    displayMainScreen(humidity); //Interfaz.ino
}
