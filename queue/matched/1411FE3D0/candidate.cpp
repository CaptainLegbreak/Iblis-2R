// WireFormatLite::MessageSizeNoVirtual<bgs::protocol::channel::v2::ChannelMembershipState>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

__forceinline int bgs::protocol::channel::v2::ChannelMembershipState::ByteSize() const {
  int total_size = 0;

  // repeated .bgs.protocol.channel.v2.ChannelDescription description = 1;
  total_size += 1 * this->description_size();
  for (int i = 0; i < this->description_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->description(i));
  }

  // repeated .bgs.protocol.channel.v2.ChannelInvitation invitation = 2;
  total_size += 1 * this->invitation_size();
  for (int i = 0; i < this->invitation_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->invitation(i));
  }

  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411FE3D0
template <> int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelMembershipState>(
    const ::bgs::protocol::channel::v2::ChannelMembershipState& value) {
  return LengthDelimitedSize(
      value.::bgs::protocol::channel::v2::ChannelMembershipState::ByteSize());
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
