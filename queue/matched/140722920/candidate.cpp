// Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::MergePartialFromCodedStream, as protoc wrote it in game_quest_update.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "game_quest_update.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "game_quest_update.ltcg.h"

// 0x0000000140722920
bool Blizzard::Telemetry::Fenway::Client::QuestUpdate_QuestProgressDetails::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 quest_id = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &quest_id_)));
          set_has_quest_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_quest_title_id;
        break;
      }

      // optional uint32 quest_title_id = 2;
      case 2: {
        if (tag == 16) {
         parse_quest_title_id:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &quest_title_id_)));
          set_has_quest_title_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_quest_step;
        break;
      }

      // optional uint32 quest_step = 3;
      case 3: {
        if (tag == 24) {
         parse_quest_step:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &quest_step_)));
          set_has_quest_step();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_quest_step_description_id;
        break;
      }

      // optional uint32 quest_step_description_id = 4;
      case 4: {
        if (tag == 32) {
         parse_quest_step_description_id:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &quest_step_description_id_)));
          set_has_quest_step_description_id();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_quest_duration_ms;
        break;
      }

      // optional uint64 quest_duration_ms = 5;
      case 5: {
        if (tag == 40) {
         parse_quest_duration_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &quest_duration_ms_)));
          set_has_quest_duration_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_complete;
        break;
      }

      // optional bool complete = 6;
      case 6: {
        if (tag == 48) {
         parse_complete:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &complete_)));
          set_has_complete();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.QuestUpdate.QuestProgressDetails)
  return false;
#undef DO_
}
