  //NFC
  #include <SPI.h>
  #include <MFRC522.h>
  #define RST_PIN 27
  #define SS_PIN 5

  //LCD 16x2
  #include <LiquidCrystal_I2C.h>
  #define LCD_ADDRESS 0x27
  #define LCD_COLUMNS 16
  #define LCD_ROWS 2

  //Servo Motor
  #include <ESP32Servo.h>
  #define PIN_SERVO 13

  //Assembly
  #include "led_control.h"
  #include <stdio.h>
  #define LED_RED 4
  #define LED_GREEN 2
  //MQTT
  #include <WiFi.h>
  #include <PubSubClient.h>
  #include <WiFiClientSecure.h>
  //Botões e Sensores Infravermelhos
  #define BUTTON_A 34
  #define BUTTON_B 35
  #define BUTTON_C 26
  #define BUTTON_REFILL 15
  #define IR_SENSOR1 25
  #define IR_SENSOR2 32

  //JSON
  #include <ArduinoJson.h>

extern void led_green_on(void);
extern void led_green_off(void);
extern void led_red_on(void);
extern void led_red_off(void);

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance

byte readCard[4];
String MasterTag = "8411074";
String tagID = "";
String userID = "Henrique Teixeira";
int floorNumber = 1;
int coffeeA = 4;
int coffeeB = 4;
int coffeeC = 4;
int pos = 0;  // variable to store the servo position

Servo myservo;  // create servo object to control a servo

//---- MQTT Broker settings
const char *ssid = "CR7";
const char *pwd = "Hello1234";


//---- MQTT Broker settings
const char *mqtt_server = "abe74b699035434bb12a9c6bbbb36d9e.s2.eu.hivemq.cloud";

const char *mqtt_username = "henrique2";    //replace with your broker id
const char *mqtt_password = "123456789Ht";  //replace with your broker password
const int mqtt_port = 8883;
unsigned long lastMsg = 0;

char msg[50];
char data[100];
char st[50];
String choice;
int cliendID;


WiFiClientSecure espClient;
PubSubClient client(espClient);

static const char *root_ca PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";

void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pwd);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  randomSeed(micros());
  while (!Serial) delay(1);
  espClient.setCACert(root_ca);
  client.setServer(mqtt_server, mqtt_port);
}


void setup() {
  Serial.begin(9600);  // Initialize serial communications with the PC
  while (!Serial)
    ;  // Do nothing if no serial port is opened
  setup_wifi();
  SPI.begin();  //Init SPI bus
  lcd.init();
  lcd.backlight();
  mfrc522.PCD_Init();  //Init MFRC522
  delay(4);            //Optional delay. Some board do need more time after init to be ready, see Readme

  gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);
  gpio_set_direction(GPIO_NUM_4, GPIO_MODE_OUTPUT);

  pinMode(BUTTON_A, INPUT);
  pinMode(BUTTON_B, INPUT);
  pinMode(BUTTON_C, INPUT);
  pinMode(BUTTON_REFILL, INPUT);

  pinMode(IR_SENSOR1, INPUT);
  pinMode(IR_SENSOR2, INPUT);

  myservo.setPeriodHertz(100);           // standard 100 Hz servo
  myservo.attach(PIN_SERVO, 500, 2500);  // attaches the servo on pin 13 to the servo object

  client.setCallback(callback);

  lcd.clear();
  lcd.print(" Access Control ");
  lcd.setCursor(1, 1);
  lcd.print("Scan Your Card");
}

void callback(char *topic, byte *payload, unsigned int length) {
  if (!client.connected()) {
    reconnect();
  } else {
    Serial.print("Callback - ");
    Serial.print("Message:");

    for (int i = 0; i < length; i++) {
      Serial.print((char)payload[i]);
    }
    Serial.println("");
  }
}

void reconnect() {

  // Loop until we’re reconnected
  while (!client.connected()) {
    String clientId = "cslab4";

    // Attempt to connect
    if (client.connect(clientId.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("MQTT Connected");
      client.subscribe("esp32/mostCapsulesRequest30");
    } else {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("MQTT Failed");
      lcd.setCursor(0, 1);
      lcd.print("Reconnecting...");
      delay(1000);
    }
  }
}

  //boolean publish(const char* topic, const char* payload);
  void publishMessage(const char *topic, String payload, boolean retained) {
    if (client.publish(topic, payload.c_str(), true)) {
      Serial.println("Message published [" + String(topic) + "]: " + payload);
    }
  }

  void sendJsonData(String & userID, String & choice, int &coffee) {

    if (!client.connected()) {
      reconnect();
    } else {
      // Create a JSON document
      StaticJsonDocument<200> doc;
      // Add data to the JSON document
      doc["ID"] = userID;
      doc["Coffee Choice"] = choice;
      doc["Coffee Capsule Number"] = coffee;
      doc["Floor"] = floorNumber;  // Add the floor information

      // Serialize the JSON document to a string
      String jsonString;
      serializeJson(doc, jsonString);


      // Publish the JSON string using your MQTT publish function
      publishMessage("esp32/towebapp30", jsonString, true);
    }
  }

  void sendFlag(String & choice) {
    if (!client.connected()) {
      reconnect();
    } else {
      // Subscribe to the specified topic

      // Create a JSON document for the flag
      StaticJsonDocument<200> doc;

      // Add data to the JSON document for the flag
      doc["flag"] = true;
      doc["coffeeType"] = choice;

      // Serialize the JSON document to a string
      String jsonString;
      serializeJson(doc, jsonString);

      // Publish the JSON string using your MQTT publish function
      publishMessage("esp32/mostCapsules30", jsonString, true);
    }
  }

  void loop() {
    if (!client.connected())
      reconnect();
    client.loop();

    // Wait until a new tag is available
    while (getID()) {
      lcd.clear();
      lcd.setCursor(0, 0);

      if (tagID == MasterTag) {
        lcd.print(" Access Granted!");
        led_green_on();
        lcd.setCursor(1, 1);
        lcd.print(" ID : ");
        lcd.print(tagID);
        delay(3000);
        led_green_off();
        choosing_coffee_flavor();

      } else {
        led_red_on();
        lcd.print(" Access Denied!");
        lcd.setCursor(1, 1);
        lcd.print(" ID : ");
        lcd.print(tagID);
        delay(3000);
        led_red_off();
      }
      lcd.clear();
      lcd.print(" Access Control ");
      lcd.setCursor(1, 1);
      lcd.print("Scan Your Card");
    }
  }

  // Read new tag if available
  boolean getID() {
    // Getting ready for Reading PICCs
    if (!mfrc522.PICC_IsNewCardPresent()) {  // If a new PICC is placed to RFID reader, continue
      return false;
    }
    if (!mfrc522.PICC_ReadCardSerial()) {  // Since a PICC is placed, get Serial and continue
      return false;
    }
    tagID = "";
    for (uint8_t i = 0; i < 4; i++) {  // The MIFARE PICCs that we use have a 4-byte UID
      //readCard[i] = mfrc522.uid.uidByte[i];
      tagID.concat(String(mfrc522.uid.uidByte[i], HEX));  // Adds the 4 bytes in a single String variable
    }
    tagID.toUpperCase();
    mfrc522.PICC_HaltA();  // Stop reading
    return true;
  }

  void choosing_coffee_flavor() {

    client.loop();
    lcd.clear();
    lcd.setCursor(2, 0);
    String displayText = "A-B-C: " + String(coffeeA) + "," + String(coffeeB) + "," + String(coffeeC);
    lcd.print(displayText);

    lcd.setCursor(0, 1);
    lcd.print("A/B/C or Refill?");

    while (true) {
      if (digitalRead(BUTTON_A) == HIGH) {
        if (coffeeA == 0) {
          choice = "A";
          led_red_on();
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("No capsules!");
          sendFlag(choice);
          delay(2000);
          led_red_off();
          return;  // Return to the initial menu
        }
        break;  // Exit the loop after making a choice
      } else if (digitalRead(BUTTON_B) == HIGH) {
        if (coffeeB == 0) {
          choice = "B";
          led_red_on();
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("No capsules!");
          sendFlag(choice);
          delay(2000);
          led_red_off();
          return;  // Return to the initial menu
        }
        break;  // Exit the loop after making a choice
      } else if (digitalRead(BUTTON_C) == HIGH) {
        if (coffeeC == 0) {
          choice = "C";
          led_red_on();
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("No capsules!");
          sendFlag(choice);
          led_red_off();
          delay(2000);
          return;  // Return to the initial menu
        }
        break;  // Exit the loop after making a choice
      } else if (digitalRead(BUTTON_REFILL) == HIGH) {
        refilling_coffee_flavor();
        return;  // Return to the initial menu after refilling
      }
    }

    bool makeChoice = true;

    while (makeChoice) {
      if (digitalRead(BUTTON_REFILL) == HIGH) {
        refilling_coffee_flavor();
        makeChoice = false;  // Exit the loop after refilling
      }

      if (digitalRead(BUTTON_A) == HIGH) {
        choice = "A";
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Coffee A chosen!");
        delay(1500);
        dispenseCoffee(coffeeA);
        makeChoice = false;  // Exit the loop after making a choice
      } else if (digitalRead(BUTTON_B) == HIGH) {
        choice = "B";
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Coffee B chosen!");
        delay(1500);
        dispenseCoffee(coffeeB);
        makeChoice = false;  // Exit the loop after making a choice
      } else if (digitalRead(BUTTON_C) == HIGH) {
        choice = "C";
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Coffee C chosen!");
        delay(1500);
        dispenseCoffee(coffeeC);
        makeChoice = false;  // Exit the loop after making a choice
      }
    }
  }




  void dispenseCoffee(int &coffee) {

    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Dispensing...");

    unsigned long startTime = millis();
    unsigned long timeoutDuration = 10000;  // Timeout duration in milliseconds (adjust as needed)


    while (digitalRead(IR_SENSOR1) != LOW && (millis() - startTime) < timeoutDuration) {
      for (pos = 165; pos >= 0; pos -= 1) {
        myservo.write(pos);
        delay(10);
      }
    }

    // Check if IR_SENSOR1 is LOW or timeout is reached
    if (digitalRead(IR_SENSOR1) == LOW) {
      // Capsule detected
      delay(2000);  // Additional delay after the capsule is detected

      if (coffee > 0) {
        coffee--;
        lcd.clear();
        lcd.setCursor(3, 0);
        lcd.print("Dispensed!");
        sendJsonData(userID, choice, coffee);
        led_green_on();
        delay(2000);
        led_green_off();

        if (coffee == 1) {
          lcd.setCursor(0, 1);
          lcd.print("Refill advised.");
          delay(2000);
        } else if (coffee == 0) {
          led_red_on();
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("No Stock!Refill?");
          lcd.setCursor(0, 1);
          lcd.print("Press Refill.");
          delay(5000);
          led_red_off();
        }
        choosing_coffee_flavor();
      }
    } else {
      // Timeout reached, capsule not detected
      led_red_on();
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Error: Capsule");
      lcd.setCursor(0, 1);
      lcd.print("not detected.");
      delay(5000);
      led_red_off();
    }
    choosing_coffee_flavor();
  }

  void refillCoffee(int &coffee, int irSensor) {
    do {
      led_red_off();
      lcd.clear();
      lcd.setCursor(2, 0);
      lcd.print("Refilling...");

      unsigned long refillStartTime = millis();
      unsigned long refillDuration = 15000;

      while (digitalRead(irSensor) == HIGH && millis() - refillStartTime < refillDuration) {
        delay(100);
      }

      if (digitalRead(irSensor) == LOW) {
        if (coffee < 4) {
          coffee++;
          lcd.clear();
          lcd.setCursor(4, 0);
          lcd.print("Refilled...");
          sendJsonData(userID, choice, coffee);
          led_green_on();
          delay(1000);
          led_green_off();

          if (coffee == 4) {
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Maximum Capsule");
            lcd.setCursor(0, 1);
            lcd.print("limit reached!");
            delay(2000);
            break;
          }
        }
      } else {
        // If the refill timeout is reached, print the messages
        led_red_on();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Refill Time Over");
        delay(5000);
        led_red_off();
        break;
      }
    } while (true);  // Continue the refill process until the maximum limit is reached
  }

  void refilling_coffee_flavor() {
    lcd.clear();
    lcd.setCursor(2, 0);
    lcd.print("Refill A/B/C? ");

    while (true) {
      if (digitalRead(BUTTON_A) == HIGH) {
        if (coffeeA == 4) {
          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Dispenser A");
          lcd.setCursor(6, 1);
          lcd.print("FULL");
          delay(3000);
          break;  // Return to the initial menu
        } else if (coffeeA < 4) {
          choice = "A";
          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Refilling A!");
          delay(2000);
          refillCoffee(coffeeA, IR_SENSOR2);
          break;
        }
      } else if (digitalRead(BUTTON_B) == HIGH) {
        if (coffeeB == 4) {

          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Dispenser B");
          lcd.setCursor(6, 1);
          lcd.print("FULL");
          delay(3000);
          break;  // Return to the initial menu
        } else if (coffeeB < 4) {
          choice = "B";
          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Refilling B!");
          delay(2000);
          refillCoffee(coffeeB, IR_SENSOR2);
          break;
        }
      } else if (digitalRead(BUTTON_C) == HIGH) {
        if (coffeeC == 4) {
          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Dispenser C");
          lcd.setCursor(6, 1);
          lcd.print("FULL");
          delay(3000);
          break;  // Return to the initial menu
        } else if (coffeeC < 4) {
          choice = "C";
          lcd.clear();
          lcd.setCursor(2, 0);
          lcd.print("Refilling C!");

          delay(2000);
          refillCoffee(coffeeC, IR_SENSOR2);
          break;
        }
      }
    }
    choosing_coffee_flavor();  // Return to the initial menu after the refill process
  }
