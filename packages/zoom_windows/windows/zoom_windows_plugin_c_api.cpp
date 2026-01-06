#include "include/zoom_windows/zoom_windows_plugin_c_api.h"

#include <flutter/plugin_registrar_windows.h>

#include "zoom_windows_plugin.h"

void ZoomWindowsPluginCApiRegisterWithRegistrar(
    FlutterDesktopPluginRegistrarRef registrar) {
  zoom_windows::ZoomWindowsPlugin::RegisterWithRegistrar(
      flutter::PluginRegistrarManager::GetInstance()
          ->GetRegistrar<flutter::PluginRegistrarWindows>(registrar));
}
