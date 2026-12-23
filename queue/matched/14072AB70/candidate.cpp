// Blizzard::Telemetry::Fenway::Client::GameEnded::SerializeWithCachedSizesToArray, as protoc wrote it in game_ended.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "game_ended.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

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
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// game_ended.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameEnded_GameSessionDetails::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameEnded.GameSessionDetails)
  // optional uint64 session_duration_ms = 1;
  if (has_session_duration_ms()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->session_duration_ms(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameEnded.GameSessionDetails)
  return target;
}

// 0x000000014072AB70
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameEnded::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameEnded)
  // optional .Blizzard.Telemetry.Fenway.Client.GameEnded.GameSessionDetails game_session_details = 1;
  if (has_game_session_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->game_session_details(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 2;
  for (int i = 0; i < this->stats_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->stats(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.InventoryState inventory_state = 3;
  if (has_inventory_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->inventory_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 4;
  if (has_skill_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->skill_state(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 5;
  if (has_character_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->character_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 6;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->game_context(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 7;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        7, this->user_data(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameEnded)
  return target;
}
