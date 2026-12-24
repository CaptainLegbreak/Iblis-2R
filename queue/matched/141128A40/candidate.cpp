// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::channel::v2::UniqueChannelType>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_Fixed32
#define IBLIS_KEPT_String
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::channel::v2::UniqueChannelType::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.UniqueChannelType)
  // optional fixed32 program = 2;
  if (has_program()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32ToArray(2, this->program(), target);
  }

  // optional string channel_type = 3;
  if (has_channel_type()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        3, this->channel_type(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.UniqueChannelType)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000141128A40
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::UniqueChannelType>(
    int field_number, const ::bgs::protocol::channel::v2::UniqueChannelType& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::channel::v2::UniqueChannelType::GetCachedSize(), target);
  return value.::bgs::protocol::channel::v2::UniqueChannelType
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
