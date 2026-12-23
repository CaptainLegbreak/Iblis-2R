// bgs::protocol::block_list::v1::client::SubscribeResponse::SerializeWithCachedSizesToArray, as protoc wrote it in block_list_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::block_list::v1::client::BlockListState>(int field_number_arg, const ::bgs::protocol::block_list::v1::client::BlockListState& value, uint8* target);   // 0x000000014122E820

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x000000014122CC80
::google::protobuf::uint8* bgs::protocol::block_list::v1::client::SubscribeResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.block_list.v1.client.SubscribeResponse)
  // optional .bgs.protocol.block_list.v1.client.BlockListState state = 1;
  if (has_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->state(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.block_list.v1.client.SubscribeResponse)
  return target;
}
