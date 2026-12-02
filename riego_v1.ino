#include <LiquidCrystal.h>
#include <Keypad.h>

// CONFIGURACIÓN DE PINES

const int sensorPin = A4;
const int relayPin  = A5;

const int HUMIDITY_THRESHOLD = 50;

// Configuracion de LCD
LiquidCrystal lcd(13, 12, A0, A1, A2, A3);

// KEYPAD matriz
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3,2};

Keypad keypad =
Keypad(makeKeymap(keys),
       rowPins,
       colPins,
       ROWS,
       COLS);

// ESTADOS

enum State
{
    SET_HOUR, //set de hora actual, hora
    SET_MINUTE,//set de hora actual, minuto

    SET_WATER_HOUR,//set de hora de riego, hora
    SET_WATER_MINUTE,//se de hora de riego, minuto
    SET_WATER_DURATION,//duracion de riego

    SHOW_TIME//estado normal, muestra hora
};

State currentState = SET_HOUR;

// VARIABLES DEL RELOJ

int currentHour = 0;
int currentMinute = 0;
int currentSecond = 0;

unsigned long lastClockUpdate = 0;

// VARIABLES DEL RIEGO (horario de riego automático)

int wateringHour = 12;
int wateringMinute = 0;
int wateringDuration = 5;

bool isWatering = false;

unsigned long wateringEndTime = 0;

// VARIABLES AUXILIARES

int tempValue = 0;

String lastLine1 = "";
String lastLine2 = "";

// DECLARACIONES

void processKey(char key);
void updateClock();
int getHumidity();
void updateWatering();
void controlRelay(int humidity);
void displayMainScreen(int humidity);
void showHourSetup();
void showMinuteSetup();
void displayNumberInput(int value);
void showMessage(String l1, String l2 = "");
String formatTime(int h,int m,int s);

// FORMATO DE HORA

String formatTime(int h,int m,int s)
{
    char buffer[9];
    sprintf(buffer,"%02d:%02d:%02d",h,m,s);
    return String(buffer);
}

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

// SENSOR

int getHumidity()
{
    int raw = analogRead(sensorPin);
    return map(raw, 0,1023,0,100);
}
// CONTROL DEL RIEGO

void updateWatering()
{
    unsigned long now = millis();
    bool scheduledTime =
        currentHour==wateringHour &&
        currentMinute==wateringMinute &&
        currentSecond<5;
    if(scheduledTime && !isWatering)
    {
        isWatering=true;
        wateringEndTime =
            now +
            ((unsigned long)wateringDuration*60000UL);
    }

    if(isWatering && now>=wateringEndTime)
    {
        isWatering=false;
    }
}

// CONTROL DEL RELAY

void controlRelay(int humidity)
{
    bool relayOn =
            humidity<HUMIDITY_THRESHOLD||isWatering;
		digitalWrite(relayPin,relayOn ? HIGH : LOW);
}

// FUNCIONES LCD

void showMessage(String line1,
                 String line2)
{
    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print(line1);

    lcd.setCursor(0,1);
    lcd.print(line2);

    lastLine1=line1;
    lastLine2=line2;

}

void displayNumberInput(int value)
{

    lcd.setCursor(0,1);
    lcd.print("                ");

    lcd.setCursor(0,1);
    lcd.print(value);

}

void showHourSetup()
{

    showMessage(
        "Hora (0-23):",
        "# Confirmar");

}

void showMinuteSetup()
{

    showMessage(
        "Minutos (0-59):",
        "# confirmar");

}

// PANTALLA PRINCIPAL

void displayMainScreen(int humidity)
{
    String line1 =
        "Hora: " +
        formatTime(currentHour,
                   currentMinute,
                   currentSecond);
    
  if(line1!=lastLine1)
    {
        lcd.setCursor(0,0);
        lcd.print("                ");
        lcd.setCursor(0,0);
        lcd.print(line1);

        lastLine1=line1;
    }

    String line2;
    if(isWatering)
    {
        unsigned long remaining =
            (wateringEndTime-millis())/1000;
        line2 =
            "H:" +
            String(humidity) +
            "% R:" +
            String(remaining/60) +
            "m" +
            String(remaining%60) +
            "s";
    }
    else
    {
        line2 =
            "H:" +
            String(humidity) +
            "%" +
            (digitalRead(relayPin)
                ? " RIEGO ON"
                : " RIEGO OFF");
    }

    if(line2!=lastLine2)
    {
        lcd.setCursor(0,1);
        lcd.print("                ");
        lcd.setCursor(0,1);
        lcd.print(line2);

        lastLine2=line2;
    }

}

// SETUP
void setup()
{
    lcd.begin(16,2);

    pinMode(sensorPin, INPUT);

    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, LOW);

    showMessage("Sistema de Riego",
                "Automatico");

    delay(2000);

    currentState = SET_HOUR;

    showHourSetup();
}

// PROCESAMIENTO DEL TECLADO
void processKey(char key)
{
    if(key == NO_KEY)
        return;
    switch(currentState)
    {

      // CONFIGURACIÓN HORA

    case SET_HOUR:
        if(key>='0' && key<='9')
        {
            tempValue = tempValue*10 + (key-'0');
          
            if(tempValue>23)
                tempValue=23;

            displayNumberInput(tempValue);
        }

        else if(key=='#')
        {
            currentHour = tempValue;
            tempValue = 0;
            currentState = SET_MINUTE;
            showMinuteSetup();
        }
        break;

    // CONFIGURACIÓN MINUTOS

    case SET_MINUTE:

        if(key>='0' && key<='9')
        {
            tempValue = tempValue*10 + (key-'0');
            if(tempValue>59)
                tempValue=59;
            displayNumberInput(tempValue);
        }

        else if(key=='#')
        {
            currentMinute = tempValue;
            currentSecond = 0;
            tempValue = 0;
            currentState = SHOW_TIME;
            showMessage(
                "Hora configurada",
                formatTime(currentHour,
                           currentMinute,
                           currentSecond));
            delay(2000);
            lcd.clear();
        }
        break;

    // CONFIGURAR HORA DE RIEGO

    case SET_WATER_HOUR:
        if(key>='0' && key<='9')
        {
            tempValue = tempValue*10 + (key-'0');

            if(tempValue>23)
                tempValue=23;

            displayNumberInput(tempValue);
        }

        else if(key=='#')
        {
            wateringHour = tempValue;
            tempValue = 0;
            currentState = SET_WATER_MINUTE;
            showMessage(
                "Minuto riego",
                "# confirmar");
        }
        break;

    // CONFIGURAR MINUTO RIEGO

    case SET_WATER_MINUTE:

        if(key>='0' && key<='9')
        {
            tempValue = tempValue*10 + (key-'0');
            if(tempValue>59)
                tempValue=59;
            displayNumberInput(tempValue);
        }
        else if(key=='#')
        {
            wateringMinute = tempValue;
            tempValue = 0;
            currentState = SET_WATER_DURATION;
            showMessage(
                "Duracion(min)",
                "# confirmar");
        }
        break;

    // CONFIGURAR DURACIÓN

    case SET_WATER_DURATION:
        if(key>='0' && key<='9')
        {
            tempValue = tempValue*10 + (key-'0');
            if(tempValue>120)
                tempValue=120;
            displayNumberInput(tempValue);
        }
        else if(key=='#')
        {
            if(tempValue==0)
                tempValue=1;

            wateringDuration = tempValue;
            tempValue = 0;
            currentState = SHOW_TIME;
            showMessage(
                "Riego Config.",
                String(wateringHour)
                + ":"
                + (wateringMinute<10 ? "0" : "")
                + String(wateringMinute)
                + " "
                + String(wateringDuration)
                + " min");
            delay(2500);
            lcd.clear();
        }
        break;

    // FUNCIONAMIENTO NORMAL
    case SHOW_TIME:

        // '*' -> volver a configurar reloj

        if(key=='*')
        {
            tempValue=0;
            currentState=SET_HOUR;
            showHourSetup();

        }

        // 'A' -> configurar riego
        else if(key=='A')
        {
            tempValue=0;
            currentState=SET_WATER_HOUR;
            showMessage(
                "Hora riego",
                "# confirmar");
        }
        break;
    }
}

// LOOP PRINCIPAL
void loop()
{
    // Leer una tecla del teclado
    char key = keypad.getKey();

    // Procesar la entrada del usuario
    processKey(key);

    // Mientras se está configurando el reloj o el riego
    // no se ejecuta la lógica principal.
    if (currentState != SHOW_TIME)
        return;

    // Actualizar el reloj interno
    updateClock();

    // Leer la humedad del suelo
    int humidity = getHumidity();

    // Actualizar el estado del riego programado
    updateWatering();

    // Decidir el estado del relé
    controlRelay(humidity);

    // Actualizar la pantalla LCD
    displayMainScreen(humidity);
}