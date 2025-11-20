#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiAP.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <VL53L0X.h>
VL53L0X sensor;

const char *ssid = "┌(┌^o^)┐";
const char *password = "12345679";

WiFiServer server(80);

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
#define SERVOMAX 510
#define SERVOMIN 110
const int center = (SERVOMAX + SERVOMIN)/2;

bool isJumping = false;
bool isbumping = false;
bool isrdwalking = false;

void servo(uint8_t num, int angle);
void walk_forward(int delaytime);
void walk_forward2(int delaytime);
void walk_back2(int delaytime);
void walk_right2(int delaytime);
void walk_left2(int delaytime);
void rotation_right(int delaytime);
void rotation_left(int delaytime);
void rest(void);
void stand(void);

void setup() {


  Serial.begin(115200);
  Serial.println();
  Serial.println("Configuring access point...");

  WiFi.softAP(ssid, password);
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  server.begin();

  pwm.begin();
  pwm.setPWMFreq(50);
  stand();
  Wire.begin();

  sensor.setTimeout(500);
  if (!sensor.init())
  {
    Serial.println("Failed to detect and initialize sensor!");
    while (1) {}
  }
  sensor.startContinuous();

  Serial.println("Ready");
}

void loop() {
    if (isrdwalking) {
        Serial.println(sensor.readRangeContinuousMillimeters());
        if (sensor.timeoutOccurred()) { Serial.print(" TIMEOUT"); }

        if(sensor.readRangeContinuousMillimeters() < 250){
            int number = random(1, 7);
            if(number < 4){
                for(int i = 0; i < number; i++){
                    rotation_right(50);
                }
            }else{
                number -= 3;
                for(int i = 0; i < number; i++){
                    rotation_left(50);
                }
            }
        }else{
            walk_forward(50);
        }

    } else if (isJumping) {
        rest();
    } else if (!isbumping) { 
        stand(); 
    }

    WiFiClient client = server.available();

    if (client) {
        Serial.println("New Client.");
        String currentLine = "";
        String requestPath = "/";
        bool header_read = false;

        while (client.connected()) {
            if (client.available()) {
                char c = client.read();
                Serial.write(c);

                if (c == '\n') {

                    if (!header_read && currentLine.startsWith("GET ")) {
                        int start = currentLine.indexOf(' ') + 1;
                        int end = currentLine.indexOf(' ', start);
                        if (end != -1) {
                            requestPath = currentLine.substring(start, end);
                        }
                        header_read = true;


                        if (requestPath.equals("/manual")) {
                            isJumping = false; isbumping = false; isrdwalking = false; stand();
                        } else if (requestPath.equals("/bump")) {
                            isJumping = false; isbumping = true; isrdwalking = false;
                        }else if(requestPath.equals("/auto")){
                            isJumping = false; isbumping = false; isrdwalking = true;
                        }else if(requestPath.equals("/rest")){
                            isJumping = true; isbumping = false; isrdwalking = false;
                        }


                        if(isbumping){
                            if(requestPath.equals("/up")){
                                walk_forward2(50);
                                walk_forward2(50);
                                walk_forward2(50);
                                walk_forward2(50);
                                walk_forward2(50);
                            }else if(requestPath.equals("/right")){
                                walk_right2(50);
                                walk_right2(50);
                                walk_right2(50);
                                walk_right2(50);
                                walk_right2(50);
                            }else if(requestPath.equals("/left")){
                                walk_left2(50);
                                walk_left2(50);
                                walk_left2(50);
                                walk_left2(50);
                                walk_left2(50);
                            }else if(requestPath.equals("/down")){
                                walk_back2(50);
                                walk_back2(50);
                                walk_back2(50);
                                walk_back2(50);
                                walk_back2(50);
                            }else{
                                stand(); 
                            }
                        } else if (requestPath.equals("/up") || requestPath.equals("/right") || requestPath.equals("/left") || requestPath.equals("/down")) {

                            if (!isrdwalking && !isJumping) {
                                if (requestPath.equals("/up")) {
                                    walk_forward(50);
                                } else if (requestPath.equals("/right")) {
                                    rotation_right(50);
                                } else if (requestPath.equals("/left")) {
                                    rotation_left(50);
                                } else if (requestPath.equals("/down")) {
                                    nosi(5);
                                }
                            }
                        }


                    }
                    

                    if (currentLine.length() == 0) {
                        client.print(getHTMLDocument());
                        break;
                    }
                    currentLine = "";
                } else if (c != '\r') {
                    currentLine += c;
                }
            }
        }
        client.stop();
        Serial.println("Client Disconnected.");
    }
}



String getHTMLDocument(){
    String responseBody = "";
    responseBody += "<!DOCTYPE html>\r\n";
    responseBody += "<html><head>\r\n";
    responseBody += "<meta charset=\"utf-8\">\r\n";
    responseBody += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">";
    responseBody += "<title>test page</title></head>\r\n";
    responseBody += "<body style=\"text-align:center;\">\r\n";
    responseBody += "<h1>4-leg Robot Controller</h1>\r\n";
    if(isJumping){
      responseBody += "<p style=\"color:orange;\">休憩</p>\r\n";
    }else if(isbumping){
      responseBody += "<p style=\"color:blue;\">振動走行</p>\r\n";
    }else if(isrdwalking){
      responseBody += "<p style=\"color:red;\">自動走行</p>\r\n";
    }else{
      responseBody += "<p style=\"color:green;\">通常走行</p>\r\n";
    }
    responseBody += "<p><button onClick=\"location.href='/up'\" style=\"padding:10px;\">前</button></p>\r\n";
    responseBody += "<div style=\"display:flex; justify-content:center; gap: 10px; margin-top: 20px;\">\r\n";
    

    responseBody += "<button onClick=\"location.href='/left'\" style=\"padding:10px;\">左</button>\r\n";
    responseBody += "<button onClick=\"location.href='/right'\" style=\"padding:10px;\">右</button>\r\n";
    
    responseBody += "</div>\r\n";
    responseBody += "<p><button onClick=\"location.href='/down'\" style=\"padding:10px;\">後</button></p>\r\n";

    responseBody += "<div style=\"display:flex; justify-content:center; gap: 10px; margin-top: 20px;\">\r\n";
    
    responseBody += "<button onClick=\"location.href='/manual'\" style=\"padding:10px;\">通常</button>\r\n";
    responseBody += "<button onClick=\"location.href='/bump'\" style=\"padding:10px;\">振動</button>\r\n";
    responseBody += "<button onClick=\"location.href='/auto'\" style=\"padding:10px;\">自動</button>\r\n";
    responseBody += "<button onClick=\"location.href='/rest'\" style=\"padding:10px;\">休憩</button>\r\n";
    
    responseBody += "</div>\r\n";

    responseBody += "</body></html>\r\n";
    String responseHeader = "";
    responseHeader += "HTTP/1.0 200 ok\r\n";
    responseHeader += "Content-type: text/html\r\n";
    responseHeader += "Content-length: " + String(responseBody.length()) + "\r\n";
    responseHeader += "\r\n";
    return responseHeader+responseBody;
}

void servo(uint8_t num, int angle){
  uint16_t value = map(angle, 0, 180, SERVOMIN, SERVOMAX);
  pwm.setPWM(num, 0, value);
}

void walk_forward(int delaytime){

  servo(2, 135);
  delay(delaytime*2);
  servo(1, 135);
  servo(7, 45);
  delay(delaytime);
  servo(0, 45);
  delay(delaytime);
  servo(0, 0);
  servo(2, 180);
  delay(delaytime);
  servo(1, 90);
  servo(7, 90);
  delay(delaytime*2);

  servo(0, 45);
  delay(delaytime*2);
  servo(3, 45);
  servo(5, 135);
  delay(delaytime);
  servo(2, 135);
  delay(delaytime);
  servo(0, 0);
  servo(2, 180);
  delay(delaytime);
  servo(3, 90);
  servo(5, 90);
  delay(delaytime);
}

void walk_forward2(int delaytime){
  servo(0, 45);
  servo(2, 135);
  delay(delaytime);
  servo(0, 0);
  servo(2, 180);
  delay(delaytime);
}

void walk_back2(int delaytime){
  servo(4, 45);
  servo(6, 135);
  delay(delaytime);
  servo(4, 0);
  servo(6, 180);
  delay(delaytime);
}

void walk_right2(int delaytime){
  servo(0, 45);
  servo(4, 45);
  delay(delaytime);
  servo(0, 0);
  servo(4, 0);
  delay(delaytime);
}

void walk_left2(int delaytime){
  servo(6, 135);
  servo(2, 135);
  delay(delaytime);
  servo(6, 180);
  servo(2, 180);
  delay(delaytime);
}

void rotation_right(int delaytime){
  servo(0, 90);
  servo(6, 90);
  delay(delaytime);
  servo(1, 135);
  servo(7, 135);
  servo(3, 45);
  servo(5, 45);
  delay(delaytime);
  servo(0, 0);
  servo(6, 180);
  delay(delaytime);
  servo(1, 90);
  servo(7, 90);
  delay(delaytime);

  servo(2, 90);
  servo(4, 90);
  delay(delaytime);
  servo(3, 135);
  servo(5, 135);
  servo(1, 45);
  servo(7, 45);
  delay(delaytime);
  servo(2, 180);
  servo(4, 0);
  delay(delaytime);
  servo(3, 90);
  servo(5, 90);
  delay(delaytime);
}

void rotation_left(int delaytime){
  servo(2, 90);
  servo(4, 90);
  delay(delaytime);
  servo(1, 135);
  servo(7, 135);
  servo(3, 45);
  servo(5, 45);
  delay(delaytime);
  servo(4, 0);
  servo(2, 180);
  delay(delaytime);
  servo(3, 90);
  servo(5, 90);
  delay(delaytime);

  servo(0, 90);
  servo(6, 90);
  delay(delaytime);
  servo(3, 135);
  servo(5, 135);
  servo(1, 45);
  servo(7, 45);
  delay(delaytime);
  servo(6, 180);
  servo(0, 0);
  delay(delaytime);
  servo(1, 90);
  servo(7, 90);
  delay(delaytime);
}

void rest(){
  servo(0, 180);
  servo(2, 0);
  servo(4, 180);
  servo(6, 0);
  servo(1, 0);
  servo(3, 0);
  servo(5, 0);
  servo(7, 0);
}

void stand(){
  servo(0, 0);
  servo(1, 90);
  servo(2, 180);
  servo(3, 90);
  servo(4, 0);
  servo(5, 90);
  servo(6, 180);
  servo(7, 90);
}

void nosi(int delaytime){
    servo(6, 90);
    servo(3, 135);
    servo(5, 45);
    servo(1, 135);
    delay(300);
    servo(0, 135);
    for(int count = 0; count < 3; count++){
        for(int i = 0; i < 90; i++){
            servo(1, 135-i);
            delay(delaytime);
        }
        delay(300);
        for(int j = 0; j < 90; j++){
            servo(1, 45+j);
            delay(delaytime);
        }
        delay(300);
    }
    delay(1000);
}