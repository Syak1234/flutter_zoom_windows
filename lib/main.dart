import 'package:dart_jsonwebtoken/dart_jsonwebtoken.dart';
import 'package:flutter/material.dart';
import 'package:zoom_windows/zoom_windows.dart';
import 'package:http/http.dart' as http;
import 'dart:convert';

void main() {
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Flutter Zoom SDK Demo',
      debugShowCheckedModeBanner: false,
      theme: ThemeData(
        colorScheme: ColorScheme.fromSeed(
          seedColor: const Color(0xFF2D8CFF),
          brightness: Brightness.light,
        ),
        useMaterial3: true,
        inputDecorationTheme: InputDecorationTheme(
          filled: true,
          fillColor: Colors.grey.shade100,
          border: OutlineInputBorder(
            borderRadius: BorderRadius.circular(12),
            borderSide: BorderSide.none,
          ),
          enabledBorder: OutlineInputBorder(
            borderRadius: BorderRadius.circular(12),
            borderSide: BorderSide.none,
          ),
          focusedBorder: OutlineInputBorder(
            borderRadius: BorderRadius.circular(12),
            borderSide: const BorderSide(color: Color(0xFF2D8CFF), width: 2),
          ),
          contentPadding: const EdgeInsets.symmetric(
            horizontal: 16,
            vertical: 14,
          ),
        ),
        elevatedButtonTheme: ElevatedButtonThemeData(
          style: ElevatedButton.styleFrom(
            padding: const EdgeInsets.symmetric(horizontal: 24, vertical: 14),
            shape: RoundedRectangleBorder(
              borderRadius: BorderRadius.circular(12),
            ),
          ),
        ),
      ),
      home: const ZoomDemoPage(),
    );
  }
}

class ZoomDemoPage extends StatefulWidget {
  const ZoomDemoPage({super.key});

  @override
  State<ZoomDemoPage> createState() => _ZoomDemoPageState();
}

class _ZoomDemoPageState extends State<ZoomDemoPage> {
  final _zoomController = ZoomController.instance;
  final _clientKeyController = TextEditingController(
    text: 'Put yout client key here',
  );
  final _clientSecretController = TextEditingController(
    text: 'Put yout client secret here',
  );
  final _jwtTokenController = TextEditingController(); // For manual token input
  bool _useManualToken = false;
  bool _isLoading = false;
  String _statusMessage = 'Ready to Join';

  // Mock meeting data - in a real app, these would come from your API
  final int _targetMeetingNumber = 0; //Put your meeting number here;
  final String _targetPassword = "Put your meeting password here";
  final String _targetDisplayName = "Flutter User";

  // API Configuration
  // static const String _baseUrl = 'apipro20240709.dthlms.com';
  // static const String _apiEndpoint = '/api/AnonymousDataGet/ExecuteJson/SpTVSAppApi/99';
  // static const String _apiToken = 'YOUR_HEADER_TOKEN';

  @override
  void initState() {
    super.initState();
    _setupListeners();
  }

  void _setupListeners() {
    _zoomController.authStatusStream.listen((authResult) {
      debugPrint('Auth Status: ${authResult.message}');
      if (authResult.isSuccess) {
        setState(() => _statusMessage = 'Authenticated. Joining meeting...');
        _joinMeeting();
      } else {
        setState(() {
          _isLoading = false;
          _statusMessage = 'Auth Failed: ${authResult.message}';
        });
      }
    });

    _zoomController.meetingStatusStream.listen((status) {
      debugPrint('Meeting Status: ${status.displayName}');
      setState(() {
        _statusMessage = 'Meeting: ${status.displayName}';
        if (status == ZoomMeetingStatus.inMeeting) {
          _isLoading = false;
        }
      });
    });
  }

  Future<void> _handleJoinFlow() async {
    setState(() {
      _isLoading = true;
      _statusMessage = 'Fetching token...';
    });

    try {
      String token;

      if (_useManualToken) {
        token = _jwtTokenController.text.trim();
        if (token.isEmpty) throw Exception('Please enter a JWT Token');
      } else {
        final key = _clientKeyController.text.trim();
        final secret = _clientSecretController.text.trim();

        if (key.isEmpty || secret.isEmpty) {
          throw Exception('Please enter Client Key and Secret');
        }

        debugPrint('System Time: ${DateTime.now()}');

        // Use the utility from the package to generate the token
        token = ZoomJWTUtil.generateJWT(key, secret);
        debugPrint('Generated JWT Token: $token');
      }

      // Decode for debugging visuals (optional, but good for verification)
      try {
        final jwt = JWT.decode(token);
        debugPrint('JWT Payload: ${jwt.payload}');
        final exp = DateTime.fromMillisecondsSinceEpoch(
          jwt.payload['exp'] * 1000,
        );
        debugPrint('Token Expiry: $exp');
      } catch (e) {
        debugPrint('Error decoding locally: $e');
      }

      setState(() => _statusMessage = 'Initializing SDK...');
      final success = await _zoomController.initSDK(token);

      if (!success) {
        setState(() {
          _isLoading = false;
          _statusMessage = 'Failed to initialize SDK';
        });
      }
    } catch (e) {
      setState(() {
        _isLoading = false;
        _statusMessage = 'Error: ${e.toString()}';
      });
      // Fallback for demo purposes if API fails or is not configured
      debugPrint('API failed, falling back to local generation for testing');
      // _fallbackLocalGeneration();
    }
  }

  Future<void> _joinMeeting() async {
    final success = await _zoomController.joinMeeting(
      meetingNumber: _targetMeetingNumber,
      password: _targetPassword,
      displayName: _targetDisplayName,
    );

    if (!success) {
      setState(() {
        _isLoading = false;
        _statusMessage = 'Failed to join meeting';
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: Container(
        decoration: BoxDecoration(
          gradient: LinearGradient(
            begin: Alignment.topLeft,
            end: Alignment.bottomRight,
            colors: [
              Theme.of(context).colorScheme.primaryContainer,
              Theme.of(context).colorScheme.surface,
            ],
          ),
        ),
        child: Center(
          child: ConstrainedBox(
            constraints: const BoxConstraints(maxWidth: 400),
            child: Card(
              elevation: 8,
              shadowColor: Colors.black26,
              shape: RoundedRectangleBorder(
                borderRadius: BorderRadius.circular(24),
              ),
              child: Padding(
                padding: const EdgeInsets.all(40.0),
                child: Column(
                  mainAxisSize: MainAxisSize.min,
                  children: [
                    Container(
                      padding: const EdgeInsets.all(16),
                      decoration: BoxDecoration(
                        color: Theme.of(
                          context,
                        ).colorScheme.primary.withOpacity(0.1),
                        // shape: BoxCircle.circle,
                      ),
                      child: Icon(
                        Icons.video_camera_front,
                        size: 64,
                        color: Theme.of(context).colorScheme.primary,
                      ),
                    ),
                    const SizedBox(height: 32),
                    Text(
                      'Zoom Integration',
                      style: Theme.of(context).textTheme.headlineMedium
                          ?.copyWith(
                            fontWeight: FontWeight.bold,
                            color: Theme.of(context).colorScheme.primary,
                          ),
                    ),
                    const SizedBox(height: 16),
                    // Toggle for Manual Token
                    Row(
                      mainAxisAlignment: MainAxisAlignment.end,
                      children: [
                        const Text('Manual Token'),
                        Switch(
                          value: _useManualToken,
                          onChanged: (val) =>
                              setState(() => _useManualToken = val),
                        ),
                      ],
                    ),
                    if (_useManualToken)
                      TextField(
                        controller: _jwtTokenController,
                        maxLines: 3,
                        decoration: const InputDecoration(
                          labelText: 'Paste JWT Token',
                          hintText: 'Paste token from jwt.io',
                          prefixIcon: Icon(Icons.password),
                        ),
                      )
                    else ...[
                      TextField(
                        controller: _clientKeyController,
                        decoration: const InputDecoration(
                          labelText: 'Client Key (SDK Key)',
                          hintText: 'Enter your Zoom Client Key',
                          prefixIcon: Icon(Icons.key),
                        ),
                      ),
                      const SizedBox(height: 12),
                      TextField(
                        controller: _clientSecretController,
                        obscureText: true,
                        decoration: const InputDecoration(
                          labelText: 'Client Secret',
                          hintText: 'Enter your Zoom Client Secret',
                          prefixIcon: Icon(Icons.lock),
                        ),
                      ),
                    ],
                    const SizedBox(height: 24),
                    const SizedBox(height: 8),
                    Text(
                      _statusMessage,
                      textAlign: TextAlign.center,
                      style: Theme.of(context).textTheme.bodyMedium?.copyWith(
                        color: Colors.grey.shade600,
                      ),
                    ),
                    const SizedBox(height: 48),
                    SizedBox(
                      width: double.infinity,
                      height: 56,
                      child: ElevatedButton(
                        onPressed: _isLoading ? null : _handleJoinFlow,
                        style: ElevatedButton.styleFrom(
                          backgroundColor: Theme.of(
                            context,
                          ).colorScheme.primary,
                          foregroundColor: Colors.white,
                          elevation: 0,
                          shape: RoundedRectangleBorder(
                            borderRadius: BorderRadius.circular(16),
                          ),
                        ),
                        child: _isLoading
                            ? const SizedBox(
                                height: 24,
                                width: 24,
                                child: CircularProgressIndicator(
                                  color: Colors.white,
                                  strokeWidth: 3,
                                ),
                              )
                            : const Row(
                                mainAxisAlignment: MainAxisAlignment.center,
                                children: [
                                  Icon(Icons.login_rounded),
                                  SizedBox(width: 12),
                                  Text(
                                    'Join Meeting',
                                    style: TextStyle(
                                      fontSize: 18,
                                      fontWeight: FontWeight.bold,
                                      letterSpacing: 0.5,
                                    ),
                                  ),
                                ],
                              ),
                      ),
                    ),
                  ],
                ),
              ),
            ),
          ),
        ),
      ),
    );
  }
}
