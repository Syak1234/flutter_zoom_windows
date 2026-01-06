#ifndef ZOOM_SDK_INCLUDE_H_
#define ZOOM_SDK_INCLUDE_H_

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <stdint.h>
#include <tchar.h>

// Zoom SDK headers
#include "zoom_sdk.h"
#include "zoom_sdk_def.h"
#include "auth_service_interface.h"
#include "meeting_service_interface.h"
#include "setting_service_interface.h"
#include "meeting_service_components/meeting_audio_interface.h"
#include "meeting_service_components/meeting_video_interface.h"
#include "meeting_service_components/meeting_recording_interface.h"
#include "meeting_service_components/meeting_sharing_interface.h"
#include "meeting_service_components/meeting_participants_ctrl_interface.h"
#include "meeting_service_components/meeting_configuration_interface.h"
#include "meeting_service_components/meeting_ui_ctrl_interface.h"
#include "meeting_service_components/meeting_ai_companion_interface.h"
#include "zoom_sdk_ext.h"
#include "customized_resource_helper_interface.h"
#include "customized_ui/zoom_customized_ui.h"
#include "customized_ui/customized_ui_mgr.h"
#include "customized_ui/customized_video_container.h"


#endif // ZOOM_SDK_INCLUDE_H_
