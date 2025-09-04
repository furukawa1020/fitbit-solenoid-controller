#include <WiFi.h>
#include <FirebaseESP32.h>

// Wi-Fi設定
#define WIFI_SSID "ambicion"
#define WIFI_PASSWORD "abbcccdddd"
// Firebaseの設定（Realtime Database）
#define FIREBASE_HOST "https://fitbitinfo-cc806-default-rtdb.firebaseio.com/"
#define FIREBASE_AUTH "your_firebase_database_secret"

// リレー接続ピン（ソレノイドバルブ制御用、例：D13）
#define RELAY_PIN 14

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  
  // Wi-Fiに接続
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("\nWiFi connected");

  // Firebaseの初期化
  config.host = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;
  Firebase.begin(&config, &auth);

  // リレー制御ピンの設定
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // 初期状態はOFF
}

void loop() {
  // Firebaseからリラックス値（float型）を取得
  if (Firebase.getFloat(fbdo, "/fitbitData/relaxationScore/value")) {
    float relaxScore = fbdo.floatData();
    Serial.print("Relaxation Score: ");
    Serial.println(relaxScore);

    // 線形マッピング
    // onTimeSec = -310 * relaxScore + 448
    // r=1.3 → 約45秒, r=0.8 → 約200秒になるように調整
    float onTimeSec = -310.0 * relaxScore + 448.0;
    // ON時間を45秒～200秒に制限
    onTimeSec = constrain(onTimeSec, 45, 200);
    unsigned long onDuration = (unsigned long)(onTimeSec * 1000);  // ミリ秒に変換

    Serial.print("Solenoid Valve: ON for ");
    Serial.print(onTimeSec);
    Serial.println(" seconds");

    // ソレノイドバルブをONにし、指定時間後にOFFにする
    digitalWrite(RELAY_PIN, HIGH);
    delay(onDuration);
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Solenoid Valve: OFF");
  } else {
    Serial.println("Failed to get data from Firebase.");
  }

  // 1分ごとにFirebaseからデータを更新
  delay(60000);
}


