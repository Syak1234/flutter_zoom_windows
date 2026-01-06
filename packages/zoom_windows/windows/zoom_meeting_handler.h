#ifndef ZOOM_MEETING_HANDLER_H_
#define ZOOM_MEETING_HANDLER_H_

#include "zoom_sdk_include.h"

namespace zoom_windows {

class ZoomSDKManager;

class ZoomMeetingHandler : public ZOOMSDK::IMeetingServiceEvent, public ZOOMSDK::IMeetingUIControllerEvent {
public:
    ZoomMeetingHandler(ZoomSDKManager* manager);
    virtual ~ZoomMeetingHandler();
    
    // IMeetingServiceEvent implementation
    virtual void onMeetingStatusChanged(ZOOMSDK::MeetingStatus status, int iResult = 0) override;
    virtual void onMeetingStatisticsWarningNotification(ZOOMSDK::StatisticsWarningType type) override;
    virtual void onMeetingParameterNotification(const ZOOMSDK::MeetingParameter* meeting_param) override;
    virtual void onSuspendParticipantsActivities() override;
    virtual void onAICompanionActiveChangeNotice(bool bActive) override;
    virtual void onMeetingTopicChanged(const zchar_t* sTopic) override;
    virtual void onMeetingFullToWatchLiveStream(const zchar_t* liveStreamUrl) override;
    virtual void onUserNetworkStatusChanged(ZOOMSDK::MeetingComponentType type, ZOOMSDK::ConnectionQuality level, unsigned int userId, bool uplink) override;

    // IMeetingUIControllerEvent implementation
    virtual void onInviteBtnClicked(bool& bHandled) override;
    virtual void onStartShareBtnClicked() override;
    virtual void onEndMeetingBtnClicked() override {}
    virtual void onParticipantListBtnClicked() override;
    virtual void onCustomLiveStreamMenuClicked() override {}
    virtual void onZoomInviteDialogFailed() override {}
    virtual void onCCBTNClicked() override {}
    virtual void onAudioBtnClicked(ZOOMSDK::AudioBtnClickedCallbackInfo info) override {}
    virtual void onAudioMenuBtnClicked() override {}
    virtual void onBreakoutRoomBtnClicked() override {}

private:
    ZoomSDKManager* m_pManager = nullptr;
};

} // namespace zoom_windows

#endif // ZOOM_MEETING_HANDLER_H_
