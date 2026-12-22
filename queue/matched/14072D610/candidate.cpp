// Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::MergePartialFromCodedStream, as protoc wrote it in game_boss_killed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "game_boss_killed.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_boss_killed.ltcg.h"

// 0x000000014072D610
bool Blizzard::Telemetry::Fenway::Client::BossKilled_BossDetails::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 fight_duration_ms = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &fight_duration_ms_)));
          set_has_fight_duration_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_boss_name;
        break;
      }

      // optional string boss_name = 2;
      case 2: {
        if (tag == 18) {
         parse_boss_name:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_boss_name()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->boss_name(), ::google::protobuf::internal::WireFormat::PARSE, "boss_name"));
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.BossKilled.BossDetails)
  return false;
#undef DO_
}
