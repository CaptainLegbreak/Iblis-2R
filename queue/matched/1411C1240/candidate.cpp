// bgs::protocol::session::v1::SessionQueueUpdatedNotification::MergePartialFromCodedStream, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_SessionQueueUpdatedNotification_identity
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::Identity>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::Identity* value);   // 0x00000001411C22D0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411C1240
bool bgs::protocol::session::v1::SessionQueueUpdatedNotification::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.Identity identity = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_identity()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_session_id;
        break;
      }

      // optional string session_id = 2;
      case 2: {
        if (tag == 18) {
         parse_session_id:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_session_id()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->session_id(), ::google::protobuf::internal::WireFormat::PARSE, "session_id"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_position;
        break;
      }

      // optional uint32 position = 3;
      case 3: {
        if (tag == 24) {
         parse_position:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &position_)));
          set_has_position();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_avg_creation_time_ms;
        break;
      }

      // optional uint64 avg_creation_time_ms = 4;
      case 4: {
        if (tag == 32) {
         parse_avg_creation_time_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &avg_creation_time_ms_)));
          set_has_avg_creation_time_ms();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_queued_time_ms;
        break;
      }

      // optional uint64 queued_time_ms = 5;
      case 5: {
        if (tag == 40) {
         parse_queued_time_ms:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &queued_time_ms_)));
          set_has_queued_time_ms();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.session.v1.SessionQueueUpdatedNotification)
  return false;
#undef DO_
}
