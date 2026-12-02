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
Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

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

// VARIABLES AUXILIARES
int tempValue = 0;
int pendingHour = 0;
int pendingWateringHour = 0;
int pendingWateringMinute = 0;
bool clockConfigured = false;

String lastLine1 = "";
String lastLine2 = "";

const unsigned long wateringScheduleDisplayDuration = 4000UL;
bool showingWateringSchedule = false;
unsigned long wateringScheduleShownAt = 0;

void showMessage(String l1, String l2 = "");

// FORMATO DE HORA
String formatTime(int h,int m,int s)
{
    char buffer[9];
    sprintf(buffer,"%02d:%02d:%02d",h,m,s);
    return String(buffer);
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
    const unsigned long humidityDisplayInterval = 1000UL;
    static int displayedHumidity = -1;
    static unsigned long lastHumidityDisplayUpdate = 0;
    unsigned long now = millis();
    if (showingWateringSchedule)
    {
        if (now - wateringScheduleShownAt < wateringScheduleDisplayDuration)
            return;

        showingWateringSchedule = false;
    }

    if (displayedHumidity < 0 || now - lastHumidityDisplayUpdate >= humidityDisplayInterval)
    {
        displayedHumidity = humidity;
        lastHumidityDisplayUpdate = now;
    }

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
        unsigned long elapsed = millis() - wateringStartTime;
        unsigned long remaining = elapsed < wateringCycleDuration
            ? (wateringCycleDuration - elapsed + 999UL) / 1000UL
            : 0;
        line2 =
            "H:" + String(displayedHumidity) +
            "% R:" + String(remaining/60) +
            "m" + String(remaining%60) + "s";
    }
    else
    {
        line2 =
            "H:" + String(displayedHumidity) +
            "%" +
            (digitalRead(relayPin)
                ? " RIEGO ON"
                : " RIEGO OFF");
    }

    if(line2!=lastLine2)
    {
        lcd.setCursor(0,1);
        lcd.print(line2);
        for (unsigned int i = line2.length(); i < 16; i++)
            lcd.print(' ');

        lastLine2=line2;
    }

}

void setupInterface()
{
    lcd.begin(16, 2);
}

void showStartupScreen()
{
    showMessage("Sistema de Riego", "Automatico");
    delay(2000);
    currentState = SET_HOUR;
    showHourSetup();
}

// PROCESAMIENTO DEL TECLADO
void processKey(char key)
{
    if(key == NO_KEY)
        return;

    if (key == 'D' && clockConfigured && currentState != SHOW_TIME)
    {
        tempValue = 0;
        currentState = SHOW_TIME;
        return;
    }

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
            pendingHour = tempValue;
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
            showMessage("Hora configurada", formatTime(pendingHour, tempValue, 0));
            delay(2000);
            setClock(pendingHour, tempValue);
            clockConfigured = true;
            tempValue = 0;
            currentState = SHOW_TIME;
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
            pendingWateringHour = tempValue;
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
            pendingWateringMinute = tempValue;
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

            wateringHour = pendingWateringHour;
            wateringMinute = pendingWateringMinute;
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

        // 'C' -> Configurar reloj
        if(key=='C')
        {
            tempValue=0;
            currentState=SET_HOUR;
            showHourSetup();

        }

        // 'B' -> consultar horario de riego
        else if (key == 'B')
        {
            char schedule[6];
            snprintf(schedule, sizeof(schedule), "%02d:%02d",
                     wateringHour, wateringMinute);
            showMessage("Horario de riego", schedule);
            showingWateringSchedule = true;
            wateringScheduleShownAt = millis();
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

bool updateInterface()
{
    if (clockConfigured && currentState != SHOW_TIME)
        updateClock();
    processKey(keypad.getKey());
    if (currentState != SHOW_TIME)
        showingWateringSchedule = false;
    return currentState == SHOW_TIME;
}
