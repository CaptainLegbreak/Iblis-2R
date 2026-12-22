// bgs::protocol::session::v2::client::SessionConstraint::~SessionConstraint, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::session::v2::client::SessionConstraint::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::SessionConstraint::~SessionConstraint() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.SessionConstraint)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v2::client::SessionConstraint::SessionConstraint() {}

// 0x000000014127FA00 thunk vdtor:bgs::protocol::session::v2::client::SessionConstraint
