// Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::MergePartialFromCodedStream, as protoc wrote it in settings_game_online_creation.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_online_creation.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "settings_game_online_creation.ltcg.h"

// 0x00000001407534C0
bool Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string difficulty = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_difficulty()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->difficulty(), ::google::protobuf::internal::WireFormat::PARSE, "difficulty"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_max_number_of_players;
        break;
      }

      // optional uint32 max_number_of_players = 2;
      case 2: {
        if (tag == 16) {
         parse_max_number_of_players:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &max_number_of_players_)));
          set_has_max_number_of_players();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_enabled_character_level_restriction;
        break;
      }

      // optional bool enabled_character_level_restriction = 3;
      case 3: {
        if (tag == 24) {
         parse_enabled_character_level_restriction:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &enabled_character_level_restriction_)));
          set_has_enabled_character_level_restriction();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_max_character_level_difference;
        break;
      }

      // optional uint32 max_character_level_difference = 4;
      case 4: {
        if (tag == 32) {
         parse_max_character_level_difference:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &max_character_level_difference_)));
          set_has_max_character_level_difference();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_automatically_invite_players_to_party;
        break;
      }

      // optional bool automatically_invite_players_to_party = 5;
      case 5: {
        if (tag == 40) {
         parse_automatically_invite_players_to_party:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &automatically_invite_players_to_party_)));
          set_has_automatically_invite_players_to_party();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_automatically_accept_party_invites;
        break;
      }

      // optional bool automatically_accept_party_invites = 6;
      case 6: {
        if (tag == 48) {
         parse_automatically_accept_party_invites:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &automatically_accept_party_invites_)));
          set_has_automatically_accept_party_invites();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings)
  return false;
#undef DO_
}
