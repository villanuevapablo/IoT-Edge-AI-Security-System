#include "WiFiS3.h"
#include "Arduino_LED_Matrix.h"
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

const int TRIG_PIN = 3;
const int ECHO_PIN = 4;
const int LED_R = 5;
const int LED_Y = 6;
const int LED_G = 7;

int status = WL_IDLE_STATUS;
WiFiServer server(80);
ArduinoLEDMatrix matrix;

String csvLogs = ""; 
int eventCounter = 0;
String currentSystemState = "BOOTING";
String lastSystemState = "BOOTING"; 

const uint32_t icon_heart[] = { 0x3184a444, 0x42081100, 0xa0040000 };
const uint32_t icon_warn[]  = { 0x20020020, 0x02002002, 0x00200000 };
const uint32_t icon_cross[] = { 0x80240420, 0x24081102, 0x40420800 };

void setup() {
  Serial.begin(115200); 
  delay(2000); 

  Serial.println("\n\n-----------------------------------");
  Serial.println("   INITIALIZING SECURITY SYSTEM");
  Serial.println("-----------------------------------");

  matrix.begin();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_Y, OUTPUT);
  pinMode(LED_G, OUTPUT);

  matrix.loadFrame(icon_warn); 
  
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  while (status != WL_CONNECTED) {
    Serial.print(".");
    status = WiFi.begin(ssid, pass);
    delay(5000);
  }

  server.begin();
  
  Serial.println("\n\n===================================");
  Serial.println("SYSTEM ONLINE & READY");
  Serial.println("===================================");
  Serial.print("Dashboard URL: http://");
  Serial.println(WiFi.localIP());
  Serial.println("===================================");
}

void loop() {
  long totalDistance = 0;
  int validReadings = 0;
  for (int i = 0; i < 3; i++) {
    digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    long duration = pulseIn(ECHO_PIN, HIGH);
    int reading = duration * 0.034 / 2;
    if (reading > 0 && reading < 400) { 
      totalDistance += reading; validReadings++;
    }
    delay(15); 
  }
  int distance = (validReadings > 0) ? (totalDistance / validReadings) : 200;

  lastSystemState = currentSystemState; 

  if (distance > 0 && distance < 20) {
    currentSystemState = "INTRUDER";
    digitalWrite(LED_R, HIGH); digitalWrite(LED_Y, LOW); digitalWrite(LED_G, LOW);
    matrix.loadFrame(icon_cross);
    
    if (lastSystemState != "INTRUDER") {
       eventCounter++;
       long s = millis()/1000;
       String newLog = "<tr><td>#" + String(eventCounter) + "</td><td>" + String(s) + "s</td><td style='color:#c0392b; font-weight:bold;'>INTRUDER</td><td>" + String(distance) + "cm</td></tr>";
       csvLogs = newLog + csvLogs; 
       if (csvLogs.length() > 1000) csvLogs = newLog; 
    }

  } else if (distance >= 20 && distance <= 80) {
    currentSystemState = "WARNING";
    digitalWrite(LED_Y, HIGH); digitalWrite(LED_R, LOW); digitalWrite(LED_G, LOW);
    matrix.loadFrame(icon_warn);

  } else {
    currentSystemState = "SECURE";
    digitalWrite(LED_G, HIGH); digitalWrite(LED_R, LOW); digitalWrite(LED_Y, LOW);
    matrix.loadFrame(icon_heart);
  }

  WiFiClient client = server.available();
  if (client) {
    String request = client.readStringUntil('\r');
    while (client.available()) { client.read(); }
    
    if (request.indexOf("GET /data") >= 0) {
       long min = millis() / 60000;
       client.println("HTTP/1.1 200 OK");
       client.println("Content-Type: application/json");
       client.println("Connection: close");
       client.println();
       client.print("{\"d\":"); client.print(distance);
       client.print(",\"s\":\""); client.print(currentSystemState);
       client.print("\",\"u\":"); client.print(min);
       client.print(",\"l\":\""); 
       String cleanLogs = csvLogs;
       cleanLogs.replace("\"", "'"); 
       cleanLogs.replace("\n", ""); 
       client.print(cleanLogs);
       client.print("\"}");
       
    } else if (request.indexOf("GET /reset") >= 0) {
       eventCounter = 0;
       csvLogs = "";
       client.println("HTTP/1.1 200 OK");
       client.println("Content-Type: text/plain");
       client.println("Connection: close");
       client.println();
       client.print("OK");

    } else {
       client.println("HTTP/1.1 200 OK");
       client.println("Content-Type: text/html");
       client.println("Connection: close");
       client.println();
       
       client.println("<!DOCTYPE HTML><html><head>");
       client.println("<meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1, user-scalable=no'>");
       client.println("<title>Secure IoT</title>");
       
       client.println("<style>");
       client.println("body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Helvetica, Arial, sans-serif; background: #f2f2f7; margin: 0; padding: 20px; color: #1c1c1e; text-align: center; }");
       client.println(".card { background: white; border-radius: 20px; padding: 25px; margin-bottom: 20px; box-shadow: 0 8px 30px rgba(0,0,0,0.05); }");
       client.println(".metric { font-size: 60px; font-weight: 800; margin: 10px 0; transition: color 0.3s; }");
       client.println(".badge { padding: 5px 12px; border-radius: 15px; font-weight: 700; font-size: 14px; text-transform: uppercase; letter-spacing: 1px; color: white; background: #ccc; transition: background 0.3s;}");
       client.println(".bar-bg { background: #e5e5ea; height: 12px; border-radius: 6px; overflow: hidden; margin: 20px 0; }");
       client.println(".bar-fill { height: 100%; width: 0%; transition: width 0.3s ease, background 0.3s; }");
       client.println("table { width: 100%; font-size: 14px; border-collapse: collapse; }");
       client.println("th { text-align: left; color: #8e8e93; font-size: 12px; text-transform: uppercase; padding-bottom: 10px; border-bottom: 1px solid #e5e5ea;}");
       client.println("td { padding: 12px 0; border-bottom: 1px solid #f2f2f7; }");
       client.println(".btn { background: #8e8e93; color: white; border: none; padding: 8px 16px; border-radius: 20px; font-size: 12px; cursor: pointer; text-transform: uppercase; letter-spacing: 1px; }");
       client.println("</style>");
       
       client.println("<script>");
       client.println("setInterval(function() {");
       client.println("  fetch('/data').then(r => r.json()).then(data => {");
       client.println("    document.getElementById('dist').innerText = data.d;");
       client.println("    document.getElementById('badge').innerText = data.s;");
       client.println("    document.getElementById('uptime').innerText = data.u + 'm';");
       client.println("    document.getElementById('logs').innerHTML = data.l;");
       
       client.println("    let c = '#27ae60';"); 
       client.println("    if(data.s == 'WARNING') c = '#f39c12';"); 
       client.println("    if(data.s == 'INTRUDER') c = '#e74c3c';"); 
       
       client.println("    document.getElementById('bar').style.width = Math.min(data.d, 100) + '%';");
       client.println("    document.getElementById('bar').style.background = c;");
       client.println("    document.getElementById('valbox').style.color = c;");
       client.println("    document.getElementById('badge').style.background = c;");
       client.println("  }).catch(e => console.log(e));");
       client.println("}, 1000);"); 
       
       client.println("function clearLog() { fetch('/reset'); }");
       client.println("</script></head>");
       
       client.println("<body>");
       client.println("<div class='card'>");
       client.println("  <div style='display:flex; justify-content:center; align-items:center; margin-bottom:10px;'>");
       client.println("    <h2 style='margin:0; font-size:20px;'>SECURE IOT</h2>");
       client.println("    <span id='badge' class='badge' style='margin-left:10px;'>LOADING...</span>");
       client.println("  </div>");
       
       client.println("  <div id='valbox' class='metric'><span id='dist'>--</span><span style='font-size:24px; color:#8e8e93;'>cm</span></div>");
       client.println("  <div class='bar-bg'><div id='bar' class='bar-fill'></div></div>");
       client.println("  <p style='color:#8e8e93; font-size:13px;'>Live Sensor Proximity</p>");
       client.println("</div>");
       
       client.println("<div class='card' style='display:flex; justify-content:space-between; padding:15px 30px;'>");
       client.println("  <div><b>Uptime</b><br><span id='uptime' style='color:#8e8e93'>0m</span></div>");
       client.println("  <div style='text-align:right'><b>IP Address</b><br><span style='color:#8e8e93'>" + WiFi.localIP().toString() + "</span></div>");
       client.println("</div>");
       
       client.println("<div class='card' style='text-align:left;'>");
       client.println("  <div style='display:flex; justify-content:space-between; align-items:center;'>");
       client.println("    <h3 style='margin-top:0;'>Alert History</h3>");
       client.println("    <button class='btn' onclick='clearLog()'>Clear</button>");
       client.println("  </div>");
       client.println("  <table><thead><tr><th>ID</th><th>Time</th><th>Event</th><th>Dist</th></tr></thead>");
       client.println("  <tbody id='logs'></tbody></table>"); 
       client.println("</div>");
       
       client.println("</body></html>");
    }
    client.stop();
  }
}
