// bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::MergePartialFromCodedStream, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "google/protobuf/repeated_field.h"
// kept out of line by link-time code generation
namespace bgs { namespace protocol { namespace session { namespace v1 { class SessionState; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::session::v1::SessionState* RepeatedPtrField< ::bgs::protocol::session::v1::SessionState>::Add();   // 0x00000001411C29C0
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90
template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::session::v1::SessionState>(io::CodedInputStream* input_arg, ::bgs::protocol::session::v1::SessionState* value);   // 0x00000001411C26B0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411BAE60
bool bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional .bgs.protocol.account.v1.GameAccountHandle benefactor_handle = 1 [deprecated = true];
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
               input, mutable_benefactor_handle()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_session;
        break;
      }

      // repeated .bgs.protocol.session.v1.SessionState session = 2;
      case 2: {
        if (tag == 18) {
         parse_session:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, add_session()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_session;
        if (input->ExpectTag(24)) goto parse_minutes_remaining;
        break;
      }

      // optional uint32 minutes_remaining = 3;
      case 3: {
        if (tag == 24) {
         parse_minutes_remaining:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint32, ::google::protobuf::internal::WireFormatLite::TYPE_UINT32>(
                 input, &minutes_remaining_)));
          set_has_minutes_remaining();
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
  return false;
#undef DO_
}
