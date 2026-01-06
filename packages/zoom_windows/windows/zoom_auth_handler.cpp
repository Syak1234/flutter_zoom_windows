#include "zoom_auth_handler.h"
#include "zoom_sdk_manager.h"

namespace zoom_windows {

ZoomAuthHandler::ZoomAuthHandler(ZoomSDKManager* manager)
    : m_pManager(manager) {
}

ZoomAuthHandler::~ZoomAuthHandler() {
    m_pManager = nullptr;
}

void ZoomAuthHandler::onAuthenticationReturn(ZOOMSDK::AuthResult ret) {
    OutputDebugStringA(("Auth result: " + std::to_string(static_cast<int>(ret)) + "\n").c_str());
    
    if (m_pManager) {
        m_pManager->OnAuthComplete(ret);
    }
}

void ZoomAuthHandler::onLoginReturnWithReason(ZOOMSDK::LOGINSTATUS ret,
                                               ZOOMSDK::IAccountInfo* pAccountInfo,
                                               ZOOMSDK::LoginFailReason reason) {
    OutputDebugStringA(("Login status: " + std::to_string(static_cast<int>(ret)) + 
                       ", reason: " + std::to_string(static_cast<int>(reason)) + "\n").c_str());
}

void ZoomAuthHandler::onLogout() {
    OutputDebugStringA("User logged out\n");
}

void ZoomAuthHandler::onZoomIdentityExpired() {
    OutputDebugStringA("Zoom identity expired - need to re-login\n");
}

void ZoomAuthHandler::onZoomAuthIdentityExpired() {
    OutputDebugStringA("Zoom auth identity will expire in 10 minutes - need to re-auth\n");
}

void ZoomAuthHandler::onNotificationServiceStatus(ZOOMSDK::SDKNotificationServiceStatus status,
                                                   ZOOMSDK::SDKNotificationServiceError error) {
    OutputDebugStringA(("Notification service status: " + std::to_string(static_cast<int>(status)) +
                       ", error: " + std::to_string(static_cast<int>(error)) + "\n").c_str());
}

} // namespace zoom_windows
