import 'package:plugin_platform_interface/plugin_platform_interface.dart';

import 'zoom_windows_method_channel.dart';

abstract class ZoomWindowsPlatform extends PlatformInterface {
  /// Constructs a ZoomWindowsPlatform.
  ZoomWindowsPlatform() : super(token: _token);

  static final Object _token = Object();

  static ZoomWindowsPlatform _instance = MethodChannelZoomWindows();

  /// The default instance of [ZoomWindowsPlatform] to use.
  ///
  /// Defaults to [MethodChannelZoomWindows].
  static ZoomWindowsPlatform get instance => _instance;

  /// Platform-specific implementations should set this with their own
  /// platform-specific class that extends [ZoomWindowsPlatform] when
  /// they register themselves.
  static set instance(ZoomWindowsPlatform instance) {
    PlatformInterface.verifyToken(instance, _token);
    _instance = instance;
  }

  Future<String?> getPlatformVersion() {
    throw UnimplementedError('platformVersion() has not been implemented.');
  }
}
