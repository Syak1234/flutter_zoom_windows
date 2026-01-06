import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';

import 'zoom_windows_platform_interface.dart';

/// An implementation of [ZoomWindowsPlatform] that uses method channels.
class MethodChannelZoomWindows extends ZoomWindowsPlatform {
  /// The method channel used to interact with the native platform.
  @visibleForTesting
  final methodChannel = const MethodChannel('zoom_windows');

  @override
  Future<String?> getPlatformVersion() async {
    final version = await methodChannel.invokeMethod<String>('getPlatformVersion');
    return version;
  }
}
