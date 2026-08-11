# AtomS3 Web Message Marquee

Send a message from a web browser and display it as a scrolling marquee on the M5Stack AtomS3 LCD.

Webブラウザーから送ったメッセージを、M5Stack AtomS3のLCDへ横スクロール表示するサンプルです。

[日本語](#日本語) | [English](#english)

## Screenshot / スクリーンショット

![AtomS3 Web Message Marquee interface](docs/images/web-interface.png)

---

## 日本語

### 概要

AtomS3上でWebサーバーを動かし、スマートフォンやPCから送信した短いメッセージを128×128 LCDへ横スクロール表示します。
メッセージとスクロール速度はAtomS3の不揮発領域へ保存され、電源を入れ直しても最後の設定が復元されます。

### 機能

- Webブラウザーから最大80文字のメッセージを送信
- 日本語・英数字をLCDいっぱいの大きな白文字で横スクロール表示
- スクロール速度を10～200 px/秒で調整
- メッセージと速度を本体へ保存し、再起動後に自動復元
- LCDを押すと現在のIPアドレスを5秒間表示
- 通常のWi-Fi接続と、接続失敗時のアクセスポイントモードに対応
- 画像ファイルを使用しない軽量な8bit夜景風Web UI
- Web画面をファームウェアへ内蔵するため、外部Webサーバーは不要

### 必要なもの

- [M5Stack AtomS3](https://docs.m5stack.com/en/core/AtomS3)
- データ通信対応USB Type-Cケーブル
- Windows、macOS、またはLinuxを搭載したPC
- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE for VS Code](https://docs.platformio.org/en/latest/integration/ide/vscode.html)
- 2.4 GHz Wi-Fi（家庭や社内のWi-Fiへ接続する場合）

> [!IMPORTANT]
> AtomS3は5 GHz Wi-Fiへ接続できません。`XXXX-5G`などではなく、2.4 GHz側のSSIDを設定してください。

### セットアップ

#### 1. プロジェクトを開く

このリポジトリをGitでクローンするか、GitHubの **Code** → **Download ZIP** からダウンロードして展開します。
VS Codeを起動し、**ファイル** → **フォルダーを開く** から、`platformio.ini`があるフォルダーを開きます。

PlatformIOを初めて使用する場合は、VS Codeの拡張機能から `PlatformIO IDE` をインストールし、VS Codeを再起動してください。

#### 2. Wi-Fiを設定する

`include/wifi_config.example.h`をコピーし、コピーしたファイルの名前を`wifi_config.h`へ変更します。

```text
include/
├── wifi_config.example.h
└── wifi_config.h          ← 作成するファイル
```

`include/wifi_config.h`を開き、接続する2.4 GHz Wi-FiのSSIDとパスワードを入力します。

```cpp
#pragma once

#define WIFI_SSID "YOUR_2_4_GHZ_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

`include/wifi_config.h`は`.gitignore`へ登録されているため、通常はGitHubへアップロードされません。公開前には、実際のSSIDやパスワードが含まれていないことを必ず確認してください。

Wi-Fiを設定せず、後述のアクセスポイントモードだけで使用することもできます。

#### 3. AtomS3へ書き込む

1. AtomS3をデータ通信対応USB Type-CケーブルでPCへ接続します。
2. VS Code下部にあるPlatformIOのチェックマーク（Build）を押します。
3. 矢印（Upload）を押してファームウェアを書き込みます。
4. プラグアイコン（Serial Monitor）を押し、115200 bpsで起動メッセージを確認します。

PlatformIO Coreを使用する場合は、プロジェクトのフォルダーで次のコマンドを実行できます。

```shell
# ビルド
pio run

# AtomS3へ書き込み
pio run --target upload

# シリアルモニター
pio device monitor --baud 115200
```

書き込みポートはPlatformIOが自動検出します。複数のシリアル機器が接続されている場合は、PlatformIOから対象ポートを選択してください。

### Web画面を開く

#### 通常のWi-Fiへ接続できた場合

シリアルモニターへ次のように表示されます。

```text
Wi-Fi connected.
URL: http://atoms3-sign.local/
IP : http://192.168.1.23/
Web server started.
```

AtomS3と同じネットワークへ接続したスマートフォンまたはPCから、次のいずれかを開きます。

- `http://atoms3-sign.local/`
- シリアルモニターへ表示されたIPアドレス（例：`http://192.168.1.23/`）

端末やネットワークによっては`.local`を利用できません。その場合はIPアドレスを使用してください。AtomS3のLCDを押すと、現在のIPアドレスを5秒間確認できます。

#### アクセスポイントモードの場合

Wi-Fi設定がない場合、または15秒以内に指定したWi-Fiへ接続できなかった場合、AtomS3自身がアクセスポイントになります。

```text
Access point mode started.
SSID: AtomS3-Message
PASS: soundstone
URL : http://192.168.4.1/
```

スマートフォンまたはPCを次のWi-Fiへ接続してから、ブラウザーでURLを開きます。

- Wi-Fi名：`AtomS3-Message`
- パスワード：`soundstone`
- URL：`http://192.168.4.1/`

「インターネットへ接続されていません」と表示されても、この操作では問題ありません。

### メッセージを表示する

1. Web画面の「ながす ことば」へメッセージを入力します。
2. スライダーでスクロール速度を調整します。
3. 「夜空へ ながす」を押します。
4. AtomS3のLCDでメッセージが流れ始めます。

Windowsでは `Ctrl + Enter`、macOSでは `Command + Enter`でも送信できます。

### プロジェクト構成

```text
.
├── docs/
│   └── images/
│       └── web-interface.png    Web画面のスクリーンショット
├── include/
│   ├── wifi_config.example.h    Wi-Fi設定テンプレート
│   └── wifi_config.h            ローカルWi-Fi設定（Git管理対象外）
├── src/
│   ├── main.cpp                 Wi-Fi、Web API、LCDスクロール制御
│   └── web_page.h               Web画面のHTML、CSS、JavaScript
├── .gitignore
├── platformio.ini               PlatformIOビルド設定
└── README.md
```

### 主な設定

`src/main.cpp`の先頭付近で変更できます。

| 設定 | 初期値 | 説明 |
| --- | --- | --- |
| `MAX_MESSAGE_CHARS` | `80` | メッセージの最大文字数 |
| `MIN_SCROLL_SPEED` | `10` | 最低スクロール速度（px/秒） |
| `MAX_SCROLL_SPEED` | `200` | 最高スクロール速度（px/秒） |
| `DEFAULT_SCROLL_SPEED` | `200` | 初期スクロール速度（px/秒） |
| `HOST_NAME` | `atoms3-sign` | `.local`アクセスに使用するホスト名 |
| `AP_SSID` | `AtomS3-Message` | アクセスポイントモードのSSID |
| `AP_PASSWORD` | `soundstone` | アクセスポイントモードのパスワード |

> [!CAUTION]
> 公共の場所や共有環境で使用する場合は、`AP_PASSWORD`を別の8文字以上のパスワードへ変更してください。

### Web API

| メソッド | パス | 説明 |
| --- | --- | --- |
| `GET` | `/api/message` | 現在のメッセージと速度をJSONで取得 |
| `POST` | `/api/message` | `message`と`speed`を保存してLCDへ反映 |

POSTデータは`application/x-www-form-urlencoded`形式です。

### トラブルシューティング

#### `AtomS3-Message`が表示され、指定したWi-Fiへ接続されない

- SSIDが2.4 GHz側であることを確認します。
- SSIDとパスワードの大文字・小文字を確認します。
- `include/wifi_config.h`を保存した後、もう一度Uploadします。
- AtomS3をWi-Fiルーターへ近づけます。

#### `http://atoms3-sign.local/`を開けない

- AtomS3と操作端末が同じネットワークに接続されているか確認します。
- LCDを押してIPアドレスを表示し、そのIPをブラウザーで開きます。
- ゲストWi-Fiでは端末同士の通信が禁止されている場合があります。

#### 書き込みポートが表示されない

- 充電専用ではなく、データ通信対応USBケーブルを使用します。
- USBケーブルを挿し直すか、別のUSBポートを試します。
- 書き込み前に、ポートを使用している別のシリアルモニターを閉じます。
- 必要に応じてAtomS3をダウンロードモードへ切り替えます。

---

## English

### Overview

This project runs a web server on an M5Stack AtomS3 and displays short messages sent from a smartphone or PC as a horizontal scrolling marquee on its 128×128 LCD.
The message and scroll speed are stored in non-volatile memory and restored after a restart or power cycle.

### Features

- Send messages of up to 80 characters from a web browser
- Display Japanese and alphanumeric text as large scrolling white characters
- Adjust the scroll speed from 10 to 200 pixels per second
- Restore the saved message and speed after a restart
- Show the current IP address for five seconds by pressing the LCD
- Support both regular Wi-Fi and fallback access point modes
- Provide a lightweight 8-bit night-city web interface without image assets
- Serve the embedded web interface directly from the AtomS3

### Requirements

- [M5Stack AtomS3](https://docs.m5stack.com/en/core/AtomS3)
- A data-capable USB Type-C cable
- A Windows, macOS, or Linux computer
- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE for VS Code](https://docs.platformio.org/en/latest/integration/ide/vscode.html)
- A 2.4 GHz Wi-Fi network for station mode

> [!IMPORTANT]
> AtomS3 cannot connect to a 5 GHz Wi-Fi network. Select the 2.4 GHz SSID instead of an SSID such as `XXXX-5G`.

### Setup

#### 1. Open the project

Clone this repository with Git, or download and extract it using **Code** → **Download ZIP** on GitHub.
Start VS Code and open the folder containing `platformio.ini` using **File** → **Open Folder**.

If this is your first PlatformIO project, install `PlatformIO IDE` from the VS Code Extensions view and restart VS Code.

#### 2. Configure Wi-Fi

Copy `include/wifi_config.example.h` and rename the copy to `wifi_config.h`.

```text
include/
├── wifi_config.example.h
└── wifi_config.h          ← create this file
```

Open `include/wifi_config.h` and enter the SSID and password of your 2.4 GHz Wi-Fi network.

```cpp
#pragma once

#define WIFI_SSID "YOUR_2_4_GHZ_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

`include/wifi_config.h` is listed in `.gitignore`, so it is normally excluded from Git commits. Always confirm that your actual SSID and password are not included before publishing the repository.

You can also leave Wi-Fi unconfigured and use access point mode only.

#### 3. Upload to the AtomS3

1. Connect the AtomS3 to your computer with a data-capable USB Type-C cable.
2. Click the PlatformIO checkmark (**Build**) in the VS Code status bar.
3. Click the arrow (**Upload**) to upload the firmware.
4. Click the plug icon (**Serial Monitor**) and check the startup messages at 115200 bps.

If you use PlatformIO Core, run the following commands from the project directory:

```shell
# Build
pio run

# Upload to the AtomS3
pio run --target upload

# Open the serial monitor
pio device monitor --baud 115200
```

PlatformIO detects the upload port automatically. Select the correct port in PlatformIO if multiple serial devices are connected.

### Open the web interface

#### When connected to your regular Wi-Fi network

The serial monitor displays messages similar to the following:

```text
Wi-Fi connected.
URL: http://atoms3-sign.local/
IP : http://192.168.1.23/
Web server started.
```

Connect your smartphone or PC to the same network as the AtomS3 and open one of the following URLs:

- `http://atoms3-sign.local/`
- The IP address displayed in the serial monitor, such as `http://192.168.1.23/`

Some devices and networks do not support `.local` hostnames. Use the IP address in that case. Press the AtomS3 LCD to display the current IP address for five seconds.

#### When running in access point mode

If Wi-Fi is not configured or the AtomS3 cannot connect within 15 seconds, it starts its own access point.

```text
Access point mode started.
SSID: AtomS3-Message
PASS: soundstone
URL : http://192.168.4.1/
```

Connect your smartphone or PC to the following Wi-Fi network and open the URL in a browser:

- Wi-Fi name: `AtomS3-Message`
- Password: `soundstone`
- URL: `http://192.168.4.1/`

You can ignore the warning that this Wi-Fi network has no internet connection.

### Display a message

1. Enter a message in the **ながす ことば** field.
2. Adjust the scroll speed with the slider.
3. Press **夜空へ ながす**.
4. The message starts scrolling across the AtomS3 LCD.

You can also send the message with `Ctrl + Enter` on Windows or `Command + Enter` on macOS.

### Project structure

```text
.
├── docs/
│   └── images/
│       └── web-interface.png    Web interface screenshot
├── include/
│   ├── wifi_config.example.h    Wi-Fi configuration template
│   └── wifi_config.h            Local Wi-Fi settings, ignored by Git
├── src/
│   ├── main.cpp                 Wi-Fi, Web API, and LCD marquee control
│   └── web_page.h               Embedded HTML, CSS, and JavaScript
├── .gitignore
├── platformio.ini               PlatformIO build configuration
└── README.md
```

### Main configuration values

The following values can be changed near the top of `src/main.cpp`.

| Setting | Default | Description |
| --- | --- | --- |
| `MAX_MESSAGE_CHARS` | `80` | Maximum message length |
| `MIN_SCROLL_SPEED` | `10` | Minimum scroll speed in pixels per second |
| `MAX_SCROLL_SPEED` | `200` | Maximum scroll speed in pixels per second |
| `DEFAULT_SCROLL_SPEED` | `200` | Initial scroll speed in pixels per second |
| `HOST_NAME` | `atoms3-sign` | Hostname used for `.local` access |
| `AP_SSID` | `AtomS3-Message` | SSID used in access point mode |
| `AP_PASSWORD` | `soundstone` | Password used in access point mode |

> [!CAUTION]
> Change `AP_PASSWORD` to a different password of at least eight characters before using this project in a public or shared environment.

### Web API

| Method | Path | Description |
| --- | --- | --- |
| `GET` | `/api/message` | Get the current message and speed as JSON |
| `POST` | `/api/message` | Save `message` and `speed`, then update the LCD |

POST data uses the `application/x-www-form-urlencoded` format.

### Troubleshooting

#### `AtomS3-Message` appears instead of connecting to the configured Wi-Fi

- Confirm that the selected SSID uses the 2.4 GHz band.
- Check the capitalization of the SSID and password.
- Save `include/wifi_config.h` and upload the firmware again.
- Move the AtomS3 closer to the Wi-Fi router.

#### `http://atoms3-sign.local/` does not open

- Confirm that the AtomS3 and your browser device are on the same network.
- Press the LCD to show the current IP address and open that IP in a browser.
- Guest Wi-Fi networks may prevent devices from communicating with each other.

#### No upload port is available

- Use a data-capable USB cable rather than a charge-only cable.
- Disconnect and reconnect the USB cable, or try another USB port.
- Close any other serial monitor using the port before uploading.
- Put the AtomS3 into download mode if necessary.
