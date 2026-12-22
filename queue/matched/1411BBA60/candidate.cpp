// bgs::protocol::session::v1::MarkSessionsAliveResponse::New, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::session::v1::MarkSessionsAliveResponse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::MarkSessionsAliveResponse::MarkSessionsAliveResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.MarkSessionsAliveResponse)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::MarkSessionsAliveResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::MarkSessionsAliveResponse::~MarkSessionsAliveResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.MarkSessionsAliveResponse)
  SharedDtor();
}

// 0x00000001411BBA60
bgs::protocol::session::v1::MarkSessionsAliveResponse* bgs::protocol::session::v1::MarkSessionsAliveResponse::New() const {
  return new MarkSessionsAliveResponse;
}
