// import 'package:flutter_test/flutter_test.dart';
// import 'package:zoom_windows/zoom_windows.dart';
// import 'package:zoom_windows/zoom_windows_platform_interface.dart';
// import 'package:zoom_windows/zoom_windows_method_channel.dart';
// import 'package:plugin_platform_interface/plugin_platform_interface.dart';

// class MockZoomWindowsPlatform
//     with MockPlatformInterfaceMixin
//     implements ZoomWindowsPlatform {

//   @override
//   Future<String?> getPlatformVersion() => Future.value('42');
// }

// void main() {
//   final ZoomWindowsPlatform initialPlatform = ZoomWindowsPlatform.instance;

//   test('$MethodChannelZoomWindows is the default instance', () {
//     expect(initialPlatform, isInstanceOf<MethodChannelZoomWindows>());
//   });

//   test('getPlatformVersion', () async {
//     ZoomWindows zoomWindowsPlugin = ZoomWindows();
//     MockZoomWindowsPlatform fakePlatform = MockZoomWindowsPlatform();
//     ZoomWindowsPlatform.instance = fakePlatform;

//     expect(await zoomWindowsPlugin.getPlatformVersion(), '42');
//   });
// }
