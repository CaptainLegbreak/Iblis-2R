// Blizzard::Telemetry::Fenway::Client::GameplaySettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140757810
void Blizzard::Telemetry::Fenway::Client::GameplaySettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  // optional bool auto_collect_gold = 1;
  if (has_auto_collect_gold()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->auto_collect_gold(), output);
  }

  // optional bool combat_feedback_text = 2;
  if (has_combat_feedback_text()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->combat_feedback_text(), output);
  }

  // optional uint32 selected_default_key_bindings = 3;
  if (has_selected_default_key_bindings()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->selected_default_key_bindings(), output);
  }

  // optional uint32 item_drop_spacing = 4;
  if (has_item_drop_spacing()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->item_drop_spacing(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
}
