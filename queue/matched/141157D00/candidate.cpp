// bgs::protocol::channel::v2::AttributeChangedNotification::mutable_channel_id, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_AttributeChangedNotification_channel_id
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelId* ChannelId_default_instance_;   // 0x0000000141D207F0
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelId::SharedCtor() {
  _cached_size_ = 0;
  host_ = NULL;
  id_ = 0u;
  region_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelId::ChannelId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelId)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelId::SharedDtor() {
  if (this != ChannelId_default_instance_) {
    delete host_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelId::~ChannelId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelId)
  SharedDtor();
}

// 0x0000000141157D00
::bgs::protocol::channel::v2::ChannelId* bgs::protocol::channel::v2::AttributeChangedNotification::mutable_channel_id() {
  set_has_channel_id();
  if (channel_id_ == NULL) channel_id_ = new ::bgs::protocol::channel::v2::ChannelId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.AttributeChangedNotification.channel_id)
  return channel_id_;
}
