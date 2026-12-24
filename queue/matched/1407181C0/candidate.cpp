// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::GameplaySettings>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#include "settings_game_gameplay.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameplaySettings::SerializeWithCachedSizesToArray(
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

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001407181C0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameplaySettings>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::GameplaySettings& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::GameplaySettings::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::GameplaySettings
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
