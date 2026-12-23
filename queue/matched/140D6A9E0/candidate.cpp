// Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::SerializeWithCachedSizesToArray, as protoc wrote it in game_player_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_player_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::StatEntry>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::StatEntry& value, uint8* target);   // 0x0000000140724E40
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::InventoryState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::InventoryState& value, uint8* target);   // 0x0000000140724F20
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::SkillState>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::SkillState& value, uint8* target);   // 0x0000000140725090
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CharacterDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CharacterDetails& value, uint8* target);   // 0x00000001407251B0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameContext>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameContext& value, uint8* target);   // 0x00000001407252D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// game_player_activity_changed.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged_SegmentDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.SegmentDetails)
  // optional uint64 duration_ms = 1;
  if (has_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->duration_ms(), target);
  }

  // optional bool idle = 2;
  if (has_idle()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->idle(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.SegmentDetails)
  return target;
}

// 0x0000000140D6A9E0
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::PlayerActivityChanged::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged.SegmentDetails segment_details = 2;
  if (has_segment_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->segment_details(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 3;
  for (int i = 0; i < this->stats_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->stats(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 4;
  if (has_inventory_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->inventory_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 5;
  if (has_skill_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->skill_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 6;
  if (has_character_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->character_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 7;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        7, this->game_context(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.PlayerActivityChanged)
  return target;
}
