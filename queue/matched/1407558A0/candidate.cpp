// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::ByteSize, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407558A0
int Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool low_vision_mode_enabled = 1;
    if (has_low_vision_mode_enabled()) {
      total_size += 1 + 1;
    }

    // optional uint32 color_blind_mode = 2;
    if (has_color_blind_mode()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->color_blind_mode());
    }

    // optional bool subtitles_enabled = 3;
    if (has_subtitles_enabled()) {
      total_size += 1 + 1;
    }

    // optional bool npc_greetings_subtitles_enabled = 4;
    if (has_npc_greetings_subtitles_enabled()) {
      total_size += 1 + 1;
    }

    // optional uint32 color_blind_strength = 5;
    if (has_color_blind_strength()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->color_blind_strength());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
