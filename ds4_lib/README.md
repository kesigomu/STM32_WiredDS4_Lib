# ds4_lib

`ds4_lib` は、STM32 の USB Host 上で有線 DualShock 4 を扱うための薄い補助ライブラリです。

狙いは、STM32CubeF4 の HID Host ミドルウェアを全面的に包み直すことではなく、**DS4 の input report / output report を実用的に扱う最小 API を揃えること**です。

## 構成

- `Inc/ds4h.h`
  - 基本 API とハンドル定義
- `Inc/ds4h_types.h`
  - 状態構造体、列挙体、ボタン定義
- `Inc/ds4h_port.h`
  - ログ出力や移植層向け宣言
- `Inc/ds4h_buttons.h`
  - ボタン状態のヘルパー
- `Inc/ds4h_analog.h`
  - スティック、トリガ、バッテリ、IMU のアクセサ
- `Inc/ds4h_output.h`
  - ライトバー、振動、点滅の制御 API

## 代表 API

### 初期化とポーリング

```c
DS4H_HandleTypeDef hds4;

DS4H_Init(&hds4, &hUSBHost);

for (;;) {
    USBH_Process(&hUSBHost);

    if (DS4H_Process(&hds4) == DS4H_OK) {
        // 新しい状態が取れた
    }
}
```

### 接続確認

```c
if (DS4H_IsConnected(&hds4)) {
    // 接続済み
}

if (DS4H_IsStreaming(&hds4)) {
    // 入力レポートを継続受信中
}
```

### 状態取得

```c
DS4H_StateTypeDef state;
if (DS4H_GetState(&hds4, &state) == DS4H_OK) {
    // state を参照
}
```

### ボタン参照

```c
if (DS4H_IsCrossPressed(&hds4)) {
    // × 押下中
}

if (DS4H_IsDPadUpPressed(&hds4)) {
    // 上入力中
}
```

### アナログ値参照

```c
uint8_t lx = DS4H_GetLeftStickX(&hds4);
uint8_t l2 = DS4H_GetL2Value(&hds4);
float gx = DS4H_GetGyroXRadPerSec(&hds4);
float az = DS4H_GetAccelZMs2(&hds4);
```

### 出力制御

```c
DS4H_SetLightBar(&hds4, 0x00, 0x00, 0xFF);
DS4H_SetRumble(&hds4, 0x20, 0x80);
DS4H_SetFlash(&hds4, 0x10, 0x10);
```

## 設計メモ

- API 名は HAL 風にそろえています
- `DS4H_Process()` が中心です
- 入力は 64 バイトの USB パケットを前提にしています
- 出力は USB output report ID `0x05` を使っています
- ST 標準の Boot HID 想定だけでは足りないため、DS4 向けの実装を足しています

## 注意点

- いまはまず有線 DS4 を安定して扱うことを優先しています
- Bluetooth 対応はしていません
- report format は手元の DS4 実機ベースです
- コントローラの世代差がある場合はスケールや byte layout の見直しが必要かもしれません
