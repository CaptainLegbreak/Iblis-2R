// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140753830
void Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  // optional string difficulty = 1;
  if (has_difficulty()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->difficulty(), output);
  }

  // optional uint32 max_number_of_players = 2;
  if (has_max_number_of_players()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->max_number_of_players(), output);
  }

  // optional bool enabled_character_level_restriction = 3;
  if (has_enabled_character_level_restriction()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->enabled_character_level_restriction(), output);
  }

  // optional uint32 max_character_level_difference = 4;
  if (has_max_character_level_difference()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->max_character_level_difference(), output);
  }

  // optional bool automatically_invite_players_to_party = 5;
  if (has_automatically_invite_players_to_party()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->automatically_invite_players_to_party(), output);
  }

  // optional bool automatically_accept_party_invites = 6;
  if (has_automatically_accept_party_invites()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->automatically_accept_party_invites(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
}
