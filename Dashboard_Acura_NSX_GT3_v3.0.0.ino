
// ==================================================
// Project: Dashboard_Acura_NSX_GT3
// Version: 3.0.0
//
// Bosch DDU 10 inspired dashboard
// ESP32 + ILI9341 + MCP23017
// ==================================================

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>


// ==================================================
// 1. Display configuration
// ==================================================

#define TFT_MOSI 13
#define TFT_MISO 12
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1
#define TFT_BL   21

SPIClass Display_SPI(HSPI);

Adafruit_ILI9341 tft(
    &Display_SPI,
    TFT_DC,
    TFT_CS,
    TFT_RST
);


// ==================================================
// 2. MCP23017 configuration
// ==================================================

#define SDA_PIN 23
#define SCL_PIN 18
#define MCP23017 0x20

#define IODIRA 0x00
#define IODIRB 0x01
#define OLATA  0x14
#define OLATB  0x15


// ==================================================
// 3. Dashboard colours
// ==================================================

#define BLACK  0x0000
#define WHITE  0xFFFF
#define BORDER 0xAD75
#define DARK   0x2126
#define LIGHT  0xC69A
#define RED    0xF800
#define DARK_RED 0x4800


// ==================================================
// 4. RPM and gear configuration
// ==================================================

const int MIN_RPM   = 3000;
const int MAX_RPM   = 7800;
const int SHIFT_RPM = 4800;

const int RPM_STEP    = 100;
const int RPM_DELAY   = 10;
const int SHIFT_DELAY = 10;

const int MAX_GEAR = 6;

int Gear = 0;
int RPM = 0;
int Speed = 0;

int Old_Gear = -1;
int Old_Speed = -1;
int Old_LED = -1;
int Old_RPM_Bar = -1;

bool Shifting = false;

unsigned long RPM_Timer = 0;
unsigned long Shift_Timer = 0;
unsigned long Display_Timer = 0;
unsigned long Start_Timer = 0;


// ==================================================
// 5. Simulated vehicle data
// ==================================================

float Pressure_FL = 1.65;
float Pressure_FR = 1.65;
float Pressure_RL = 1.65;
float Pressure_RR = 1.65;

float Fuel_Remain = 8.73;
float Fuel_Lap = 4.23;

int TCS = 4;
int ABS = 4;
int TC_Cut = 0;

const unsigned long Lap_Times[] =
{
    94236,
    92123
};

int Lap_Index = 0;

unsigned long Lap_Start = 0;
unsigned long Current_Lap = 0;
unsigned long Previous_Lap = 0;


// ==================================================
// 6. MCP23017 communication
// ==================================================

bool writeRegister(byte reg, byte data)
{
    Wire.beginTransmission(MCP23017);
    Wire.write(reg);
    Wire.write(data);

    return Wire.endTransmission() == 0;
}


// ==================================================
// 7. External RPM LEDs
// ==================================================

void updateLEDs()
{
    int Number_LED = map(
        RPM,
        MIN_RPM,
        MAX_RPM,
        0,
        16
    );

    Number_LED = constrain(Number_LED, 0, 16);

    if (Number_LED == Old_LED)
    {
        return;
    }

    uint16_t LED_Data = 0;

    for (int i = 0; i < Number_LED; i++)
    {
        LED_Data |= (1UL << i);
    }

    // Write both output ports in one transaction
    Wire.beginTransmission(MCP23017);

    Wire.write(OLATA);
    Wire.write(LED_Data & 0xFF);
    Wire.write((LED_Data >> 8) & 0xFF);

    if (Wire.endTransmission() == 0)
    {
        Old_LED = Number_LED;
    }
}


// ==================================================
// 8. Centred text
// ==================================================

void drawText(
    const char *Text,
    int X,
    int Y,
    int Width,
    int Text_Size,
    uint16_t Colour = WHITE
)
{
    int Text_Width = strlen(Text) * 6 * Text_Size;

    tft.setTextSize(Text_Size);
    tft.setTextColor(Colour, BLACK);

    tft.setCursor(
        X + (Width - Text_Width) / 2,
        Y
    );

    tft.print(Text);
}


// ==================================================
// 9. Draw rectangular data field
// ==================================================

void drawField(
    int X,
    int Y,
    int Width,
    int Height,
    const char *Label
)
{
    tft.drawRect(
        X,
        Y,
        Width,
        Height,
        BORDER
    );

    tft.drawFastHLine(
        X,
        Y + 17,
        Width,
        BORDER
    );

    drawText(Label, X, Y + 5, Width, 1);
}


// ==================================================
// 10. Draw RPM scale
// ==================================================

void drawRPMScale()
{
    drawText("RPM", 0, 3, 320, 1);

    for (int i = 0; i <= 8; i++)
    {
        int X = 8 + i * 38;

        char Buffer[8];

        snprintf(
            Buffer,
            sizeof(Buffer),
            "%d",
            i * 1000
        );

        int Text_X = X - strlen(Buffer) * 3;

        Text_X = constrain(
            Text_X,
            0,
            320 - (int)strlen(Buffer) * 6
        );

        tft.setTextSize(1);

        tft.setTextColor(
            i == 8 ? RED : WHITE,
            BLACK
        );

        tft.setCursor(Text_X, 17);
        tft.print(Buffer);

        tft.drawFastVLine(
            X,
            27,
            6,
            WHITE
        );
    }

    tft.drawFastHLine(
        8,
        33,
        304,
        WHITE
    );
}


// ==================================================
// 11. Update graphical RPM bar
// ==================================================

void updateRPMBar()
{
    int Segments = map(RPM, 0, 8000, 0, 40);

    Segments = constrain(Segments, 0, 40);

    if (Segments == Old_RPM_Bar)
    {
        return;
    }

    for (int i = 0; i < 40; i++)
    {
        bool Active = i < Segments;
        bool Old_Active = i < Old_RPM_Bar;

        // Only redraw segments that change
        if (Old_RPM_Bar >= 0 &&
            Active == Old_Active)
        {
            continue;
        }

        uint16_t Colour;

        if (i >= 37)
        {
            Colour = Active ? RED : DARK_RED;
        }
        else
        {
            Colour = Active ? LIGHT : DARK;
        }

        int X = 8 + i * 304 / 40;

        int Width =
            (i + 1) * 304 / 40 -
            i * 304 / 40 - 1;

        tft.fillRect(
            X,
            36,
            Width,
            12,
            Colour
        );
    }

    Old_RPM_Bar = Segments;
}


// ==================================================
// 12. Draw tyre pressure and fuel fields
// ==================================================

void drawVehicleData()
{
    char Buffer[12];

    // Front left tyre
    drawField(8, 52, 48, 50, "Pres FL");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Pressure_FL);

    drawText(Buffer, 8, 78, 48, 2);

    // Front right tyre
    drawField(56, 52, 48, 50, "Pres FR");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Pressure_FR);

    drawText(Buffer, 56, 78, 48, 2);

    // Rear left tyre
    drawField(8, 102, 48, 50, "Pres RL");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Pressure_RL);

    drawText(Buffer, 8, 128, 48, 2);

    // Rear right tyre
    drawField(56, 102, 48, 50, "Pres RR");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Pressure_RR);

    drawText(Buffer, 56, 128, 48, 2);

    // Fuel remaining
    drawField(8, 152, 48, 50, "REMAIN");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Fuel_Remain);

    drawText(Buffer, 8, 178, 48, 2);

    // Fuel consumption per lap
    drawField(56, 152, 48, 50, "LAP");

    snprintf(Buffer, sizeof(Buffer),
             "%.2f", Fuel_Lap);

    drawText(Buffer, 56, 178, 48, 2);
}


// ==================================================
// 13. Gear indicator
// ==================================================

void updateGear()
{
    if (Gear == Old_Gear)
    {
        return;
    }

    tft.setTextSize(12);
    tft.setTextColor(WHITE, BLACK);

    tft.setCursor(124, 54);

    if (Gear == 0)
    {
        tft.print("N");
    }
    else
    {
        tft.print(Gear);
    }

    Old_Gear = Gear;
}


// ==================================================
// 14. Traction control and ABS
// ==================================================

void drawTCS_ABS()
{
    char Buffer[8];

    drawField(114, 151, 46, 39, "TCS");
    drawField(160, 151, 46, 39, "ABS");

    snprintf(Buffer, sizeof(Buffer), "%d", TCS);
    drawText(Buffer, 114, 171, 46, 2);

    snprintf(Buffer, sizeof(Buffer), "%d", ABS);
    drawText(Buffer, 160, 171, 46, 2);
}


// ==================================================
// 15. Speed indicator
// ==================================================

void updateSpeed()
{
    if (Speed == Old_Speed)
    {
        return;
    }

    char Buffer[8];

    snprintf(
        Buffer,
        sizeof(Buffer),
        "%3d",
        Speed
    );

    drawText(
        Buffer,
        216,
        76,
        96,
        3
    );

    Old_Speed = Speed;
}


// ==================================================
// 16. Format lap time
// ==================================================

void formatLapTime(
    unsigned long Time,
    char *Buffer
)
{
    unsigned long Minutes = Time / 60000;

    unsigned long Seconds =
        (Time / 1000) % 60;

    unsigned long Milliseconds =
        Time % 1000;

    snprintf(
        Buffer,
        16,
        "%02lu:%02lu.%03lu",
        Minutes,
        Seconds,
        Milliseconds
    );
}


// ==================================================
// 17. Predicted lap time
// ==================================================

void updatePredictedLap()
{
    char Buffer[16];

    formatLapTime(
        Lap_Times[Lap_Index],
        Buffer
    );

    // Nine characters require 108 pixels at size 2.
    // Use size 1 with the 96-pixel data field.
    drawText(
        Buffer,
        216,
        133,
        96,
        1
    );
}


// ==================================================
// 18. Lap gain / loss
// ==================================================

void updateLapDelta()
{
    char Buffer[16];

    // Simulated lap delta
    float Delta =
        -0.218 * Current_Lap /
        Lap_Times[Lap_Index];

    snprintf(
        Buffer,
        sizeof(Buffer),
        "%+06.3f",
        Delta
    );

    drawText(
        Buffer,
        216,
        178,
        96,
        2
    );
}


// ==================================================
// 19. TC Cut scale
// ==================================================

void drawTCCut()
{
    drawText("TC Cut", 0, 202, 320, 1);

    for (int i = 0; i <= 4; i++)
    {
        int X = 8 + i * 76;

        char Buffer[8];

        snprintf(
            Buffer,
            sizeof(Buffer),
            "%d",
            i * 5
        );

        int Text_X = X - strlen(Buffer) * 3;

        Text_X = constrain(
            Text_X,
            0,
            320 - (int)strlen(Buffer) * 6
        );

        tft.setTextSize(1);
        tft.setTextColor(WHITE, BLACK);
        tft.setCursor(Text_X, 212);
        tft.print(Buffer);

        tft.drawFastVLine(
            X,
            219,
            5,
            WHITE
        );
    }

    tft.drawFastHLine(8, 224, 304, WHITE);
    tft.drawFastHLine(8, 238, 304, WHITE);

    for (int i = 0; i < 40; i++)
    {
        int X = 8 + i * 304 / 40;

        int Width =
            (i + 1) * 304 / 40 -
            i * 304 / 40 - 1;

        uint16_t Colour =
            i < TC_Cut * 2 ? LIGHT : DARK;

        tft.fillRect(
            X,
            226,
            Width,
            10,
            Colour
        );
    }
}


// ==================================================
// 20. Draw complete dashboard
// ==================================================

void drawDashboard()
{
    tft.fillScreen(BLACK);
    tft.setTextWrap(false);

    drawRPMScale();

    drawVehicleData();

    drawTCS_ABS();

    // Right side data fields
    drawField(216, 52, 96, 50, "SPEED");

    // Smaller two-line heading to fit screen
    drawField(216, 102, 96, 50, "Predicted Lap");

    drawField(216, 152, 96, 50, "LAP GAIN / LOSS");

    drawTCCut();

    updateGear();
    updateSpeed();
    updateRPMBar();
    updatePredictedLap();
    updateLapDelta();
}


// ==================================================
// 21. Simulate lap timing
// ==================================================

void simulateLap(unsigned long Now)
{
    Current_Lap = Now - Lap_Start;

    if (Current_Lap >= Lap_Times[Lap_Index])
    {
        Previous_Lap = Lap_Times[Lap_Index];

        Lap_Start += Previous_Lap;

        Current_Lap = Now - Lap_Start;

        Lap_Index++;

        if (Lap_Index >= 2)
        {
            Lap_Index = 0;
        }

        char Buffer[16];

        formatLapTime(Previous_Lap, Buffer);

        Serial.print("Lap completed: ");
        Serial.println(Buffer);

        updatePredictedLap();
    }
}


// ==================================================
// 22. RPM and gear simulation
// ==================================================

void simulateRPM(unsigned long Now)
{
    // Start in neutral for two seconds
    if (Gear == 0)
    {
        if (Now - Start_Timer >= 2000)
        {
            Gear = 1;
            RPM = MIN_RPM;

            RPM_Timer = Now;

            updateLEDs();
            updateGear();
        }

        return;
    }

    // Gear shifting
    if (Shifting)
    {
        if (Now - Shift_Timer >= SHIFT_DELAY)
        {
            if (Gear < MAX_GEAR)
            {
                Gear++;
                RPM = SHIFT_RPM;
            }
            else
            {
                Gear = 1;
                RPM = MIN_RPM;
            }

            Shifting = false;

            // Reduce LED load before display update
            updateLEDs();
            updateGear();

            RPM_Timer = millis();

            Serial.print("Gear: ");
            Serial.println(Gear);
        }

        return;
    }

    // Simulate acceleration
    if (Now - RPM_Timer >= RPM_DELAY)
    {
        RPM_Timer = Now;

        RPM += RPM_STEP;

        if (RPM >= MAX_RPM)
        {
            RPM = MAX_RPM;

            updateLEDs();

            Shift_Timer = millis();
            Shifting = true;

            return;
        }

        updateLEDs();
    }
}


// ==================================================
// 23. Update dynamic dashboard values
// ==================================================

void updateDashboard()
{
    // Simulated vehicle speed
    if (Gear == 0)
    {
        Speed = 0;
    }
    else
    {
        Speed = Gear * RPM / 145;
    }

    updateSpeed();
    updateRPMBar();
    updateLapDelta();
}


// ==================================================
// 24. Setup
// ==================================================

void setup()
{
    Serial.begin(115200);

    // Backlight
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    // Display SPI
    Display_SPI.begin(
        TFT_SCLK,
        TFT_MISO,
        TFT_MOSI,
        TFT_CS
    );

    tft.begin(10000000);
    tft.setRotation(1);

    // I2C
    Wire.begin(
        SDA_PIN,
        SCL_PIN,
        100000
    );

    // Check MCP23017
    Wire.beginTransmission(MCP23017);

    if (Wire.endTransmission() != 0)
    {
        tft.fillScreen(BLACK);

        drawText(
            "MCP23017 ERROR",
            0,
            110,
            320,
            2,
            RED
        );

        Serial.println("MCP23017 Not Found");

        while (1)
        {
            delay(1000);
        }
    }

    // Initialize MCP23017
    // BANK = 0, sequential addressing enabled
    writeRegister(0x0A, 0x00);

    writeRegister(OLATA, 0x00);
    writeRegister(OLATB, 0x00);

    writeRegister(IODIRA, 0x00);
    writeRegister(IODIRB, 0x00);

    // Draw dashboard
    drawDashboard();

    updateLEDs();

    Start_Timer = millis();
    Lap_Start = millis();
    RPM_Timer = millis();
    Display_Timer = millis();

    Serial.println(
        "Dashboard_Acura_NSX_GT3_v3.0.0"
    );

    Serial.println("Simulation Started");
}


// ==================================================
// 25. Main loop
// ==================================================

void loop()
{
    unsigned long Now = millis();

    // Fast RPM and LED simulation
    simulateRPM(Now);

    // Avoid display processing at full LED load
    if (!Shifting)
    {
        simulateLap(millis());

        // Update display every 50 ms
        if (millis() - Display_Timer >= 50)
        {
            Display_Timer = millis();

            updateDashboard();
        }
    }
}
