// bgs::protocol::channel::v2::membership::SubscribeResponse::SerializeWithCachedSizesToArray, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::channel::v2::ChannelMembershipState>(int field_number_arg, const ::bgs::protocol::channel::v2::ChannelMembershipState& value, uint8* target);   // 0x00000001411FE2A0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411FA910
::google::protobuf::uint8* bgs::protocol::channel::v2::membership::SubscribeResponse::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.channel.v2.membership.SubscribeResponse)
  // optional .bgs.protocol.channel.v2.ChannelMembershipState state = 1;
  if (has_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->state(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.channel.v2.membership.SubscribeResponse)
  return target;
}
