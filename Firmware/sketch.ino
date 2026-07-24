#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
// wifi config
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";


// mqtt config
const char* MQTT_SERVER      = "broker.hivemq.com";
const uint16_t MQTT_PORT     = 1883;
const char* MQTT_CLIENT_ID   = "hivemq-test-basel-safe001";
const char* MQTT_TOPIC_EVENT = "basel/pot1/safe/event";
const char* MQTT_TOPIC_CMD   = "basel/pot1/safe/cmd";

// protoocol config
WiFiClient espClient;
PubSubClient client(espClient);

// LED config
#define redLed 7
#define greenLed 6
// servo config
Servo myservo;
#define servoP 18
const int lockAngle = 180;
const int unlockAngle = 90;

// lcd config
LiquidCrystal_I2C lcd(0x27, 16, 2);


// keypad config
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] ={35,36,37,38};
byte colPins[COLS] = {39,40,41,42};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);


//passwords config
String correctPassword = "5353";
String inputPassword   = "";
const int password_L =4;


void setup() {
  Serial.begin(115200);
  myservo.attach(servoP);
  myservo.write(lockAngle);

  Wire.begin(12, 13);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ENTER PASSWORD:");

//lED 
pinMode(redLed, OUTPUT);
pinMode(greenLed, OUTPUT);
digitalWrite(greenLed,LOW);
digitalWrite(redLed, LOW);

// Wi-Fi + MQTT
  setup_wifi();
  client.setServer(MQTT_SERVER, MQTT_PORT);
  client.setCallback(mqttCallback);
}

void loop() {

    if (!client.connected()) {
    reconnect_mqtt();
  }
  client.loop();
  char key = keypad.getKey();

  if (key) {
    Serial.println(key);

   
    if (key == '*') {
      inputPassword = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ENTER PASSWORD:");
      return;
    }

    inputPassword += key;

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ENTER PASSWORD:");
    lcd.setCursor(0, 1);
    for (int i = 0; i < inputPassword.length() && i < 16; i++) lcd.print("*");

    if (inputPassword.length() == 4) {
      if (inputPassword == correctPassword) {
        servoUnlock();
      } else {
        servolock();
      }
      inputPassword = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ENTER PASSWORD:");
    }
  }

}



void lcd_pG ()
{

  lcd.setCursor(0, 1);
  lcd.print("ACCESS GRANTED");

}


void lcd_pD ()
{

  lcd.setCursor(0, 1);
  lcd.print("ACCESS DENIED");
  
}


//unlock logic function
void servoUnlock() {
  myservo.write(unlockAngle);
  digitalWrite(greeLed, HIGH);
  digitalWrite(redLed, LOW);
  lcd_pG ();
  delay(5000);
  myservo.write(lockAngle);
  digitalWrite(greenLed, LOW);
  digitalWrite(redLed, LOW);
}


// lock logic function
void servolock() {
  myservo.write(lockAngle);
  lcd_pD ();
  digitalWrite(redLed, HIGH);
  digitalWrite(greeLed, LOW);
  delay(5000);
  digitalWrite(redLed, LOW);
  digitalWrite(greenLed, LOW);
}


void setup_wifi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("WiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}


void reconnect_mqtt() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");
    if (client.connect(MQTT_CLIENT_ID)) {
      Serial.println("MQTT connected!");
      client.subscribe(MQTT_TOPIC_CMD);
      client.publish(MQTT_TOPIC_EVENT, "{\"event\":\"BOOT\"}");
      Serial.print("Subscribed to: ");
      Serial.println(MQTT_TOPIC_CMD);
    } else {
      Serial.print("MQTT failed, rc=");
      Serial.print(client.state());
      Serial.println(" - retrying in 2 seconds");
      delay(2000);
    }
  }
}



void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  msg.reserve(length);

  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.println("========== MQTT MESSAGE ==========");
  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Payload: ");
  Serial.println(msg);

  if (msg == correctPassword) {
    Serial.println("[ACCESS GRANTED] - Correct password");
    servoUnlock();
    client.publish(MQTT_TOPIC_EVENT, "{\"event\":\"ACCESS_GRANTED_REMOTE\"}");
  } else {
    Serial.println("[ACCESS DENIED] - Wrong password");
    servolock();
    client.publish(MQTT_TOPIC_EVENT, "{\"event\":\"ACCESS_DENIED_REMOTE\"}");
  }

  Serial.println("==================================");
}
