// bgs::protocol::block_list::v1::client::GetStateResponse::~GetStateResponse, as protoc wrote it in block_list_service.pb.cc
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
static GetStateResponse* GetStateResponse_default_instance_;   // 0x0000000141E10010
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::block_list::v1::client::GetStateResponse::SharedDtor() {
  if (this != GetStateResponse_default_instance_) {
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::block_list::v1::client::GetStateResponse::~GetStateResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.block_list.v1.client.GetStateResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::block_list::v1::client::GetStateResponse::GetStateResponse() {}

// 0x000000014122D350 thunk vdtor:bgs::protocol::block_list::v1::client::GetStateResponse
