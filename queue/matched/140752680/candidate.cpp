// Blizzard::Telemetry::Fenway::Client::UISettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_ui.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140752680
void Blizzard::Telemetry::Fenway::Client::UISettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.UISettings)
  // optional bool skill_ammo_feedback_enabled = 1;
  if (has_skill_ammo_feedback_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->skill_ammo_feedback_enabled(), output);
  }

  // optional int32 controller_cursor_sensitivity = 2;
  if (has_controller_cursor_sensitivity()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(2, this->controller_cursor_sensitivity(), output);
  }

  // optional bool secondary_weapons_unique_bindings_enabled = 3;
  if (has_secondary_weapons_unique_bindings_enabled()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->secondary_weapons_unique_bindings_enabled(), output);
  }

  // optional uint32 chat_font_size = 5;
  if (has_chat_font_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->chat_font_size(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.UISettings)
}
