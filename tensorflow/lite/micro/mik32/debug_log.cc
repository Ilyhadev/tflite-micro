/* MIK32 bare-metal: avoid vfprintf(stderr) from the default debug_log.cc.
 * Optional UART output via strong symbol Mik32DebugLogWrite() from the firmware.
 */
#include "tensorflow/lite/micro/debug_log.h"

#ifndef TF_LITE_STRIP_ERROR_STRINGS
#include <cstdarg>
#include <cstddef>

#include "printf/printf.h"

extern "C" __attribute__((weak)) void Mik32DebugLogWrite(const char* s) {
  (void)s;
}

extern "C" void DebugLog(const char* format, va_list args) {
  constexpr int kMaxLogLen = 256;
  char log_buffer[kMaxLogLen];
  vsnprintf_(log_buffer, kMaxLogLen, format, args);
  Mik32DebugLogWrite(log_buffer);
}

extern "C" int DebugVsnprintf(char* buffer, size_t buf_size, const char* format,
                              va_list vlist) {
  return vsnprintf_(buffer, buf_size, format, vlist);
}
#else
#include <cstdarg>
#include <cstddef>

extern "C" void DebugLog(const char* format, va_list args) {
  (void)format;
  (void)args;
}

extern "C" int DebugVsnprintf(char* buffer, size_t buf_size, const char* format,
                              va_list vlist) {
  (void)buffer;
  (void)buf_size;
  (void)format;
  (void)vlist;
  return 0;
}
#endif
