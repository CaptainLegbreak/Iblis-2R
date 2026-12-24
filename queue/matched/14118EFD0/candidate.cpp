// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::EntityId>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/entity_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::EntityId::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.EntityId)
  // required fixed64 high = 1;
  if (has_high()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed64ToArray(1, this->high(), target);
  }

  // required fixed64 low = 2;
  if (has_low()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed64ToArray(2, this->low(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.EntityId)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014118EFD0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::EntityId>(
    int field_number, const ::bgs::protocol::EntityId& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::EntityId::GetCachedSize(), target);
  return value.::bgs::protocol::EntityId
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
