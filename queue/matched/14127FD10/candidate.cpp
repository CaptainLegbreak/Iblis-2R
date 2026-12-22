// bgs::protocol::session::v2::client::SessionState::New, as protoc wrote it in session_types.pb.cc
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

IBLIS_SHCTOR void bgs::protocol::session::v2::client::SessionState::SharedCtor() {
  _cached_size_ = 0;
  session_id_ = NULL;
  create_time_ms_ = GOOGLE_ULONGLONG(0);
  billing_ = NULL;
  constraint_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::SessionState::SessionState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.SessionState)
}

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

// 0x000000014127FD10
bgs::protocol::session::v2::client::SessionState* bgs::protocol::session::v2::client::SessionState::New() const {
  return new SessionState;
}
