// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::account::v1::GameAccountList>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/account_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::GameAccountList::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.GameAccountList)
  // optional uint32 region = 3;
  if (has_region()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(3, this->region(), target);
  }

  // repeated .bgs.protocol.account.v1.GameAccountHandle handle = 4;
  for (int i = 0; i < this->handle_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->handle(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.GameAccountList)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014110C8F0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::GameAccountList>(
    int field_number, const ::bgs::protocol::account::v1::GameAccountList& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::account::v1::GameAccountList::GetCachedSize(), target);
  return value.::bgs::protocol::account::v1::GameAccountList
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
