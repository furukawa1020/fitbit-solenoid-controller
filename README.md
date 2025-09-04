# fitbit-solenoid-controller

## プロジェクト概要
このプロジェクトは、ESP32マイコンを用いて、Fitbitデバイスから取得したリラックス値（relaxationScore）に応じてソレノイドバルブ（リレー）を制御するIoTシステムです。Firebase Realtime Databaseを介してFitbitデータを取得し、リラックス値に基づきバルブのON時間を自動調整します。

## ファイル構成

### sketch_mar7c.ino
- ESP32のメインスケッチファイルです。
- Wi-Fi接続設定（SSID/PASSWORD）を記述。
- Firebase Realtime Databaseのホスト・認証情報を記述。
- ソレノイドバルブ制御用リレーのピン設定。
- setup関数でWi-Fi・Firebase初期化、リレー制御ピンの初期化。
- loop関数でFirebaseからリラックス値（float型）を取得。
- 線形マッピング（onTimeSec = -310 * relaxScore + 448）でバルブON時間を算出し、45秒～200秒に制限。
- バルブをONにし、指定時間後にOFF。
- 1分ごとにデータを更新。

## 動作概要
1. ESP32がWi-Fiに接続。
2. FirebaseからFitbitのリラックス値を取得。
3. リラックス値に応じてバルブON時間を計算。
4. バルブをON→指定時間後にOFF。
5. 1分ごとにデータを更新。

## 必要な環境・ライブラリ
- ESP32
- Arduino IDE
- FirebaseESP32ライブラリ
- Wi-Fi環境
- Firebase Realtime Database

## 3行コミット文
- Fitbitのリラックス値をFirebaseから取得し、ソレノイドバルブのON時間を自動調整
- Wi-Fi・Firebase初期化、リレー制御ピン設定、1分ごとにデータ更新
- 線形マッピングでON時間を45～200秒に制限し、バルブを制御
