#include <WiFi.h>

void scanWiFi() {

  Serial.println();
  Serial.println("================================================================================================");
  Serial.println("                              ESP32 Wi-Fi Recon Scanner");
  Serial.println("================================================================================================");

  Serial.println("Scan start");

  int n = WiFi.scanNetworks();

  Serial.println("Scan done");

  if (n == 0) {

    Serial.println("No networks found");

  } else {

    int openCount = 0;
    int wepCount = 0;
    int wpaCount = 0;
    int wpa2Count = 0;
    int wpa3Count = 0;
    int unknownCount = 0;

    int strongCount = 0;
    int mediumCount = 0;
    int weakCount = 0;

    int channelCount[15] = {0};

    Serial.print(n);
    Serial.println(" networks found");
    Serial.println();

    Serial.println("Nr | SSID                             | RSSI | CH | Encryption  | BSSID             | Signal");
    Serial.println("------------------------------------------------------------------------------------------------");

    for (int i = 0; i < n; i++) {

      String encryption;

      switch (WiFi.encryptionType(i)) {

        case WIFI_AUTH_OPEN:
          encryption = "OPEN";
          openCount++;
          break;

        case WIFI_AUTH_WEP:
          encryption = "WEP";
          wepCount++;
          break;

        case WIFI_AUTH_WPA_PSK:
          encryption = "WPA";
          wpaCount++;
          break;

        case WIFI_AUTH_WPA2_PSK:
          encryption = "WPA2";
          wpa2Count++;
          break;

        case WIFI_AUTH_WPA_WPA2_PSK:
          encryption = "WPA+WPA2";
          wpa2Count++;
          break;

        case WIFI_AUTH_WPA2_ENTERPRISE:
          encryption = "WPA2-EAP";
          wpa2Count++;
          break;

        case WIFI_AUTH_WPA3_PSK:
          encryption = "WPA3";
          wpa3Count++;
          break;

        case WIFI_AUTH_WPA2_WPA3_PSK:
          encryption = "WPA2+WPA3";
          wpa3Count++;
          break;

        case WIFI_AUTH_WAPI_PSK:
          encryption = "WAPI";
          unknownCount++;
          break;

        default:
          encryption = "UNKNOWN";
          unknownCount++;
          break;
      }

      int rssi = WiFi.RSSI(i);

      String signal;

      if (rssi >= -60) {
        signal = "Strong";
        strongCount++;
      }
      else if (rssi >= -75) {
        signal = "Medium";
        mediumCount++;
      }
      else {
        signal = "Weak";
        weakCount++;
      }

      int channel = WiFi.channel(i);

      if (channel >= 1 && channel <= 14) {
        channelCount[channel]++;
      }

      Serial.printf("%2d | ", i + 1);
      Serial.printf("%-32.32s | ", WiFi.SSID(i).c_str());
      Serial.printf("%4d | ", rssi);
      Serial.printf("%2d | ", channel);
      Serial.printf("%-11s | ", encryption.c_str());
      Serial.printf("%-17s | ", WiFi.BSSIDstr(i).c_str());
      Serial.println(signal);

      delay(10);
    }

    Serial.println("------------------------------------------------------------------------------------------------");

    // Find most used channel
    int mostUsedChannel = 0;
    int highestChannelCount = 0;

    for (int ch = 1; ch <= 14; ch++) {

      if (channelCount[ch] > highestChannelCount) {
        highestChannelCount = channelCount[ch];
        mostUsedChannel = ch;
      }
    }

    // SECURITY SUMMARY
    Serial.println();
    Serial.println("========================================");
    Serial.println("           SECURITY SUMMARY");
    Serial.println("========================================");

    Serial.print("Total Networks: ");
    Serial.println(n);

    Serial.print("Open Networks: ");
    Serial.println(openCount);

    Serial.print("WEP Networks: ");
    Serial.println(wepCount);

    Serial.print("WPA Networks: ");
    Serial.println(wpaCount);

    Serial.print("WPA2 Networks: ");
    Serial.println(wpa2Count);

    Serial.print("WPA3 Capable Networks: ");
    Serial.println(wpa3Count);

    Serial.print("Unknown / Other Security: ");
    Serial.println(unknownCount);

    Serial.println();

    Serial.print("Strong Signals: ");
    Serial.println(strongCount);

    Serial.print("Medium Signals: ");
    Serial.println(mediumCount);

    Serial.print("Weak Signals: ");
    Serial.println(weakCount);

    Serial.println();

    Serial.print("Most Used Channel: ");
    Serial.print(mostUsedChannel);

    Serial.print(" (");
    Serial.print(highestChannelCount);
    Serial.println(" networks)");

    Serial.println("========================================");
  }

  WiFi.scanDelete();
}


void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("Starting ESP32 Wi-Fi Recon Scanner...");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  delay(100);
}


void loop() {

  scanWiFi();

  Serial.println();
  Serial.println("Next scan in 30 seconds...");
  Serial.println();

  delay(30000);
}