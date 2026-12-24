// WireFormatLite::WriteMessageNoVirtualToArray<Blizzard::Telemetry::Fenway::Client::AccessibilitySettings>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_UInt32
#include "settings_game_accessibility.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  // optional bool low_vision_mode_enabled = 1;
  if (has_low_vision_mode_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(1, this->low_vision_mode_enabled(), target);
  }

  // optional uint32 color_blind_mode = 2;
  if (has_color_blind_mode()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->color_blind_mode(), target);
  }

  // optional bool subtitles_enabled = 3;
  if (has_subtitles_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(3, this->subtitles_enabled(), target);
  }

  // optional bool npc_greetings_subtitles_enabled = 4;
  if (has_npc_greetings_subtitles_enabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(4, this->npc_greetings_subtitles_enabled(), target);
  }

  // optional uint32 color_blind_strength = 5;
  if (has_color_blind_strength()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(5, this->color_blind_strength(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.AccessibilitySettings)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001406A82A0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings>(
    int field_number, const ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings::GetCachedSize(), target);
  return value.::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
