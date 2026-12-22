// bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::New, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::UnblockPlayerAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.UnblockPlayerAssignment)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::~UnblockPlayerAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.UnblockPlayerAssignment)
  SharedDtor();
}

// 0x000000014122A890
bgs::protocol::block_list::v1::client::UnblockPlayerAssignment* bgs::protocol::block_list::v1::client::UnblockPlayerAssignment::New() const {
  return new UnblockPlayerAssignment;
}
