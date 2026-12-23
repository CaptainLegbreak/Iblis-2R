// bgs::protocol::channel::v2::MemberRoleChangedNotification::ByteSize, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::account::v1::GameAccountHandle>(const ::bgs::protocol::account::v1::GameAccountHandle& value);   // 0x000000014118E1C0
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::ChannelId>(const ::bgs::protocol::channel::v2::ChannelId& value);   // 0x00000001411ADC60
template <>
int WireFormatLite::MessageSizeNoVirtual< ::bgs::protocol::channel::v2::RoleAssignment>(const ::bgs::protocol::channel::v2::RoleAssignment& value);   // 0x00000001411F81E0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001411F22D0
int bgs::protocol::channel::v2::MemberRoleChangedNotification::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // read once here, as the image does (LTCG); protoc has this->x() below
    const MemberRoleChangedNotification* default_instance = default_instance_;
    // optional .bgs.protocol.account.v1.GameAccountHandle agent_id = 1;
    if (has_agent_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (agent_id_ != NULL ? *agent_id_ : *default_instance->agent_id_));
    }

    // optional .bgs.protocol.account.v1.GameAccountHandle subscriber_id = 2;
    if (has_subscriber_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (subscriber_id_ != NULL ? *subscriber_id_ : *default_instance->subscriber_id_));
    }

    // optional .bgs.protocol.channel.v2.ChannelId channel_id = 3;
    if (has_channel_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          (channel_id_ != NULL ? *channel_id_ : *default_instance->channel_id_));
    }

  }
  // repeated .bgs.protocol.channel.v2.RoleAssignment assignment = 4;
  total_size += 1 * this->assignment_size();
  for (int i = 0; i < this->assignment_size(); i++) {
    total_size +=
      ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
        this->assignment(i));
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
