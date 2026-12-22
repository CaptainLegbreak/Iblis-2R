// Blizzard::Telemetry::Fenway::Client::GameplaySettings::ByteSize, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407579B0
int Blizzard::Telemetry::Fenway::Client::GameplaySettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional bool auto_collect_gold = 1;
    if (has_auto_collect_gold()) {
      total_size += 1 + 1;
    }

    // optional bool combat_feedback_text = 2;
    if (has_combat_feedback_text()) {
      total_size += 1 + 1;
    }

    // optional uint32 selected_default_key_bindings = 3;
    if (has_selected_default_key_bindings()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->selected_default_key_bindings());
    }

    // optional uint32 item_drop_spacing = 4;
    if (has_item_drop_spacing()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->item_drop_spacing());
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
