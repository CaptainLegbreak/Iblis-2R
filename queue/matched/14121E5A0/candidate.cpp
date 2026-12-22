// bgs::protocol::presence::v1::UnsubscribeRequest::~UnsubscribeRequest, as protoc wrote it in presence_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/presence_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace presence {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static UnsubscribeRequest* UnsubscribeRequest_default_instance_;   // 0x0000000141E0FF48
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::presence::v1::UnsubscribeRequest::SharedDtor() {
  if (this != UnsubscribeRequest_default_instance_) {
    delete agent_id_;
    delete entity_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::UnsubscribeRequest::~UnsubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.UnsubscribeRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::UnsubscribeRequest::UnsubscribeRequest() {}

// 0x000000014121E5A0 thunk vdtor:bgs::protocol::presence::v1::UnsubscribeRequest
