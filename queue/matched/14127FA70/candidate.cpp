// bgs::protocol::session::v2::client::SessionConstraint::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v2::client::SessionConstraint::SharedCtor() {
  _cached_size_ = 0;
  parental_controls_active_ = false;
  next_pc_kick_time_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::SessionConstraint::SessionConstraint()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.SessionConstraint)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::SessionConstraint::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::SessionConstraint::~SessionConstraint() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.SessionConstraint)
  SharedDtor();
}

// 0x000000014127FA70
bgs::protocol::session::v2::client::SessionConstraint* bgs::protocol::session::v2::client::SessionConstraint::New() const {
  return new SessionConstraint;
}
