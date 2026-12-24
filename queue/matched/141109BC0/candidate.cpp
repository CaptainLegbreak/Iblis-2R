// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::account::v1::GameAccountHandle>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_UInt32
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::GameAccountHandle::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.GameAccountHandle)
  // required fixed32 id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(1, this->id(), target);
  }

  // required fixed32 program = 2;
  if (has_program()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->program(), target);
  }

  // required uint32 region = 3;
  if (has_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->region(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.GameAccountHandle)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000141109BC0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountHandle>(
    int field_number, const ::bgs::protocol::account::v1::GameAccountHandle& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::account::v1::GameAccountHandle::GetCachedSize(), target);
  return value.::bgs::protocol::account::v1::GameAccountHandle
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
