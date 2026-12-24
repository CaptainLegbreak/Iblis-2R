// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::UnsignedFieldRestriction>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::UnsignedIntRange>(int field_number_arg, const ::bgs::protocol::UnsignedIntRange& value, uint8* target);   // 0x0000000141295EE0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

__forceinline ::google::protobuf::uint8* bgs::protocol::UnsignedFieldRestriction::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.UnsignedFieldRestriction)
  // optional .bgs.protocol.UnsignedIntRange limits = 1;
  if (has_limits()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->limits(), target);
  }

  // repeated uint64 exclude = 2;
  for (int i = 0; i < this->exclude_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteUInt64ToArray(2, this->exclude(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.UnsignedFieldRestriction)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001412954F0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::UnsignedFieldRestriction>(
    int field_number, const ::bgs::protocol::UnsignedFieldRestriction& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::UnsignedFieldRestriction::GetCachedSize(), target);
  return value.::bgs::protocol::UnsignedFieldRestriction
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
