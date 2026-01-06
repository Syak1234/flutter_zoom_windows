# Flutter Windows Zoom Integration

A production-ready Flutter Windows application integrating the Zoom Meeting SDK (v6.6.11.23775).

## Features
- **Native Zoom UI**: Integrates the standard Zoom Meeting UI for Windows.
- **JWT Authorization**: Custom local JWT generation logic in Dart.
- **Manual Debugging**: Includes a "Manual Token" mode to paste JWTs directly for testing.
- **Custom Native Plugin**: Uses a C++ plugin (`zoom_windows`) to bridge Flutter and the Zoom SDK.

## ⚠️ Important: Missing SDK Files
Due to GitHub file size limits, the actual C++ Zoom SDK libraries are **NOT** included in this repository.

**Before building, you must:**
1.  Download the **Zoom Meeting SDK for Windows** (v6.6.11.23775).
2.  Place the extracted SDK folder at:
    `packages/zoom_windows/third_party/zoom_sdk/zoom-sdk-windows-6.6.11.23775`

The structure should look like:
- `packages/zoom_windows/third_party/zoom_sdk/zoom-sdk-windows-6.6.11.23775/bin`
- `packages/zoom_windows/third_party/zoom_sdk/zoom-sdk-windows-6.6.11.23775/h`
- `packages/zoom_windows/third_party/zoom_sdk/zoom-sdk-windows-6.6.11.23775/lib`

## Getting Started

### Prerequisites
- **Flutter SDK**: v3.38.3 (Stable) or higher.
- **C++ Standard**: C++ 17 (Defined in `windows/CMakeLists.txt`).
- **Visual Studio**: 2019 or later with "Desktop development with C++".

### Installation
1.  Clone the repo:
    ```bash
    git clone <your-repo-url>
    cd flutter_win_zoom
    ```
2.  Install dependencies:
    ```bash
    flutter pub get
    ```
3.  **Ensure you added the C++ SDK files** (see above).

### Running the App
```bash
flutter run -d windows
```

### Configuration & Troubleshooting
The app requires valid **Zoom Meeting SDK** credentials (Client Key & Secret).

1.  **Standard Mode**: Enter your Client Key and Secret in the provided fields. The app will verify the system time and generate a JWT locally.
2.  **Manual Token Mode**: If you face "Invalid Token" errors, toggle "Manual Token". Use [jwt.io](https://jwt.io) to generate a token with your secret and paste it in.
    - Payload Template:
      ```json
      {
        "appKey": "YOUR_SDK_KEY",
        "iat": <CURRENT_TIMESTAMP>,
        "exp": <CURRENT_TIMESTAMP + 5000>,
        "tokenExp": <CURRENT_TIMESTAMP + 5000>
      }
      ```

## Project Structure
- `lib/main.dart`: Main Flutter UI and JWT logic.
- `packages/zoom_windows/`: Custom Flutter plugin containing C++ native code.
- `packages/zoom_windows/windows/`: Native C++ implementation (`ZoomSDKManager`, `ZoomWindowsPlugin`).
