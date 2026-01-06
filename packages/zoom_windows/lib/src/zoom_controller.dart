import 'dart:async';
import 'package:flutter/services.dart';
import 'zoom_models.dart';

/// Controller for Zoom SDK operations
class ZoomController {
  static const MethodChannel _channel = MethodChannel('zoom_windows');
  static const EventChannel _eventChannel = EventChannel('zoom_windows/events');

  static ZoomController? _instance;
  static ZoomController get instance => _instance ??= ZoomController._();

  ZoomController._();

  StreamSubscription<ZoomEvent>? _eventSubscription;
  final _authStatusController = StreamController<ZoomAuthResult>.broadcast();
  final _meetingStatusController =
      StreamController<ZoomMeetingStatus>.broadcast();

  bool _isInitialized = false;
  bool _isAuthenticated = false;
  ZoomMeetingStatus _currentStatus = ZoomMeetingStatus.idle;

  /// Whether the SDK is initialized
  bool get isInitialized => _isInitialized;

  /// Whether the SDK is authenticated
  bool get isAuthenticated => _isAuthenticated;

  /// Current meeting status
  ZoomMeetingStatus get currentStatus => _currentStatus;

  /// Stream of authentication status updates
  Stream<ZoomAuthResult> get authStatusStream => _authStatusController.stream;

  /// Stream of meeting status updates
  Stream<ZoomMeetingStatus> get meetingStatusStream =>
      _meetingStatusController.stream;

  /// Initialize the Zoom SDK with a JWT token
  ///
  /// You can generate a JWT token from https://jwt.io/ using your
  /// Zoom SDK credentials (SDK Key and Secret)
  Future<bool> initSDK(String jwtToken) async {
    if (_isInitialized) {
      return true;
    }

    // Start listening to events
    _startEventListening();

    try {
      final result = await _channel.invokeMethod<bool>('initSDK', {
        'jwtToken': jwtToken,
      });

      _isInitialized = result ?? false;
      return _isInitialized;
    } on PlatformException catch (e) {
      print('Failed to initialize Zoom SDK: ${e.message}');
      return false;
    }
  }

  /// Join a meeting
  Future<bool> joinMeeting({
    required int meetingNumber,
    String password = '',
    String displayName = 'Flutter User',
    String? zakToken,
  }) async {
    if (!_isInitialized || !_isAuthenticated) {
      print(
        'SDK not ready. Initialized: $_isInitialized, Authenticated: $_isAuthenticated',
      );
      return false;
    }

    try {
      final result = await _channel.invokeMethod<bool>('joinMeeting', {
        'meetingNumber': meetingNumber,
        'password': password,
        'displayName': displayName,
        if (zakToken != null) 'zakToken': zakToken,
      });

      return result ?? false;
    } on PlatformException catch (e) {
      print('Failed to join meeting: ${e.message}');
      return false;
    }
  }

  /// Start a meeting as host
  ///
  /// Requires a ZAK token from Zoom REST API
  Future<bool> startMeeting({
    required int meetingNumber,
    required String zakToken,
    String displayName = 'Host',
  }) async {
    if (!_isInitialized || !_isAuthenticated) {
      print(
        'SDK not ready. Initialized: $_isInitialized, Authenticated: $_isAuthenticated',
      );
      return false;
    }

    try {
      final result = await _channel.invokeMethod<bool>('startMeeting', {
        'meetingNumber': meetingNumber,
        'zakToken': zakToken,
        'displayName': displayName,
      });

      return result ?? false;
    } on PlatformException catch (e) {
      print('Failed to start meeting: ${e.message}');
      return false;
    }
  }

  /// Leave or end the current meeting
  Future<bool> leaveMeeting({bool endMeeting = false}) async {
    try {
      final result = await _channel.invokeMethod<bool>('leaveMeeting', {
        'endMeeting': endMeeting,
      });

      return result ?? false;
    } on PlatformException catch (e) {
      print('Failed to leave meeting: ${e.message}');
      return false;
    }
  }

  /// Get current meeting status
  Future<ZoomMeetingStatus> getMeetingStatus() async {
    try {
      final result = await _channel.invokeMethod<int>('getMeetingStatus');
      _currentStatus = ZoomMeetingStatus.fromValue(result ?? 0);
      return _currentStatus;
    } on PlatformException catch (e) {
      print('Failed to get meeting status: ${e.message}');
      return ZoomMeetingStatus.unknown;
    }
  }

  /// Get SDK version
  Future<String> getSDKVersion() async {
    try {
      final result = await _channel.invokeMethod<String>('getSDKVersion');
      return result ?? 'Unknown';
    } on PlatformException catch (e) {
      print('Failed to get SDK version: ${e.message}');
      return 'Error: ${e.message}';
    }
  }

  void _startEventListening() {
    _eventSubscription?.cancel();
    _eventSubscription = _eventChannel
        .receiveBroadcastStream()
        .map((event) => ZoomEvent.fromMap(Map<dynamic, dynamic>.from(event)))
        .listen(_handleEvent);
  }

  void _handleEvent(ZoomEvent event) {
    switch (event.type) {
      case ZoomEventType.auth:
        final authResult = event.authResult;
        _isAuthenticated = authResult.isSuccess;
        _authStatusController.add(authResult);
        break;
      case ZoomEventType.meetingStatus:
        _currentStatus = event.meetingStatus;
        _meetingStatusController.add(_currentStatus);
        break;
      case ZoomEventType.unknown:
        print('Unknown event received: ${event.data}');
        break;
    }
  }

  /// Cleanup resources
  void dispose() {
    _eventSubscription?.cancel();
    _authStatusController.close();
    _meetingStatusController.close();
    _instance = null;
  }
}
