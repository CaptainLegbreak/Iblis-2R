// Blizzard::Telemetry::Fenway::Client::UISettings::ByteSize, as protoc wrote it in settings_game_ui.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140752840
int Blizzard::Telemetry::Fenway::Client::UISettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool skill_ammo_feedback_enabled = 1;
    if (has_skill_ammo_feedback_enabled()) {
      total_size += 1 + 1;
    }

    // optional int32 controller_cursor_sensitivity = 2;
    if (has_controller_cursor_sensitivity()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->controller_cursor_sensitivity());
    }

    // optional bool secondary_weapons_unique_bindings_enabled = 3;
    if (has_secondary_weapons_unique_bindings_enabled()) {
      total_size += 1 + 1;
    }

    // optional uint32 chat_font_size = 5;
    if (has_chat_font_size()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->chat_font_size());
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
