// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::MergePartialFromCodedStream, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_PLAIN
#define IBLIS_KEPT_GetSessionStateByBenefactorRequest_benefactor_handle
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(io::CodedInputStream* input_arg, ::bgs::protocol::account::v1::GameAccountHandle* value);   // 0x000000014118DE90

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411BA610
bool bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::MergePartialFromCodedStream(
    ::google::protobuf::io::CodedInputStream* input) {
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  // @@protoc_insertion_point(parse_start:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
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
        if (input->ExpectTag(16)) goto parse_include_billing_disabled;
        break;
      }

      // optional bool include_billing_disabled = 2 [default = false];
      case 2: {
        if (tag == 16) {
         parse_include_billing_disabled:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &include_billing_disabled_)));
          set_has_include_billing_disabled();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_benefactor_uuid;
        break;
      }

      // optional string benefactor_uuid = 3;
      case 3: {
        if (tag == 26) {
         parse_benefactor_uuid:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_benefactor_uuid()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->benefactor_uuid(), ::google::protobuf::internal::WireFormat::PARSE, "benefactor_uuid"));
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
  // @@protoc_insertion_point(parse_success:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  return true;
failure:
  // @@protoc_insertion_point(parse_failure:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  return false;
#undef DO_
}
