#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// =====================================================
// SMART PARKING SYSTEM
// ESP32 + 6 Ultrasonic Sensors + LCD + LEDs
// Buzzer + Servo Gate
// =====================================================


// =====================================================
// LCD
// =====================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);


// =====================================================
// NUMBER OF PARKING SLOTS
// =====================================================

const int NUM_SLOTS = 4;


// =====================================================
// PARKING SLOT ULTRASONIC SENSOR PINS
// =====================================================

const int slotTrigPins[NUM_SLOTS] = {
    4,      // Slot 1 TRIG
    5,      // Slot 2 TRIG
    18,     // Slot 3 TRIG
    19      // Slot 4 TRIG
};

const int slotEchoPins[NUM_SLOTS] = {
    34,     // Slot 1 ECHO
    35,     // Slot 2 ECHO
    36,     // Slot 3 ECHO
    39      // Slot 4 ECHO
};


// =====================================================
// ENTRY SENSOR
// =====================================================

const int ENTRY_TRIG = 23;
const int ENTRY_ECHO = 32;


// =====================================================
// EXIT SENSOR
// =====================================================

const int EXIT_TRIG = 25;
const int EXIT_ECHO = 33;


// =====================================================
// SLOT LEDS
// GREEN = SLOT AVAILABLE
// OFF = SLOT OCCUPIED
// =====================================================

const int slotLEDs[NUM_SLOTS] = {
    13,
    14,
    16,
    17
};


// =====================================================
// BUZZER
// =====================================================

const int BUZZER_PIN = 27;


// =====================================================
// SERVO GATE
// =====================================================

const int SERVO_PIN = 26;

Servo gate;


// =====================================================
// PARKING DISTANCE THRESHOLD
// =====================================================
//
// If a car is closer than 15 cm,
// the slot is considered occupied.
//
// Wokwi lets you change HC-SR04 distance
// while the simulation is running.
// =====================================================

const float OCCUPIED_THRESHOLD = 15.0;


// =====================================================
// ENTRY / EXIT DETECTION THRESHOLD
// =====================================================

const float VEHICLE_DETECTION_DISTANCE = 20.0;


// =====================================================
// GATE ANGLES
// =====================================================

const int GATE_CLOSED = 0;
const int GATE_OPEN = 90;


// =====================================================
// READ DISTANCE FROM HC-SR04
// =====================================================

float readDistance(int trigPin, int echoPin)
{
    // Make sure trigger starts LOW
    digitalWrite(trigPin, LOW);

    delayMicroseconds(2);

    // Send 10 microsecond trigger pulse
    digitalWrite(trigPin, HIGH);

    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);


    // Measure ECHO pulse
    long duration = pulseIn(
        echoPin,
        HIGH,
        30000
    );


    // If no echo is received
    if (duration == 0)
    {
        return -1.0;
    }


    // Convert time into distance
    float distance =
        duration * 0.0343 / 2.0;


    return distance;
}


// =====================================================
// OPEN PARKING GATE
// =====================================================

void openGate()
{
    Serial.println("Opening gate...");

    gate.write(GATE_OPEN);

    delay(2000);

    gate.write(GATE_CLOSED);

    Serial.println("Gate closed.");
}


// =====================================================
// DISPLAY PARKING STATUS
// =====================================================

void displayParkingStatus(
    int availableSlots,
    int occupiedSlots
)
{
    lcd.clear();


    lcd.setCursor(0, 0);

    lcd.print("FREE:");
    lcd.print(availableSlots);
    lcd.print("/");
    lcd.print(NUM_SLOTS);


    lcd.setCursor(9, 0);

    lcd.print("USED:");
    lcd.print(occupiedSlots);


    lcd.setCursor(0, 1);


    if (availableSlots == 0)
    {
        lcd.print("PARKING FULL");
    }
    else
    {
        lcd.print("PARKING READY");
    }
}


// =====================================================
// SETUP
// =====================================================

void setup()
{
    Serial.begin(115200);


    // -------------------------------------------------
    // Configure parking sensors
    // -------------------------------------------------

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        pinMode(
            slotTrigPins[i],
            OUTPUT
        );

        pinMode(
            slotEchoPins[i],
            INPUT
        );
    }


    // -------------------------------------------------
    // Configure entry sensor
    // -------------------------------------------------

    pinMode(
        ENTRY_TRIG,
        OUTPUT
    );

    pinMode(
        ENTRY_ECHO,
        INPUT
    );


    // -------------------------------------------------
    // Configure exit sensor
    // -------------------------------------------------

    pinMode(
        EXIT_TRIG,
        OUTPUT
    );

    pinMode(
        EXIT_ECHO,
        INPUT
    );


    // -------------------------------------------------
    // Configure LEDs
    // -------------------------------------------------

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        pinMode(
            slotLEDs[i],
            OUTPUT
        );

        digitalWrite(
            slotLEDs[i],
            LOW
        );
    }


    // -------------------------------------------------
    // Configure buzzer
    // -------------------------------------------------

    pinMode(
        BUZZER_PIN,
        OUTPUT
    );


    // -------------------------------------------------
    // Configure LCD
    // -------------------------------------------------

    lcd.init();

    lcd.backlight();


    lcd.setCursor(0, 0);

    lcd.print("SMART PARKING");


    lcd.setCursor(0, 1);

    lcd.print("SYSTEM STARTING");


    delay(2000);


    // -------------------------------------------------
    // Configure servo
    // -------------------------------------------------

    gate.attach(SERVO_PIN);

    gate.write(GATE_CLOSED);


    Serial.println();
    Serial.println("==============================");
    Serial.println(" SMART PARKING SYSTEM");
    Serial.println("==============================");
    Serial.println("System started.");
    Serial.println();
}


// =====================================================
// MAIN LOOP
// =====================================================

void loop()
{
    int availableSlots = 0;

    int occupiedSlots = 0;


    bool slotOccupied[NUM_SLOTS];


    // =================================================
    // READ ALL PARKING SLOT SENSORS
    // =================================================

    for (int i = 0; i < NUM_SLOTS; i++)
    {
        float distance =
            readDistance(
                slotTrigPins[i],
                slotEchoPins[i]
            );


        Serial.print("Slot ");
        Serial.print(i + 1);
        Serial.print(": ");


        // ------------------------------------------------
        // SENSOR ERROR
        // ------------------------------------------------

        if (distance < 0)
        {
            Serial.println("SENSOR ERROR");

            slotOccupied[i] = false;
        }


        // ------------------------------------------------
        // CAR DETECTED
        // ------------------------------------------------

        else if (
            distance <
            OCCUPIED_THRESHOLD
        )
        {
            Serial.print(distance);
            Serial.println(" cm -> OCCUPIED");

            slotOccupied[i] = true;
        }


        // ------------------------------------------------
        // SLOT EMPTY
        // ------------------------------------------------

        else
        {
            Serial.print(distance);
            Serial.println(" cm -> AVAILABLE");

            slotOccupied[i] = false;
        }


        // ------------------------------------------------
        // Update LED
        // ------------------------------------------------

        if (slotOccupied[i])
        {
            digitalWrite(
                slotLEDs[i],
                LOW
            );

            occupiedSlots++;
        }
        else
        {
            digitalWrite(
                slotLEDs[i],
                HIGH
            );

            availableSlots++;
        }


        // Small delay to reduce
        // ultrasonic sensor interference
        delay(50);
    }


    // =================================================
    // DISPLAY PARKING INFORMATION
    // =================================================

    displayParkingStatus(
        availableSlots,
        occupiedSlots
    );


    // =================================================
    // PARKING FULL ALARM
    // =================================================

    if (availableSlots == 0)
    {
        Serial.println("WARNING: PARKING FULL");

        tone(
            BUZZER_PIN,
            2000,
            200
        );
    }
    else
    {
        noTone(BUZZER_PIN);
    }


    // =================================================
    // READ ENTRY SENSOR
    // =================================================

    float entryDistance =
        readDistance(
            ENTRY_TRIG,
            ENTRY_ECHO
        );


    if (
        entryDistance > 0 &&
        entryDistance <
        VEHICLE_DETECTION_DISTANCE
    )
    {
        Serial.println();
        Serial.println("Vehicle detected at ENTRY");


        // ------------------------------------------------
        // SPACE AVAILABLE
        // ------------------------------------------------

        if (availableSlots > 0)
        {
            Serial.println(
                "Space available."
            );

            Serial.println(
                "Opening entrance gate."
            );


            lcd.clear();

            lcd.setCursor(0, 0);

            lcd.print("WELCOME!");

            lcd.setCursor(0, 1);

            lcd.print("GATE OPEN");


            openGate();
        }


        // ------------------------------------------------
        // PARKING FULL
        // ------------------------------------------------

        else
        {
            Serial.println(
                "No parking space available."
            );


            lcd.clear();

            lcd.setCursor(0, 0);

            lcd.print("SORRY!");

            lcd.setCursor(0, 1);

            lcd.print("PARKING FULL");


            tone(
                BUZZER_PIN,
                1500,
                500
            );


            delay(1000);
        }
    }


    // =================================================
    // READ EXIT SENSOR
    // =================================================

    float exitDistance =
        readDistance(
            EXIT_TRIG,
            EXIT_ECHO
        );


    if (
        exitDistance > 0 &&
        exitDistance <
        VEHICLE_DETECTION_DISTANCE
    )
    {
        Serial.println();
        Serial.println(
            "Vehicle detected at EXIT"
        );


        lcd.clear();

        lcd.setCursor(0, 0);

        lcd.print("THANK YOU!");

        lcd.setCursor(0, 1);

        lcd.print("GATE OPEN");


        openGate();
    }


    // =================================================
    // PRINT FINAL STATUS
    // =================================================

    Serial.println();

    Serial.print("Available: ");
    Serial.print(availableSlots);

    Serial.print(" | Occupied: ");
    Serial.print(occupiedSlots);

    Serial.println();

    Serial.println(
        "------------------------------"
    );


    delay(500);
}









