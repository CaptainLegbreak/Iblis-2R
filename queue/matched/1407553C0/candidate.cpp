// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::Clear, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407553C0
void Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::Clear() {
#define OFFSET_OF_FIELD_(f) (reinterpret_cast<char*>(      \
  &reinterpret_cast<AccessibilitySettings*>(16)->f) - \
   reinterpret_cast<char*>(16))

#define ZR_(first, last) do {                              \
    size_t f = OFFSET_OF_FIELD_(first);                    \
    size_t n = OFFSET_OF_FIELD_(last) - f + sizeof(last);  \
    ::memset(&first, 0, n);                                \
  } while (0)

  if (_has_bits_[0 / 32] & 31) {
    ZR_(color_blind_mode_, color_blind_strength_);
  }

#undef OFFSET_OF_FIELD_
#undef ZR_

  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
