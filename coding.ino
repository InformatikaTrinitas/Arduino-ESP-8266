#include <SoftwareSerial.h>

SoftwareSerial esp(2, 3); // RX = D2, TX = D3

String ssid = "putra";
String pass = "12345678";

void sendCmd(String cmd, int wait = 1000) {
  esp.println(cmd);
  delay(wait);
  while (esp.available()) Serial.write(esp.read());
}

void setup() {
  Serial.begin(9600);
  esp.begin(115200);       // atau 9600 jika baud sudah diubah

  Serial.println("Setup ESP8266 Web Server...");
  delay(2000);

  // Reset & WiFi connect
  sendCmd("AT+RST", 3000);
  sendCmd("AT+CWMODE=1");
  
  String join = "AT+CWJAP=\"" + ssid + "\",\"" + pass + "\"";
  sendCmd(join, 6000);

  // Mulai server port 80
  sendCmd("AT+CIPMUX=1");
  sendCmd("AT+CIPSERVER=1,80");
  Serial.println("Web server running on port 80");
}

void loop() {
  if (esp.available()) {
    String req = esp.readString();
    Serial.println(req);

    // Cari ID koneksi (misal: 0,1,2...)
    int id = req.substring(0, 1).toInt();

    // Isi web untuk ditampilkan
    String html = 
      "HTTP/1.1 200 OK\r\n"
      "Content-Type: text/html\r\n"
      "Connection: close\r\n\r\n"
      "<h1>Hello World dari ESP-01!</h1>";

    // Kirim panjang data
    String cmd = "AT+CIPSEND=" + String(id) + "," + String(html.length());
    sendCmd(cmd, 500);

    // Kirim isi HTML
    esp.print(html);
    delay(500);

    // Tutup koneksi
    String closeCmd = "AT+CIPCLOSE=" + String(id);
    sendCmd(closeCmd, 200);
  }
}
