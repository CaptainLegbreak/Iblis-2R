// Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::MergePartialFromCodedStream, as protoc wrote it in frontend_lobby_activity_changed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "frontend_lobby_activity_changed.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "frontend_lobby_activity_changed.ltcg.h"

// 0x0000000140D73DC0
bool Blizzard::Telemetry::Fenway::Client::LobbyActivityChanged::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_user_data()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_duration_spent_ms;
        break;
      }

      // optional uint64 duration_spent_ms = 2;
      case 2: {
        if (tag == 16) {
         parse_duration_spent_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &duration_spent_ms_)));
          set_has_duration_spent_ms();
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.LobbyActivityChanged)
  return false;
#undef DO_
}
