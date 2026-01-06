#ifndef FLUTTER_PLUGIN_ZOOM_WINDOWS_PLUGIN_H_
#define FLUTTER_PLUGIN_ZOOM_WINDOWS_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/event_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <flutter/standard_method_codec.h>

#include <memory>

namespace zoom_windows {

class ZoomWindowsPlugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(flutter::PluginRegistrarWindows *registrar);

  ZoomWindowsPlugin(flutter::PluginRegistrarWindows* registrar);

  virtual ~ZoomWindowsPlugin();

  // Disallow copy and assign.
  ZoomWindowsPlugin(const ZoomWindowsPlugin&) = delete;
  ZoomWindowsPlugin& operator=(const ZoomWindowsPlugin&) = delete;

  // Called when a method is called on this plugin's channel from Dart.
  void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue> &method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

 private:
  void SetupEventChannel(flutter::PluginRegistrarWindows* registrar);
  void SetupCallbacks();

  void InitSDK(const flutter::MethodCall<flutter::EncodableValue>& method_call,
               std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void JoinMeeting(const flutter::MethodCall<flutter::EncodableValue>& method_call,
                   std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void StartMeeting(const flutter::MethodCall<flutter::EncodableValue>& method_call,
                    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void LeaveMeeting(const flutter::MethodCall<flutter::EncodableValue>& method_call,
                    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void GetMeetingStatus(std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void GetSDKVersion(std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

  flutter::PluginRegistrarWindows* m_registrar;
  std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> m_methodChannel;
  std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> m_eventChannel;
  std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> m_eventSink;
};

}  // namespace zoom_windows

#endif  // FLUTTER_PLUGIN_ZOOM_WINDOWS_PLUGIN_H_
