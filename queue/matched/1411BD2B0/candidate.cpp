// bgs::protocol::session::v1::RefreshSessionKeyRequest::~RefreshSessionKeyRequest, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static RefreshSessionKeyRequest* RefreshSessionKeyRequest_default_instance_;   // 0x0000000141E0FB00
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v1::RefreshSessionKeyRequest::SharedDtor() {
  if (session_key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete session_key_;
  }
  if (this != RefreshSessionKeyRequest_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::RefreshSessionKeyRequest::~RefreshSessionKeyRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.RefreshSessionKeyRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::RefreshSessionKeyRequest::RefreshSessionKeyRequest() {}

// 0x00000001411BD2B0 thunk vdtor:bgs::protocol::session::v1::RefreshSessionKeyRequest
