// bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in block_list_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/block_list_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::block_list::v1::client::BlockedPlayer>(int field_number_arg, const ::bgs::protocol::block_list::v1::client::BlockedPlayer& value, uint8* target);   // 0x000000014122B140

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412B02B0
::google::protobuf::uint8* bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.block_list.v1.client.BlockedPlayerAddedNotification)
  // optional uint64 agent_account_id = 1;
  if (has_agent_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->agent_account_id(), target);
  }

  // repeated .bgs.protocol.block_list.v1.client.BlockedPlayer player = 2;
  for (int i = 0; i < this->player_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->player(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.block_list.v1.client.BlockedPlayerAddedNotification)
  return target;
}
