// Blizzard::Telemetry::Fenway::Client::GameplaySettings::SerializeWithCachedSizesToArray, as protoc wrote it in settings_game_gameplay.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140757900
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameplaySettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  // optional bool auto_collect_gold = 1;
  if (has_auto_collect_gold()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->auto_collect_gold(), target);
  }

  // optional bool combat_feedback_text = 2;
  if (has_combat_feedback_text()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->combat_feedback_text(), target);
  }

  // optional uint32 selected_default_key_bindings = 3;
  if (has_selected_default_key_bindings()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->selected_default_key_bindings(), target);
  }

  // optional uint32 item_drop_spacing = 4;
  if (has_item_drop_spacing()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(4, this->item_drop_spacing(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameplaySettings)
  return target;
}
