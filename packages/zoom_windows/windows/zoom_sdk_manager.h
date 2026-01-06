#ifndef ZOOM_SDK_MANAGER_H_
#define ZOOM_SDK_MANAGER_H_

// Windows headers must come first
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdint.h>
#include <string>
#include <functional>
#include <map>

// Zoom SDK headers
#include "zoom_sdk_include.h"

namespace zoom_windows {

class ZoomAuthHandler;
class ZoomMeetingHandler;

// Callback types for Flutter integration
using AuthCallback = std::function<void(int authResult, const std::wstring& message)>;
using MeetingStatusCallback = std::function<void(int status, int reason)>;

class ZoomSDKManager {
public:
    static ZoomSDKManager& GetInstance();
    
    // SDK Lifecycle
    bool InitSDK(const std::wstring& jwtToken);
    void CleanupSDK();
    bool IsInitialized() const { return m_bInitialized; }
    
    // Authentication
    bool Authenticate(const std::wstring& jwtToken);
    bool IsAuthenticated() const { return m_bAuthenticated; }
    
    // Meeting Operations
    bool JoinMeeting(UINT64 meetingNumber, const std::wstring& password, 
                     const std::wstring& displayName, const std::wstring& zakToken = L"");
    bool StartMeeting(UINT64 meetingNumber, const std::wstring& zakToken,
                      const std::wstring& displayName);
    bool LeaveMeeting(bool endMeeting = false);
    int GetMeetingStatus() const;
    
    // SDK Info
    std::wstring GetSDKVersion() const;
    
    // Callbacks
    void SetAuthCallback(AuthCallback callback) { m_authCallback = callback; }
    void SetMeetingStatusCallback(MeetingStatusCallback callback) { m_meetingStatusCallback = callback; }
    
    // Common callback methods
    void OnAuthComplete(ZOOMSDK::AuthResult result);
    void OnMeetingStatusChanged(ZOOMSDK::MeetingStatus status, int reason);


    // Utility
    static std::string WStringToString(const std::wstring& wstr);
    static std::wstring StringToWString(const std::string& str);
    static std::string SDKErrorToString(ZOOMSDK::SDKError error);

private:
    ZoomSDKManager();
    ~ZoomSDKManager();
    ZoomSDKManager(const ZoomSDKManager&) = delete;
    ZoomSDKManager& operator=(const ZoomSDKManager&) = delete;

    bool CreateServices();
    void DestroyServices();

    bool m_bInitialized = false;
    bool m_bAuthenticated = false;

    ZOOMSDK::IAuthService* m_pAuthService = nullptr;
    ZOOMSDK::IMeetingService* m_pMeetingService = nullptr;

    ZoomAuthHandler* m_pAuthHandler = nullptr;
    ZoomMeetingHandler* m_pMeetingHandler = nullptr;

    AuthCallback m_authCallback = nullptr;
    MeetingStatusCallback m_meetingStatusCallback = nullptr;

    std::wstring m_jwtToken;
};

} // namespace zoom_windows


#endif // ZOOM_SDK_MANAGER_H_
