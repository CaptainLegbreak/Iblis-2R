// Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::MergePartialFromCodedStream, as protoc wrote it in game_player_died.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_player_died.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_player_died.ltcg.h"

// 0x000000014072FBE0
bool Blizzard::Telemetry::Fenway::Client::PlayerDied_PlayerDeathDetails::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional int64 total_gold_lost = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(
                 input, &total_gold_lost_)));
          set_has_total_gold_lost();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_experience_lost;
        break;
      }

      // optional int64 experience_lost = 2;
      case 2: {
        if (tag == 16) {
         parse_experience_lost:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(
                 input, &experience_lost_)));
          set_has_experience_lost();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_permanent;
        break;
      }

      // optional bool permanent = 3;
      case 3: {
        if (tag == 24) {
         parse_permanent:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &permanent_)));
          set_has_permanent();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.PlayerDied.PlayerDeathDetails)
  return false;
#undef DO_
}
