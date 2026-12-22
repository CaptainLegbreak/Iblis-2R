// Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_accessibility.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407556B0
void Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  // optional bool low_vision_mode_enabled = 1;
  if (has_low_vision_mode_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->low_vision_mode_enabled(), output);
  }

  // optional uint32 color_blind_mode = 2;
  if (has_color_blind_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->color_blind_mode(), output);
  }

  // optional bool subtitles_enabled = 3;
  if (has_subtitles_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->subtitles_enabled(), output);
  }

  // optional bool npc_greetings_subtitles_enabled = 4;
  if (has_npc_greetings_subtitles_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->npc_greetings_subtitles_enabled(), output);
  }

  // optional uint32 color_blind_strength = 5;
  if (has_color_blind_strength()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->color_blind_strength(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
}
