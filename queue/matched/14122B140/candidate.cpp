// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::block_list::v1::client::BlockedPlayer>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_String
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "bgs/low/pb/client/api/client/v1/block_list_types.ltcg.h"

__forceinline ::google::protobuf::uint8* bgs::protocol::block_list::v1::client::BlockedPlayer::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.block_list.v1.client.BlockedPlayer)
  // optional uint64 id = 1;
  if (has_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->id(), target);
  }

  // optional string battle_tag = 2;
  if (has_battle_tag()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->battle_tag(), target);
  }

  // optional uint64 creation_time_us = 4;
  if (has_creation_time_us()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(4, this->creation_time_us(), target);
  }

  // optional uint64 modified_time_us = 5;
  if (has_modified_time_us()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(5, this->modified_time_us(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.block_list.v1.client.BlockedPlayer)
  return target;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014122B140
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(
    int field_number, const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::block_list::v1::client::BlockedPlayer::GetCachedSize(), target);
  return value.::bgs::protocol::block_list::v1::client::BlockedPlayer
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
