import 'package:dart_jsonwebtoken/dart_jsonwebtoken.dart';

class ZoomJWTUtil {
  /// Generate a Zoom SDK JWT token
  ///
  /// [sdkKey] is your Client ID
  /// [sdkSecret] is your Client Secret
  static String generateJWT(String sdkKey, String sdkSecret) {
    // Subtract 60 seconds to account for clock skew
    final iat = (DateTime.now().millisecondsSinceEpoch ~/ 1000) - 60;
    // Token expires in 2 hours (min is 30 mins)
    final exp = iat + 60 * 60 * 2;

    final jwt = JWT(
      {'appKey': sdkKey, 'iat': iat, 'exp': exp, 'tokenExp': exp},
      header: {'alg': 'HS256', 'typ': 'JWT'},
    );

    // Sign the token with the secret
    final token = jwt.sign(SecretKey(sdkSecret));
    return token;
  }
}
