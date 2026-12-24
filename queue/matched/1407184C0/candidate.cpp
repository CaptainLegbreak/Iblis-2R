// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::UISettings>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#include "settings_game_ui.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::UISettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.UISettings)
  // optional bool skill_ammo_feedback_enabled = 1;
  if (has_skill_ammo_feedback_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->skill_ammo_feedback_enabled(), target);
  }

  // optional int32 controller_cursor_sensitivity = 2;
  if (has_controller_cursor_sensitivity()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(2, this->controller_cursor_sensitivity(), target);
  }

  // optional bool secondary_weapons_unique_bindings_enabled = 3;
  if (has_secondary_weapons_unique_bindings_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->secondary_weapons_unique_bindings_enabled(), target);
  }

  // optional uint32 chat_font_size = 5;
  if (has_chat_font_size()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->chat_font_size(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.UISettings)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001407184C0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UISettings>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::UISettings& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::UISettings::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::UISettings
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
