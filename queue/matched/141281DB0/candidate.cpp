// bgs::protocol::session::v2::client::SessionVariables::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v2::client::SessionVariables::SharedCtor() {
  _cached_size_ = 0;
  creation_timeout_s_ = 0u;
  recommended_mark_alive_interval_s_ = 0u;
  max_mark_alive_interval_s_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::SessionVariables::SessionVariables()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.SessionVariables)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::SessionVariables::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::SessionVariables::~SessionVariables() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.SessionVariables)
  SharedDtor();
}

// 0x0000000141281DB0
bgs::protocol::session::v2::client::SessionVariables* bgs::protocol::session::v2::client::SessionVariables::New() const {
  return new SessionVariables;
}
