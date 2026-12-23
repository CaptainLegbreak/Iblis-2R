// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SerializeWithCachedSizesToArray, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Bool
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(int field_number_arg, const ::bgs::protocol::account::v1::GameAccountHandle& value, uint8* target);   // 0x000000014118E0E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411BA960
::google::protobuf::uint8* bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  // optional .bgs.protocol.account.v1.GameAccountHandle benefactor_handle = 1 [deprecated = true];
  if (has_benefactor_handle()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->benefactor_handle(), target);
  }

  // optional bool include_billing_disabled = 2 [default = false];
  if (has_include_billing_disabled()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteBoolToArray(2, this->include_billing_disabled(), target);
  }

  // optional string benefactor_uuid = 3;
  if (has_benefactor_uuid()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->benefactor_uuid(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  return target;
}
