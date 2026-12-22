// bgs::protocol::block_list::v1::client::UnblockPlayerOptions::New, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::UnblockPlayerOptions::SharedCtor() {
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::UnblockPlayerOptions::UnblockPlayerOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.UnblockPlayerOptions)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::UnblockPlayerOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::UnblockPlayerOptions::~UnblockPlayerOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.UnblockPlayerOptions)
  SharedDtor();
}

// 0x000000014122A4E0
bgs::protocol::block_list::v1::client::UnblockPlayerOptions* bgs::protocol::block_list::v1::client::UnblockPlayerOptions::New() const {
  return new UnblockPlayerOptions;
}
