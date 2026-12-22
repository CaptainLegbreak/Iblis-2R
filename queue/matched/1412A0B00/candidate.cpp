// bgs::protocol::session::v1::SessionOptions::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionOptions::SharedCtor() {
  _cached_size_ = 0;
  billing_ = true;
  presence_ = true;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionOptions::SessionOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionOptions)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::SessionOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::SessionOptions::~SessionOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.SessionOptions)
  SharedDtor();
}

// 0x00000001412A0B00
bgs::protocol::session::v1::SessionOptions* bgs::protocol::session::v1::SessionOptions::New() const {
  return new SessionOptions;
}
