// Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::MergePartialFromCodedStream, as protoc wrote it in network_bgs_login_attempt.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#include "network_bgs_login_attempt.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "network_bgs_login_attempt.ltcg.h"

// 0x0000000140712880
bool Blizzard::Telemetry::Fenway::Client::BGSLoginAttempt::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 attempt_duration_ms = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &attempt_duration_ms_)));
          set_has_attempt_duration_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_time_since_last_attempt_ms;
        break;
      }

      // optional uint64 time_since_last_attempt_ms = 2;
      case 2: {
        if (tag == 16) {
         parse_time_since_last_attempt_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &time_since_last_attempt_ms_)));
          set_has_time_since_last_attempt_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_error;
        break;
      }

      // optional uint64 error = 3;
      case 3: {
        if (tag == 24) {
         parse_error:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &error_)));
          set_has_error();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_user_data;
        break;
      }

      // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 4;
      case 4: {
        if (tag == 34) {
         parse_user_data:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_user_data()));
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
  // @@protoc_insertion_point(parse_success:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:Blizzard.Telemetry.Fenway.Client.BGSLoginAttempt)
  return false;
#undef DO_
}
