// bgs::protocol::session::v1::UpdateSessionRequest::~UpdateSessionRequest, as protoc wrote it in session_service.pb.cc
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
static UpdateSessionRequest* UpdateSessionRequest_default_instance_;   // 0x0000000141E0FAB8
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v1::UpdateSessionRequest::SharedDtor() {
  if (session_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete session_id_;
  }
  if (this != UpdateSessionRequest_default_instance_) {
    delete identity_;
    delete options_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::UpdateSessionRequest::~UpdateSessionRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.UpdateSessionRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::UpdateSessionRequest::UpdateSessionRequest() {}

// 0x00000001411B9140 thunk vdtor:bgs::protocol::session::v1::UpdateSessionRequest
