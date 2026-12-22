// bgs::protocol::block_list::v1::client::BlockListState::~BlockListState, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::BlockListState::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::BlockListState::~BlockListState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.BlockListState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::block_list::v1::client::BlockListState::BlockListState() {}

// 0x000000014122ABD0 thunk vdtor:bgs::protocol::block_list::v1::client::BlockListState
