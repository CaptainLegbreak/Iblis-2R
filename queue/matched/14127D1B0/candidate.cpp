// bgs::protocol::session::v2::client::StateOptions::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v2::client::StateOptions::SharedCtor() {
  _cached_size_ = 0;
  billing_ = false;
  presence_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::StateOptions::StateOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.StateOptions)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::StateOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::StateOptions::~StateOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.StateOptions)
  SharedDtor();
}

// 0x000000014127D1B0
bgs::protocol::session::v2::client::StateOptions* bgs::protocol::session::v2::client::StateOptions::New() const {
  return new StateOptions;
}
