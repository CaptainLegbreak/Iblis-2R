// bgs::protocol::channel::v2::ChannelInvitation::mutable_slot, as protoc wrote it in channel_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_ChannelInvitation_slot
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelSlot::SharedCtor() {
  _cached_size_ = 0;
  reserved_ = false;
  rejoin_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelSlot::ChannelSlot()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelSlot)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelSlot::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelSlot::~ChannelSlot() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelSlot)
  SharedDtor();
}

// 0x000000014119A0F0
::bgs::protocol::channel::v2::ChannelSlot* bgs::protocol::channel::v2::ChannelInvitation::mutable_slot() {
  set_has_slot();
  if (slot_ == NULL) slot_ = new ::bgs::protocol::channel::v2::ChannelSlot;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.ChannelInvitation.slot)
  return slot_;
}
