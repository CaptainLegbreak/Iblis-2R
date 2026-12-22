// Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::MergePartialFromCodedStream, as protoc wrote it in client_game_closed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "client_game_closed.ltcg.h"

// 0x00000001407148D0
bool Blizzard::Telemetry::Fenway::Client::GameClientClosed_ClosingContext::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 closed_at = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &closed_at_)));
          set_has_closed_at();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_duration_open_ms;
        break;
      }

      // optional uint64 duration_open_ms = 2;
      case 2: {
        if (tag == 16) {
         parse_duration_open_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &duration_open_ms_)));
          set_has_duration_open_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_location_closed_from;
        break;
      }

      // optional string location_closed_from = 3;
      case 3: {
        if (tag == 26) {
         parse_location_closed_from:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_location_closed_from()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->location_closed_from(), ::google::protobuf::internal::WireFormat::PARSE, "location_closed_from"));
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.GameClientClosed.ClosingContext)
  return false;
#undef DO_
}
