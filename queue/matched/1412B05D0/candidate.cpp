// bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::New, as protoc wrote it in block_list_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::BlockedPlayerRemovedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.BlockedPlayerRemovedNotification)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::~BlockedPlayerRemovedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.BlockedPlayerRemovedNotification)
  SharedDtor();
}

// 0x00000001412B05D0
bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification* bgs::protocol::block_list::v1::client::BlockedPlayerRemovedNotification::New() const {
  return new BlockedPlayerRemovedNotification;
}
