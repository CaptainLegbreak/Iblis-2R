// bgs::protocol::block_list::v1::client::UnblockPlayerRequest::New, as protoc wrote it in block_list_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/block_list_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace block_list {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UnblockPlayerRequest* UnblockPlayerRequest_default_instance_;   // 0x0000000141E10000
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::UnblockPlayerRequest::SharedCtor() {
  _cached_size_ = 0;
  options_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::UnblockPlayerRequest::UnblockPlayerRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.UnblockPlayerRequest)
}

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::UnblockPlayerRequest::SharedDtor() {
  if (this != UnblockPlayerRequest_default_instance_) {
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::UnblockPlayerRequest::~UnblockPlayerRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.UnblockPlayerRequest)
  SharedDtor();
}

// 0x000000014122DFB0
bgs::protocol::block_list::v1::client::UnblockPlayerRequest* bgs::protocol::block_list::v1::client::UnblockPlayerRequest::New() const {
  return new UnblockPlayerRequest;
}
