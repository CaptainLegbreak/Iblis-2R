// bgs::protocol::session::v2::client::SessionState::~SessionState, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SessionState* SessionState_default_instance_;   // 0x0000000141E10318
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v2::client::SessionState::SharedDtor() {
  if (this != SessionState_default_instance_) {
    delete session_id_;
    delete billing_;
    delete constraint_;
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::SessionState::~SessionState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.SessionState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v2::client::SessionState::SessionState() {}

// 0x000000014127FC50 thunk vdtor:bgs::protocol::session::v2::client::SessionState
