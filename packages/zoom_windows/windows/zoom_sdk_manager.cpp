// Windows headers
#include "zoom_sdk_manager.h"
#include <objidl.h>

// Fix macro conflict with Zoom SDK StartParam.param
#ifdef param
#undef param
#endif

#include "zoom_auth_handler.h"
#include "zoom_meeting_handler.h"
#include <codecvt>
#include <locale>

using namespace ZOOMSDK;

namespace zoom_windows {

ZoomSDKManager& ZoomSDKManager::GetInstance() {
    static ZoomSDKManager instance;
    return instance;
}

ZoomSDKManager::ZoomSDKManager() {
}

ZoomSDKManager::~ZoomSDKManager() {
    CleanupSDK();
}

bool ZoomSDKManager::InitSDK(const std::wstring& jwtToken) {
    if (m_bInitialized) {
        return true;
    }
    
    m_jwtToken = jwtToken;
    
    // Customize UI strings before InitSDK (Optional, but kept for better experience)
    ZOOMSDK::ICustomizedResourceHelper* pResourceHelper = nullptr;
    ZOOMSDK::RetrieveCustomizedResourceHelper(&pResourceHelper);
    if (pResourceHelper) {
        pResourceHelper->AddCustomizedStringResource(ZOOMSDK::SDK_Customized_Title_ZoomVideo, L"Zoom Meeting");
        pResourceHelper->AddCustomizedStringResource(ZOOMSDK::SDK_Customized_Title_FreeZoomVideo, L"Zoom Meeting");
    }

    InitParam initParam;
    initParam.strWebDomain = L"https://zoom.us";
    initParam.emLanguageID = LANGUAGE_English;
    initParam.enableLogByDefault = true;
    initParam.enableGenerateDump = true;
    
    // We are NO LONGER using ENABLE_CUSTOMIZED_UI_FLAG to use default SDK UI
    initParam.obConfigOpts.optionalFeatures = 0; 
    initParam.renderOpts.videoRenderMode = ZOOMSDK::ZoomSDKVideoRenderMode_Auto;
    initParam.hResInstance = GetModuleHandle(NULL);
    
    printf("Initializing SDK (Default UI Mode)\n");
    fflush(stdout);

    SDKError err = ZOOMSDK::InitSDK(initParam);
    if (err != SDKERR_SUCCESS) {
        printf("InitSDK failed: %s\n", SDKErrorToString(err).c_str());
        return false;
    }
    
    m_bInitialized = true;
    
    if (!CreateServices()) {
        CleanupSDK();
        return false;
    }
    
    if (!Authenticate(jwtToken)) {
        printf("Authentication initiation failed\n");
    }
    
    return true;
}

bool ZoomSDKManager::CreateServices() {
    SDKError err;
    
    err = CreateAuthService(&m_pAuthService);
    if (err != SDKERR_SUCCESS || !m_pAuthService) {
        return false;
    }
    
    m_pAuthHandler = new ZoomAuthHandler(this);
    err = m_pAuthService->SetEvent(m_pAuthHandler);
    if (err != SDKERR_SUCCESS) {
        return false;
    }
    
    err = CreateMeetingService(&m_pMeetingService);
    if (err != SDKERR_SUCCESS || !m_pMeetingService) {
        return false;
    }
    
    m_pMeetingHandler = new ZoomMeetingHandler(this);
    err = m_pMeetingService->SetEvent(m_pMeetingHandler);
    if (err != SDKERR_SUCCESS) {
        return false;
    }

    return true;
}

void ZoomSDKManager::CleanupSDK() {
    if (m_bInitialized) {
        DestroyServices();
        ZOOMSDK::CleanUPSDK();
        m_bInitialized = false;
        m_bAuthenticated = false;
    }
}

void ZoomSDKManager::DestroyServices() {
    if (m_pAuthService) {
        if (m_pAuthHandler) {
            m_pAuthService->SetEvent(nullptr);
            delete m_pAuthHandler;
            m_pAuthHandler = nullptr;
        }
        ZOOMSDK::DestroyAuthService(m_pAuthService);
        m_pAuthService = nullptr;
    }
    
    if (m_pMeetingService) {
        // Clear UI Controller events if possible before deleting the handler
        ZOOMSDK::IMeetingUIController* pUIController = m_pMeetingService->GetUIController();
        if (pUIController) {
            pUIController->SetEvent(nullptr);
        }

        if (m_pMeetingHandler) {
            m_pMeetingService->SetEvent(nullptr);
            delete m_pMeetingHandler;
            m_pMeetingHandler = nullptr;
        }
        ZOOMSDK::DestroyMeetingService(m_pMeetingService);
        m_pMeetingService = nullptr;
    }
}

bool ZoomSDKManager::Authenticate(const std::wstring& jwtToken) {
    if (!m_bInitialized || !m_pAuthService) {
        return false;
    }
    
    // Debug: Print the token we are passing to the SDK
    std::string strToken = WStringToString(m_jwtToken);
    printf("DEBUG: calling SDKAuth with Token (len=%zu): %s\n", strToken.length(), strToken.c_str());
    fflush(stdout);

    AuthContext authContext;
    // Use the member variable to ensure pointer validity matches the manager's lifetime
    authContext.jwt_token = m_jwtToken.c_str();
    
    SDKError err = m_pAuthService->SDKAuth(authContext);
    printf("DEBUG: SDKAuth returned error code: %d\n", err);
    fflush(stdout);
    
    return err == SDKERR_SUCCESS;
}

bool ZoomSDKManager::JoinMeeting(UINT64 meetingNumber, const std::wstring& password,
                                  const std::wstring& displayName, const std::wstring& zakToken) {
    if (!m_bInitialized || !m_bAuthenticated || !m_pMeetingService) {
        return false;
    }
    
    JoinParam joinParam;
    joinParam.userType = SDK_UT_WITHOUT_LOGIN;
    
    JoinParam4WithoutLogin& param = joinParam.param.withoutloginuserJoin;
    param.meetingNumber = meetingNumber;
    param.psw = password.c_str();
    param.userName = displayName.c_str();
    param.userZAK = zakToken.empty() ? nullptr : zakToken.c_str();
    param.isVideoOff = false;
    param.isAudioOff = false;
    
    SDKError err = m_pMeetingService->Join(joinParam);
    return err == SDKERR_SUCCESS;
}

bool ZoomSDKManager::StartMeeting(UINT64 meetingNumber, const std::wstring& zakToken,
                                   const std::wstring& displayName) {
    if (!m_bInitialized || !m_bAuthenticated || !m_pMeetingService) {
        return false;
    }
    
    ZOOMSDK::StartParam sParam;
    sParam.userType = ZOOMSDK::SDK_UT_WITHOUT_LOGIN;
    
    ZOOMSDK::StartParam4WithoutLogin& param = sParam.param.withoutloginStart;
    param.meetingNumber = meetingNumber;
    param.userZAK = zakToken.c_str();
    param.userName = displayName.c_str();
    param.zoomuserType = ZOOMSDK::ZoomUserType_APIUSER;
    param.isVideoOff = false;
    param.isAudioOff = false;
    
    SDKError err = m_pMeetingService->Start(sParam);
    return err == SDKERR_SUCCESS;
}

bool ZoomSDKManager::LeaveMeeting(bool endMeeting) {
    if (!m_pMeetingService) {
        return false;
    }
    
    LeaveMeetingCmd cmd = endMeeting ? END_MEETING : LEAVE_MEETING;
    SDKError err = m_pMeetingService->Leave(cmd);
    return err == SDKERR_SUCCESS;
}

int ZoomSDKManager::GetMeetingStatus() const {
    if (!m_pMeetingService) {
        return static_cast<int>(MEETING_STATUS_IDLE);
    }
    return static_cast<int>(m_pMeetingService->GetMeetingStatus());
}

std::wstring ZoomSDKManager::GetSDKVersion() const {
    const zchar_t* version = ZOOMSDK::GetSDKVersion();
    return version ? std::wstring(version) : L"Unknown";
}

void ZoomSDKManager::OnAuthComplete(AuthResult result) {
    m_bAuthenticated = (result == AUTHRET_SUCCESS);
    if (m_authCallback) {
        m_authCallback(static_cast<int>(result), m_bAuthenticated ? L"Authenticated" : L"Authentication Failed");
    }
}

void ZoomSDKManager::OnMeetingStatusChanged(MeetingStatus status, int reason) {
    printf("Meeting status changed: %d, reason: %d\n", status, reason);
    fflush(stdout);

    if (status == MEETING_STATUS_INMEETING) {
        // Apply all UI restrictions once we are successfully in the meeting
        ZOOMSDK::IMeetingConfiguration* pConfig = m_pMeetingService->GetMeetingConfiguration();
        if (pConfig) {
            // 1. Hide Share Button
            pConfig->HideShareButtonOnMeetingUI(true);
            
            // 2. Hide Invite Button (As requested: disable user click)
            pConfig->EnableInviteButtonOnMeetingUI(false);
            
            // 3. Hide Meeting Info (Shield)
            pConfig->HideMeetingInfoOnMeetingUI(true);
            
            // 4. Disable Copy/Link features
            pConfig->HideCopyUrlOnInviteWindow(true);
            pConfig->HideCopyInvitationOnInviteWindow(true);
            pConfig->EnableInviteLinkOnMeetingUI(false);
            
            // 5. Redirect Participant List as a fallback/disabled state
            pConfig->RedirectClickParticipantListBTNEvent(true);
            
            // 6. Hide Sharing Toolbar from the start
            pConfig->SetSharingToolbarVisibility(false);

            OutputDebugStringA("Applied All UI Restrictions: Share, Invite, Info, and Copy disabled.\n");
        }

        ZOOMSDK::IMeetingUIController* pUIController = m_pMeetingService->GetUIController();
        if (pUIController) {
            // CRITICAL: Attach our handler for redirected events
            pUIController->SetEvent(m_pMeetingHandler);
            
            // Suppress sharing overlays
            pUIController->ShowSharingToolbar(false);
            pUIController->ShowSharingFrameWindows(false);
            
            OutputDebugStringA("UI Controller Event Handler set and Sharing Overlays suppressed.\n");

            // 7. Prevent Screen Capture (Screenshot/Recording)
            HWND hFirst = NULL;
            HWND hSecond = NULL;
            if (pUIController->GetMeetingUIWnd(hFirst, hSecond) == SDKERR_SUCCESS) {
                // WDA_MONITOR (0x01) ensures the window is only visible on a monitor. 
                // It shows as black in screenshots and screen recordings.
                if (hFirst) SetWindowDisplayAffinity(hFirst, 0x00000001); // WDA_MONITOR
                if (hSecond) SetWindowDisplayAffinity(hSecond, 0x00000001); // WDA_MONITOR
                OutputDebugStringA("Applied Screen Capture Prevention (WDA_MONITOR) to meeting windows.\n");
            }
        }
    }

    if (m_meetingStatusCallback) {
        m_meetingStatusCallback(static_cast<int>(status), reason);
    }
}

// Utility functions
std::string ZoomSDKManager::WStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    std::string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
}

std::wstring ZoomSDKManager::StringToWString(const std::string& str) {
    if (str.empty()) return std::wstring();
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), NULL, 0);
    std::wstring wstrTo(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
    return wstrTo;
}

std::string ZoomSDKManager::SDKErrorToString(SDKError error) {
    switch (error) {
        case SDKERR_SUCCESS: return "SUCCESS";
        case SDKERR_NO_IMPL: return "NO_IMPL";
        case SDKERR_WRONG_USAGE: return "WRONG_USAGE";
        case SDKERR_INVALID_PARAMETER: return "INVALID_PARAMETER";
        case SDKERR_MODULE_LOAD_FAILED: return "MODULE_LOAD_FAILED";
        case SDKERR_MEMORY_FAILED: return "MEMORY_FAILED";
        case SDKERR_SERVICE_FAILED: return "SERVICE_FAILED";
        case SDKERR_UNINITIALIZE: return "UNINITIALIZE";
        case SDKERR_UNAUTHENTICATION: return "UNAUTHENTICATION";
        case SDKERR_NO_PERMISSION: return "NO_PERMISSION";
        case SDKERR_UNKNOWN: return "UNKNOWN";
        case SDKERR_OTHER_SDK_INSTANCE_RUNNING: return "OTHER_SDK_INSTANCE_RUNNING";
        case SDKERR_INTERNAL_ERROR: return "INTERNAL_ERROR";
        default: return "ERROR_CODE_" + std::to_string(static_cast<int>(error));
    }
}

} // namespace zoom_windows
