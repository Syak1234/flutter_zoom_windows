#include <flutter/method_call.h>
#include <flutter/method_result_functions.h>
#include <flutter/standard_method_codec.h>
#include <gtest/gtest.h>
#include <windows.h>

#include <memory>
#include <string>
#include <variant>

#include "zoom_windows_plugin.h"

namespace zoom_windows {
namespace test {

namespace {

using flutter::EncodableMap;
using flutter::EncodableValue;
using flutter::MethodCall;
using flutter::MethodResultFunctions;

}  // namespace

/*
TEST(ZoomWindowsPlugin, GetPlatformVersion) {
  // ZoomWindowsPlugin plugin; // Requires registrar now
  // std::string result_string;
  // plugin.HandleMethodCall(
  //     MethodCall("getPlatformVersion", std::make_unique<EncodableValue>()),
  //     std::make_unique<MethodResultFunctions<>>(
  //         [&result_string](const EncodableValue* result) {
  //           result_string = std::get<std::string>(*result);
  //         },
  //         nullptr, nullptr));
  // EXPECT_TRUE(result_string.rfind("Windows ", 0) == 0);
}
*/

}  // namespace test
}  // namespace zoom_windows
