#include "zoom_meeting_handler.h"
#include "zoom_sdk_manager.h"

namespace zoom_windows {

ZoomMeetingHandler::ZoomMeetingHandler(ZoomSDKManager* manager)
    : m_pManager(manager) {
}

ZoomMeetingHandler::~ZoomMeetingHandler() {
    m_pManager = nullptr;
}

void ZoomMeetingHandler::onMeetingStatusChanged(ZOOMSDK::MeetingStatus status, int iResult) {
    const char* statusStr = "UNKNOWN";
    switch (status) {
        case ZOOMSDK::MEETING_STATUS_IDLE: statusStr = "IDLE"; break;
        case ZOOMSDK::MEETING_STATUS_CONNECTING: statusStr = "CONNECTING"; break;
        case ZOOMSDK::MEETING_STATUS_WAITINGFORHOST: statusStr = "WAITING_FOR_HOST"; break;
        case ZOOMSDK::MEETING_STATUS_INMEETING: statusStr = "IN_MEETING"; break;
        case ZOOMSDK::MEETING_STATUS_DISCONNECTING: statusStr = "DISCONNECTING"; break;
        case ZOOMSDK::MEETING_STATUS_RECONNECTING: statusStr = "RECONNECTING"; break;
        case ZOOMSDK::MEETING_STATUS_FAILED: statusStr = "FAILED"; break;
        case ZOOMSDK::MEETING_STATUS_ENDED: statusStr = "ENDED"; break;
        case ZOOMSDK::MEETING_STATUS_LOCKED: statusStr = "LOCKED"; break;
        case ZOOMSDK::MEETING_STATUS_UNLOCKED: statusStr = "UNLOCKED"; break;
        case ZOOMSDK::MEETING_STATUS_IN_WAITING_ROOM: statusStr = "IN_WAITING_ROOM"; break;
        default: break;
    }
    
    OutputDebugStringA(("Meeting status changed: " + std::string(statusStr) + 
                       ", result: " + std::to_string(iResult) + "\n").c_str());
    
    if (m_pManager) {
        m_pManager->OnMeetingStatusChanged(status, iResult);
    }
}

void ZoomMeetingHandler::onMeetingStatisticsWarningNotification(ZOOMSDK::StatisticsWarningType type) {
    OutputDebugStringA(("Meeting statistics warning: " + std::to_string(static_cast<int>(type)) + "\n").c_str());
}

void ZoomMeetingHandler::onMeetingParameterNotification(const ZOOMSDK::MeetingParameter* meeting_param) {
    if (meeting_param) {
        OutputDebugStringA("Meeting parameters received\n");
    }
}

void ZoomMeetingHandler::onSuspendParticipantsActivities() {
    OutputDebugStringA("Suspend participants activities\n");
}

void ZoomMeetingHandler::onAICompanionActiveChangeNotice(bool bActive) {
    OutputDebugStringA(bActive ? "AI Companion activated\n" : "AI Companion deactivated\n");
}

void ZoomMeetingHandler::onMeetingTopicChanged(const zchar_t* sTopic) {
    if (sTopic) {
        OutputDebugStringW((L"Meeting topic changed: " + std::wstring(sTopic) + L"\n").c_str());
    }
}

void ZoomMeetingHandler::onMeetingFullToWatchLiveStream(const zchar_t* liveStreamUrl) {
    if (liveStreamUrl) {
        OutputDebugStringW((L"Meeting full, live stream URL: " + std::wstring(liveStreamUrl) + L"\n").c_str());
    }
}

void ZoomMeetingHandler::onUserNetworkStatusChanged(ZOOMSDK::MeetingComponentType type, ZOOMSDK::ConnectionQuality level, unsigned int userId, bool uplink) {
    OutputDebugStringA(("Network status changed for user " + std::to_string(userId) + ": level " + std::to_string(static_cast<int>(level)) + "\n").c_str());
}

void ZoomMeetingHandler::onParticipantListBtnClicked() {
    printf("[SDK LOG] Participant Button Clicked\n");
    OutputDebugStringA("!!! PARTICIPANT BUTTON CLICKED !!!\n");
}

void ZoomMeetingHandler::onInviteBtnClicked(bool& bHandled) {
    printf("[SDK LOG] Invite Button Clicked\n");
    OutputDebugStringA("!!! INVITE BUTTON CLICKED !!!\n");
    bHandled = true; // Handle it ourselves (do nothing) to suppress the default dialog
}

void ZoomMeetingHandler::onStartShareBtnClicked() {
    OutputDebugStringA("!!! SHARE BUTTON CLICKED !!!\n");
}

} // namespace zoom_windows
