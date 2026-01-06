#include "zoom_windows_plugin.h"
#include "zoom_sdk_manager.h"

#include <flutter/method_channel.h>
#include <flutter/event_channel.h>
#include <flutter/event_stream_handler_functions.h>
#include <flutter/plugin_registrar_windows.h>
#include <flutter/standard_method_codec.h>

#include <memory>
#include <sstream>

namespace zoom_windows {

void ZoomWindowsPlugin::RegisterWithRegistrar(
    flutter::PluginRegistrarWindows *registrar) {
  auto plugin = std::make_unique<ZoomWindowsPlugin>(registrar);
  registrar->AddPlugin(std::move(plugin));
}

ZoomWindowsPlugin::ZoomWindowsPlugin(flutter::PluginRegistrarWindows* registrar)
    : m_registrar(registrar) {
    
    // Setup method channel
    m_methodChannel = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
        registrar->messenger(),
        "zoom_windows",
        &flutter::StandardMethodCodec::GetInstance());
    
    m_methodChannel->SetMethodCallHandler(
        [this](const auto& call, auto result) {
            this->HandleMethodCall(call, std::move(result));
        });
    
    // Setup event channel
    SetupEventChannel(registrar);
    
    // Setup callbacks
    SetupCallbacks();
}

ZoomWindowsPlugin::~ZoomWindowsPlugin() {
    // Cleanup SDK on plugin destruction
    ZoomSDKManager::GetInstance().CleanupSDK();
}

void ZoomWindowsPlugin::SetupEventChannel(flutter::PluginRegistrarWindows* registrar) {
    m_eventChannel = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
        registrar->messenger(),
        "zoom_windows/events",
        &flutter::StandardMethodCodec::GetInstance());
    
    auto handler = std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
        [this](const flutter::EncodableValue* arguments,
               std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
            -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
            m_eventSink = std::move(events);
            return nullptr;
        },
        [this](const flutter::EncodableValue* arguments)
            -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
            m_eventSink = nullptr;
            return nullptr;
        });
    
    m_eventChannel->SetStreamHandler(std::move(handler));
}

void ZoomWindowsPlugin::SetupCallbacks() {
    // Auth callback
    ZoomSDKManager::GetInstance().SetAuthCallback(
        [this](int authResult, const std::wstring& message) {
            if (m_eventSink) {
                flutter::EncodableMap eventData;
                eventData[flutter::EncodableValue("type")] = flutter::EncodableValue("auth");
                eventData[flutter::EncodableValue("result")] = flutter::EncodableValue(authResult);
                eventData[flutter::EncodableValue("message")] = 
                    flutter::EncodableValue(ZoomSDKManager::WStringToString(message));
                
                m_eventSink->Success(flutter::EncodableValue(eventData));
            }
        });
    
    // Meeting status callback
    ZoomSDKManager::GetInstance().SetMeetingStatusCallback(
        [this](int status, int reason) {
            if (m_eventSink) {
                flutter::EncodableMap eventData;
                eventData[flutter::EncodableValue("type")] = flutter::EncodableValue("meeting_status");
                eventData[flutter::EncodableValue("status")] = flutter::EncodableValue(status);
                eventData[flutter::EncodableValue("reason")] = flutter::EncodableValue(reason);
                
                m_eventSink->Success(flutter::EncodableValue(eventData));
            }
        });
}

void ZoomWindowsPlugin::HandleMethodCall(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    const std::string& method = method_call.method_name();
    
    if (method == "initSDK") {
        InitSDK(method_call, std::move(result));
    } else if (method == "joinMeeting") {
        JoinMeeting(method_call, std::move(result));
    } else if (method == "startMeeting") {
        StartMeeting(method_call, std::move(result));
    } else if (method == "leaveMeeting") {
        LeaveMeeting(method_call, std::move(result));
    } else if (method == "getMeetingStatus") {
        GetMeetingStatus(std::move(result));
    } else if (method == "getSDKVersion") {
        GetSDKVersion(std::move(result));
    } else {
        result->NotImplemented();
    }
}

void ZoomWindowsPlugin::InitSDK(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    const auto* args = std::get_if<flutter::EncodableMap>(method_call.arguments());
    if (!args) {
        result->Error("INVALID_ARGUMENTS", "Arguments must be a map");
        return;
    }
    
    auto jwtIt = args->find(flutter::EncodableValue("jwtToken"));
    if (jwtIt == args->end()) {
        result->Error("MISSING_JWT", "JWT token is required");
        return;
    }
    
    const auto* jwtToken = std::get_if<std::string>(&jwtIt->second);
    if (!jwtToken || jwtToken->empty()) {
        result->Error("INVALID_JWT", "JWT token must be a non-empty string");
        return;
    }
    
    std::wstring wJwtToken = ZoomSDKManager::StringToWString(*jwtToken);
    bool success = ZoomSDKManager::GetInstance().InitSDK(wJwtToken);
    
    result->Success(flutter::EncodableValue(success));
}

void ZoomWindowsPlugin::JoinMeeting(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    const auto* args = std::get_if<flutter::EncodableMap>(method_call.arguments());
    if (!args) {
        result->Error("INVALID_ARGUMENTS", "Arguments must be a map");
        return;
    }
    
    // Get meeting number
    auto meetingNumIt = args->find(flutter::EncodableValue("meetingNumber"));
    if (meetingNumIt == args->end()) {
        result->Error("MISSING_MEETING_NUMBER", "Meeting number is required");
        return;
    }
    
    UINT64 meetingNumber = 0;
    if (const auto* intVal = std::get_if<int>(&meetingNumIt->second)) {
        meetingNumber = static_cast<UINT64>(*intVal);
    } else if (const auto* int64Val = std::get_if<int64_t>(&meetingNumIt->second)) {
        meetingNumber = static_cast<UINT64>(*int64Val);
    } else if (const auto* strVal = std::get_if<std::string>(&meetingNumIt->second)) {
        meetingNumber = std::stoull(*strVal);
    } else {
        result->Error("INVALID_MEETING_NUMBER", "Meeting number must be a number or string");
        return;
    }
    
    // Get password
    std::wstring password;
    auto pwdIt = args->find(flutter::EncodableValue("password"));
    if (pwdIt != args->end()) {
        if (const auto* strVal = std::get_if<std::string>(&pwdIt->second)) {
            password = ZoomSDKManager::StringToWString(*strVal);
        }
    }
    
    // Get display name
    std::wstring displayName = L"Flutter User";
    auto nameIt = args->find(flutter::EncodableValue("displayName"));
    if (nameIt != args->end()) {
        if (const auto* strVal = std::get_if<std::string>(&nameIt->second)) {
            displayName = ZoomSDKManager::StringToWString(*strVal);
        }
    }
    
    // Get ZAK token (optional)
    std::wstring zakToken;
    auto zakIt = args->find(flutter::EncodableValue("zakToken"));
    if (zakIt != args->end()) {
        if (const auto* strVal = std::get_if<std::string>(&zakIt->second)) {
            zakToken = ZoomSDKManager::StringToWString(*strVal);
        }
    }
    
    bool success = ZoomSDKManager::GetInstance().JoinMeeting(meetingNumber, password, displayName, zakToken);
    result->Success(flutter::EncodableValue(success));
}

void ZoomWindowsPlugin::StartMeeting(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    const auto* args = std::get_if<flutter::EncodableMap>(method_call.arguments());
    if (!args) {
        result->Error("INVALID_ARGUMENTS", "Arguments must be a map");
        return;
    }
    
    // Get meeting number
    auto meetingNumIt = args->find(flutter::EncodableValue("meetingNumber"));
    if (meetingNumIt == args->end()) {
        result->Error("MISSING_MEETING_NUMBER", "Meeting number is required");
        return;
    }
    
    UINT64 meetingNumber = 0;
    if (const auto* intVal = std::get_if<int>(&meetingNumIt->second)) {
        meetingNumber = static_cast<UINT64>(*intVal);
    } else if (const auto* int64Val = std::get_if<int64_t>(&meetingNumIt->second)) {
        meetingNumber = static_cast<UINT64>(*int64Val);
    } else if (const auto* strVal = std::get_if<std::string>(&meetingNumIt->second)) {
        meetingNumber = std::stoull(*strVal);
    }
    
    // Get ZAK token (required for starting)
    auto zakIt = args->find(flutter::EncodableValue("zakToken"));
    if (zakIt == args->end()) {
        result->Error("MISSING_ZAK", "ZAK token is required for starting a meeting");
        return;
    }
    
    std::wstring zakToken;
    if (const auto* strVal = std::get_if<std::string>(&zakIt->second)) {
        zakToken = ZoomSDKManager::StringToWString(*strVal);
    }
    
    // Get display name
    std::wstring displayName = L"Host";
    auto nameIt = args->find(flutter::EncodableValue("displayName"));
    if (nameIt != args->end()) {
        if (const auto* strVal = std::get_if<std::string>(&nameIt->second)) {
            displayName = ZoomSDKManager::StringToWString(*strVal);
        }
    }
    
    bool success = ZoomSDKManager::GetInstance().StartMeeting(meetingNumber, zakToken, displayName);
    result->Success(flutter::EncodableValue(success));
}

void ZoomWindowsPlugin::LeaveMeeting(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    bool endMeeting = false;
    const auto* args = std::get_if<flutter::EncodableMap>(method_call.arguments());
    if (args) {
        auto endIt = args->find(flutter::EncodableValue("endMeeting"));
        if (endIt != args->end()) {
            if (const auto* boolVal = std::get_if<bool>(&endIt->second)) {
                endMeeting = *boolVal;
            }
        }
    }
    
    bool success = ZoomSDKManager::GetInstance().LeaveMeeting(endMeeting);
    result->Success(flutter::EncodableValue(success));
}

void ZoomWindowsPlugin::GetMeetingStatus(
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    int status = ZoomSDKManager::GetInstance().GetMeetingStatus();
    result->Success(flutter::EncodableValue(status));
}

void ZoomWindowsPlugin::GetSDKVersion(
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    
    std::wstring version = ZoomSDKManager::GetInstance().GetSDKVersion();
    result->Success(flutter::EncodableValue(ZoomSDKManager::WStringToString(version)));
}

} // namespace zoom_windows
