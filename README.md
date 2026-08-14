# STM32 Wired DS4 Lib

STM32F446ZE を USB Host として使い、有線接続した DualShock 4 (DS4) の入力取得と出力制御を試すための実験リポジトリです。

現状は、単なるサンプルというより **STM32CubeF4 の USB Host HID を土台にしつつ、DS4 を素直に扱うための最小構成** に寄せています。

## できること

- STM32F446ZE + USB OTG FS で DS4 を有線接続して認識
- 生の入力レポートから状態をデコード
- ボタン、D-Pad、スティック、L2/R2 の取得
- バッテリ値、ジャイロ、加速度の取得
- ライトバー、振動、点滅の出力制御
- UART ログで接続状態や入力状態を確認

## ディレクトリ構成

- `ds4_lib/`
  - DS4 向けの薄いライブラリ本体
- `Src/`, `Inc/`
  - STM32F446ZE 用のサンプルアプリ
- `patched_usb_host/`
  - ST 純正 HID Host 実装に対する差し替え用ファイル
- `build.bat`
  - Arm GNU Toolchain でビルド
- `flash.bat`
  - STM32CubeProgrammer CLI で書き込み

## 前提環境

このリポジトリは、以下のようなローカル環境を前提にしています。

- ボード: `NUCLEO-F446ZE`
- STM32CubeF4: `C:\Users\ishikawa-open\STM32Cube\Repository\STM32Cube_FW_F4_V1.28.3`
- Arm GNU Toolchain: `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin`
- STM32CubeProgrammer CLI: `C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe`

`build.bat` と `flash.bat` は絶対パス前提なので、環境が違う場合は適宜書き換えてください。

## ビルド方法

リポジトリ直下で以下を実行します。

```bat
build.bat
```

成功すると `build/firmware.elf` と `build/firmware.bin` が生成されます。

## 書き込み方法

```bat
flash.bat
```

## 実行時の見え方

ST-LINK VCP の UART (115200 8N1) にログを出します。起動直後はだいたい以下のような流れです。

- `USB host detect sample booted`
- `Waiting for USB device...`
- `USB device connected`
- `USB HID class active`

接続後は、ホスト状態やインターフェース情報、DS4 の入力状態が継続的に出力されます。

## サンプルアプリの挙動

`Src/main.c` では以下を行っています。

- `USBH_Process()` を定期実行
- `DS4H_Process()` で入力レポート受信とデコード
- `DS4H_LogState()` で状態を UART 出力
- ボタン入力に応じてライトバー色を変更
- L2/R2 のアナログ値で振動強度を変更
- L1/R1 押下中は点滅設定
- PS ボタンで出力をオフ

## なぜ patched_usb_host があるのか

DS4 は USB 上では HID デバイスですが、単純な Boot Keyboard / Boot Mouse としては扱いにくいです。

STM32CubeF4 の標準 HID Host をそのまま使うと、

- enumeration までは進む
- しかし DS4 の継続的な input report 取得にうまく乗らない

というパターンが起きやすかったため、**DS4 向けに最小限の手当てを入れた HID Host 側ファイル**を `patched_usb_host/` に置いています。

## ライブラリの使い方

基本 API は `ds4_lib/Inc/ds4h.h` にあります。

```c
DS4H_HandleTypeDef hds4;

DS4H_Init(&hds4, &hUSBHost);
for (;;) {
    USBH_Process(&hUSBHost);
    if (DS4H_Process(&hds4) == DS4H_OK) {
        DS4H_LogState(&hds4);
    }
}
```

用途別ヘッダ:

- ボタン補助: `ds4h_buttons.h`
- アナログ値/IMU: `ds4h_analog.h`
- ライトバー/振動: `ds4h_output.h`

詳しくは `ds4_lib/README.md` を参照してください。

## 現状の注意点

- ボード依存コードは F446ZE 向けのままです
- `build.bat` は STM32CubeIDE プロジェクトではなく、手組みビルドです
- DS4 の USB PID は現状 `0x05C4` を前提にしています
- 別リビジョンや互換コントローラでは調整が必要な可能性があります

## 今後やれそうなこと

- F411 系ボード向け設定の整理
- report descriptor や endpoint 情報のログ強化
- `JustPressed` / `JustReleased` 系 API の追加
- CubeMX / CubeIDE ベースの再構成
- 複数 PID や互換パッドへの対応

## メモ

このリポジトリは、まず **DS4 の生レポートを STM32 で安定して受ける** ことを優先して育てたものです。
最初から抽象化しすぎず、UART ログで挙動を追いやすい形を意識しています。
