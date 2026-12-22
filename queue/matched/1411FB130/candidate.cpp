// bgs::protocol::channel::v2::membership::GetStateRequest::~GetStateRequest, as protoc wrote it in channel_membership_service.pb.cc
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
static GetStateRequest* GetStateRequest_default_instance_;   // 0x0000000141E0FDF0
}  // namespace membership
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::channel::v2::membership::GetStateRequest::SharedDtor() {
  if (this != GetStateRequest_default_instance_) {
    delete agent_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::membership::GetStateRequest::~GetStateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.membership.GetStateRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::channel::v2::membership::GetStateRequest::GetStateRequest() {}

// 0x00000001411FB130 thunk vdtor:bgs::protocol::channel::v2::membership::GetStateRequest
