// bgs::protocol::channel::v1::ChannelInfo::mutable_description, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_ChannelInfo_description
#include "bgs/low/pb/client/channel_types.pb.h"
#include "bgs/low/pb/client/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelDescription* ChannelDescription_default_instance_;   // 0x0000000141D211F0
}  // namespace v1
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v1::ChannelDescription::SharedCtor() {
  _cached_size_ = 0;
  channel_id_ = NULL;
  current_members_ = 0u;
  state_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v1::ChannelDescription::ChannelDescription()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v1.ChannelDescription)
}

IBLIS_SHDTOR void bgs::protocol::channel::v1::ChannelDescription::SharedDtor() {
  if (this != ChannelDescription_default_instance_) {
    delete channel_id_;
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v1::ChannelDescription::~ChannelDescription() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v1.ChannelDescription)
  SharedDtor();
}

// 0x00000001412122B0
::bgs::protocol::channel::v1::ChannelDescription* bgs::protocol::channel::v1::ChannelInfo::mutable_description() {
  set_has_description();
  if (description_ == NULL) description_ = new ::bgs::protocol::channel::v1::ChannelDescription;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v1.ChannelInfo.description)
  return description_;
}
