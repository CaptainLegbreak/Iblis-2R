// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::account::v1::CAIS>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt32
#define IBLIS_KEPT_UInt64
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::account::v1::CAIS::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.account.v1.CAIS)
  // optional uint32 played_minutes = 1;
  if (has_played_minutes()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(1, this->played_minutes(), target);
  }

  // optional uint32 rested_minutes = 2;
  if (has_rested_minutes()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(2, this->rested_minutes(), target);
  }

  // optional uint64 last_heard_time = 3;
  if (has_last_heard_time()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(3, this->last_heard_time(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.account.v1.CAIS)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411905F0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::account::v1::CAIS>(
    int field_number, const ::bgs::protocol::account::v1::CAIS& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::account::v1::CAIS::GetCachedSize(), target);
  return value.::bgs::protocol::account::v1::CAIS
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
