// bgs::protocol::channel::v2::membership::GetStateResponse::~GetStateResponse, as protoc wrote it in channel_membership_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/channel_membership_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
namespace membership {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetStateResponse* GetStateResponse_default_instance_;   // 0x0000000141E0FDF8
}  // namespace membership
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v2::membership::GetStateResponse::SharedDtor() {
  if (this != GetStateResponse_default_instance_) {
    delete state_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::membership::GetStateResponse::~GetStateResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.membership.GetStateResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::membership::GetStateResponse::GetStateResponse() {}

// 0x00000001411FB570 thunk vdtor:bgs::protocol::channel::v2::membership::GetStateResponse
