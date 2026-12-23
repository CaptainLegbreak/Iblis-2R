// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SerializeWithCachedSizesToArray, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_String
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_Bool
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_online_creation.ltcg.h"

// 0x0000000140753970
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  // optional string difficulty = 1;
  if (has_difficulty()) {
    target =
      ::google::protobuf::internal::WireFormatLite_WriteStringToArray(
        1, this->difficulty(), target);
  }

  // optional uint32 max_number_of_players = 2;
  if (has_max_number_of_players()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->max_number_of_players(), target);
  }

  // optional bool enabled_character_level_restriction = 3;
  if (has_enabled_character_level_restriction()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->enabled_character_level_restriction(), target);
  }

  // optional uint32 max_character_level_difference = 4;
  if (has_max_character_level_difference()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->max_character_level_difference(), target);
  }

  // optional bool automatically_invite_players_to_party = 5;
  if (has_automatically_invite_players_to_party()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->automatically_invite_players_to_party(), target);
  }

  // optional bool automatically_accept_party_invites = 6;
  if (has_automatically_accept_party_invites()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->automatically_accept_party_invites(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  return target;
}
