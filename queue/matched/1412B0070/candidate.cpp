// bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::~BlockedPlayerAddedNotification, as protoc wrote it in block_list_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::~BlockedPlayerAddedNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.BlockedPlayerAddedNotification)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification::BlockedPlayerAddedNotification() {}

// 0x00000001412B0070 thunk vdtor:bgs::protocol::block_list::v1::client::BlockedPlayerAddedNotification
