// bgs::protocol::block_list::v1::client::UnsubscribeRequest::~UnsubscribeRequest, as protoc wrote it in block_list_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::UnsubscribeRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::UnsubscribeRequest::~UnsubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.UnsubscribeRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::block_list::v1::client::UnsubscribeRequest::UnsubscribeRequest() {}

// 0x000000014122CEB0 thunk vdtor:bgs::protocol::block_list::v1::client::UnsubscribeRequest
