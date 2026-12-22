// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::ByteSize, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140753A50
int Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string difficulty = 1;
    if (has_difficulty()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->difficulty());
    }

    // optional uint32 max_number_of_players = 2;
    if (has_max_number_of_players()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->max_number_of_players());
    }

    // optional bool enabled_character_level_restriction = 3;
    if (has_enabled_character_level_restriction()) {
      total_size += 1 + 1;
    }

    // optional uint32 max_character_level_difference = 4;
    if (has_max_character_level_difference()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->max_character_level_difference());
    }

    // optional bool automatically_invite_players_to_party = 5;
    if (has_automatically_invite_players_to_party()) {
      total_size += 1 + 1;
    }

    // optional bool automatically_accept_party_invites = 6;
    if (has_automatically_accept_party_invites()) {
      total_size += 1 + 1;
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
