/// Zoom SDK Meeting Status
enum ZoomMeetingStatus {
  idle(0),
  connecting(1),
  waitingForHost(2),
  inMeeting(3),
  disconnecting(4),
  reconnecting(5),
  failed(6),
  ended(7),
  unknown(8),
  locked(9),
  unlocked(10),
  inWaitingRoom(11),
  webinarPromote(12),
  webinarDepromote(13),
  joinBreakoutRoom(14),
  leaveBreakoutRoom(15);

  final int value;
  const ZoomMeetingStatus(this.value);

  static ZoomMeetingStatus fromValue(int value) {
    return ZoomMeetingStatus.values.firstWhere(
      (status) => status.value == value,
      orElse: () => ZoomMeetingStatus.unknown,
    );
  }

  String get displayName {
    switch (this) {
      case ZoomMeetingStatus.idle:
        return 'Idle';
      case ZoomMeetingStatus.connecting:
        return 'Connecting...';
      case ZoomMeetingStatus.waitingForHost:
        return 'Waiting for Host';
      case ZoomMeetingStatus.inMeeting:
        return 'In Meeting';
      case ZoomMeetingStatus.disconnecting:
        return 'Disconnecting...';
      case ZoomMeetingStatus.reconnecting:
        return 'Reconnecting...';
      case ZoomMeetingStatus.failed:
        return 'Failed';
      case ZoomMeetingStatus.ended:
        return 'Meeting Ended';
      case ZoomMeetingStatus.locked:
        return 'Meeting Locked';
      case ZoomMeetingStatus.unlocked:
        return 'Meeting Unlocked';
      case ZoomMeetingStatus.inWaitingRoom:
        return 'In Waiting Room';
      case ZoomMeetingStatus.webinarPromote:
        return 'Webinar Promote';
      case ZoomMeetingStatus.webinarDepromote:
        return 'Webinar Depromote';
      case ZoomMeetingStatus.joinBreakoutRoom:
        return 'Join Breakout Room';
      case ZoomMeetingStatus.leaveBreakoutRoom:
        return 'Leave Breakout Room';
      case ZoomMeetingStatus.unknown:
        return 'Unknown';
    }
  }
}

/// Zoom SDK Authentication Result
enum ZoomAuthResult {
  success(0),
  keyOrSecretEmpty(1),
  keyOrSecretWrong(2),
  accountNotSupport(3),
  accountNotEnabledSdk(4),
  unknown(5),
  serviceBusy(6),
  none(7),
  overtime(8),
  networkIssue(9),
  clientIncompatible(10),
  jwtTokenWrong(11),
  limitExceeded(12);

  final int value;
  const ZoomAuthResult(this.value);

  static ZoomAuthResult fromValue(int value) {
    return ZoomAuthResult.values.firstWhere(
      (result) => result.value == value,
      orElse: () => ZoomAuthResult.unknown,
    );
  }

  bool get isSuccess => this == ZoomAuthResult.success;

  String get message {
    switch (this) {
      case ZoomAuthResult.success:
        return 'Authentication successful';
      case ZoomAuthResult.keyOrSecretEmpty:
        return 'JWT token is empty';
      case ZoomAuthResult.keyOrSecretWrong:
        return 'JWT token is wrong';
      case ZoomAuthResult.accountNotSupport:
        return 'Account not supported';
      case ZoomAuthResult.accountNotEnabledSdk:
        return 'Account not enabled for SDK';
      case ZoomAuthResult.jwtTokenWrong:
        return 'JWT token is invalid';
      case ZoomAuthResult.limitExceeded:
        return 'Rate limit exceeded';
      case ZoomAuthResult.networkIssue:
        return 'Network issue';
      case ZoomAuthResult.overtime:
        return 'Request timed out';
      case ZoomAuthResult.serviceBusy:
        return 'Service is busy';
      case ZoomAuthResult.clientIncompatible:
        return 'Client version incompatible';
      default:
        return 'Unknown authentication error';
    }
  }
}

/// Meeting configuration for joining or starting a meeting
class ZoomMeetingConfig {
  final int meetingNumber;
  final String password;
  final String displayName;
  final String? zakToken;
  final bool videoOff;
  final bool audioOff;

  const ZoomMeetingConfig({
    required this.meetingNumber,
    this.password = '',
    this.displayName = 'Flutter User',
    this.zakToken,
    this.videoOff = false,
    this.audioOff = false,
  });

  Map<String, dynamic> toMap() {
    return {
      'meetingNumber': meetingNumber,
      'password': password,
      'displayName': displayName,
      if (zakToken != null) 'zakToken': zakToken,
      'videoOff': videoOff,
      'audioOff': audioOff,
    };
  }
}

/// Zoom SDK event types
enum ZoomEventType {
  auth,
  meetingStatus,
  unknown;

  static ZoomEventType fromString(String type) {
    switch (type) {
      case 'auth':
        return ZoomEventType.auth;
      case 'meeting_status':
        return ZoomEventType.meetingStatus;
      default:
        return ZoomEventType.unknown;
    }
  }
}

/// Zoom SDK event data
class ZoomEvent {
  final ZoomEventType type;
  final Map<String, dynamic> data;

  const ZoomEvent({required this.type, required this.data});

  factory ZoomEvent.fromMap(Map<dynamic, dynamic> map) {
    final typeStr = map['type'] as String? ?? 'unknown';
    return ZoomEvent(
      type: ZoomEventType.fromString(typeStr),
      data: Map<String, dynamic>.from(map),
    );
  }

  // Auth event helpers
  ZoomAuthResult get authResult =>
      ZoomAuthResult.fromValue(data['result'] as int? ?? 5);
  String get authMessage => data['message'] as String? ?? '';

  // Meeting status event helpers
  ZoomMeetingStatus get meetingStatus =>
      ZoomMeetingStatus.fromValue(data['status'] as int? ?? 8);
  int get meetingReason => data['reason'] as int? ?? 0;
}
