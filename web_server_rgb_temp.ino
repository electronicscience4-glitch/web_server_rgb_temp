
#include <WiFi.h>
#include <WebServer.h>
// ڕێکخستنى ناو ووشەى وایفاى ماڵەکەت 
const char* ssid = "ssid";
const char* password = "password";
// RGB LED پینەکانى لیدى سێ ڕەنگ 
const int redPin = 13;
const int greenPin = 14;
const int bluePin = 15;
WebServer server(80);
// هەستەوەری پلەی گەرمی (بە بەکارهێنانی هەستەوەری ناوەکى  پیکۆ)
float readTemperature() {
 // بۆ Raspberry Pi Pico دەتوانین هەستەوەری پلەی گەرمی ناوەوە بەکاربهێنین
 float voltage = analogRead(A0) * (3.3 / 1023.0); // بەکارهێنانی پێنی ئەنالۆگ A0 وەک نموونە
 float temperatureC = (voltage - 0.5) * 100; // گۆڕینی سادە (بە پشتبەستن بە هەستەوەرەکەت ڕێکبخە)
 Serial.print("Temperature: ");
 Serial.println(temperatureC);
 delay(2000);
 return temperatureC;
}
// ڕوکارى پەرەکە دروست بکە بۆ کۆنترۆلکردنى ڕەنگى لیدەکان و پیشاندانى پلەى گەرمى لەسەر پەڕەکە 
String webpage(float value) {
 String html = R"rawliteral(
 <!DOCTYPE html>
 <html>
 <body>
 <form action="./red">
 <input type="submit" value="red" />
 </form>
 <form action="./green">
 <input type="submit" value="green" />
 </form>
 <form action="./blue">
 <input type="submit" value="blue" />
 </form>
 <form action="./off">
 <input type="submit" value="off" />
 </form>
 <p>Temperature is )rawliteral";
 
 html += String(value, 2);
 html += F(" degrees Celsius</p></body></html>");
 return html;
}
void handleRoot() {
 float temp = readTemperature();
 server.send(200, "text/html", webpage(temp));
}
void handleRed() {
 digitalWrite(redPin, HIGH);
 digitalWrite(greenPin, LOW);
 digitalWrite(bluePin, LOW);
 float temp = readTemperature();
 server.send(200, "text/html", webpage(temp));
}
void handleGreen() {
 digitalWrite(redPin, LOW);
 digitalWrite(greenPin, HIGH);
 digitalWrite(bluePin, LOW);
 float temp = readTemperature();
 server.send(200, "text/html", webpage(temp));
}
void handleBlue() {
 digitalWrite(redPin, LOW);
 digitalWrite(greenPin, LOW);
 digitalWrite(bluePin, HIGH);
 float temp = readTemperature();
 server.send(200, "text/html", webpage(temp));
}
void handleOff() {
 digitalWrite(redPin, LOW);
 digitalWrite(greenPin, LOW);
 digitalWrite(bluePin, LOW);
 float temp = readTemperature();
 server.send(200, "text/html", webpage(temp));
}
void setup() {
 Serial.begin(115200);
 // ڕێکخستنى RGB LED پینەکانى
 pinMode(redPin, OUTPUT);
 pinMode(greenPin, OUTPUT);
 pinMode(bluePin, OUTPUT);
 // سەرەتا هەموو LED ەکان بکوژێنەرەوە
 digitalWrite(redPin, LOW);
 digitalWrite(greenPin, LOW);
 digitalWrite(bluePin, LOW);
 //  پەیوەست بووWiFi
 Serial.print("Connecting to ");
 Serial.println(ssid);
 WiFi.begin(ssid, password);
 int wait = 10;
 while (WiFi.status() != WL_CONNECTED && wait > 0) {
  delay(1000);
  Serial.print("waiting for connection...");
  wait--;
 }
 if (WiFi.status() != WL_CONNECTED) {
  Serial.println("WiFi connection failed");
  return;
 }
 Serial.println("Connected");
 Serial.print("IP address: ");
 Serial.println(WiFi.localIP());
 
 // ڕێکخستنى ڕێرەوى سێرڤەر 
 server.on("/", handleRoot);
 server.on("/red", handleRed);
 server.on("/green", handleGreen);
 server.on("/blue", handleBlue);
 server.on("/off", handleOff);
 
 server.begin();
 Serial.println("HTTP server started");
}

void loop() {
 server.handleClient();
}
