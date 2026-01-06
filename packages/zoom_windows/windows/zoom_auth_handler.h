#ifndef ZOOM_AUTH_HANDLER_H_
#define ZOOM_AUTH_HANDLER_H_

#include "zoom_sdk_include.h"

namespace zoom_windows {

class ZoomSDKManager;

class ZoomAuthHandler : public ZOOMSDK::IAuthServiceEvent {
public:
    ZoomAuthHandler(ZoomSDKManager* manager);
    virtual ~ZoomAuthHandler();
    
    // IAuthServiceEvent implementation
    virtual void onAuthenticationReturn(ZOOMSDK::AuthResult ret) override;
    virtual void onLoginReturnWithReason(ZOOMSDK::LOGINSTATUS ret, 
                                         ZOOMSDK::IAccountInfo* pAccountInfo,
                                         ZOOMSDK::LoginFailReason reason) override;
    virtual void onLogout() override;
    virtual void onZoomIdentityExpired() override;
    virtual void onZoomAuthIdentityExpired() override;
    virtual void onNotificationServiceStatus(ZOOMSDK::SDKNotificationServiceStatus status,
                                             ZOOMSDK::SDKNotificationServiceError error) override;

private:
    ZoomSDKManager* m_pManager = nullptr;
};

} // namespace zoom_windows

#endif // ZOOM_AUTH_HANDLER_H_
