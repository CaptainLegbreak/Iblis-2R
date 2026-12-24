// bgs::protocol::block_list::v1::client::BlockPlayerRequest::mutable_options, as protoc wrote it in block_list_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_BlockPlayerRequest_options
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::BlockPlayerOptions::SharedCtor() {
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::BlockPlayerOptions::BlockPlayerOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.BlockPlayerOptions)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::BlockPlayerOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::BlockPlayerOptions::~BlockPlayerOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.BlockPlayerOptions)
  SharedDtor();
}

// 0x00000001410F7FE0
::bgs::protocol::block_list::v1::client::BlockPlayerOptions* bgs::protocol::block_list::v1::client::BlockPlayerRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::block_list::v1::client::BlockPlayerOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.block_list.v1.client.BlockPlayerRequest.options)
  return options_;
}
