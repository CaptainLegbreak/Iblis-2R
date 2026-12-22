// bgs::protocol::presence::v1::BatchUnsubscribeRequest::~BatchUnsubscribeRequest, as protoc wrote it in presence_service.pb.cc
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
static BatchUnsubscribeRequest* BatchUnsubscribeRequest_default_instance_;   // 0x0000000141E0FF70
}  // namespace v1
}  // namespace presence
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::presence::v1::BatchUnsubscribeRequest::SharedDtor() {
  if (this != BatchUnsubscribeRequest_default_instance_) {
    delete agent_id_;
  }
}

IBLIS_DTOR bgs::protocol::presence::v1::BatchUnsubscribeRequest::~BatchUnsubscribeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.presence.v1.BatchUnsubscribeRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::presence::v1::BatchUnsubscribeRequest::BatchUnsubscribeRequest() {}

// 0x0000000141222030 thunk vdtor:bgs::protocol::presence::v1::BatchUnsubscribeRequest
