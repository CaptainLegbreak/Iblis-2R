// bgs::protocol::authentication::v1::ServerStateChangeRequest::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v1::ServerStateChangeRequest::SharedCtor() {
  _cached_size_ = 0;
  state_ = 0u;
  event_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::ServerStateChangeRequest::ServerStateChangeRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.ServerStateChangeRequest)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::ServerStateChangeRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::ServerStateChangeRequest::~ServerStateChangeRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.ServerStateChangeRequest)
  SharedDtor();
}

// 0x00000001411CDAB0
bgs::protocol::authentication::v1::ServerStateChangeRequest* bgs::protocol::authentication::v1::ServerStateChangeRequest::New() const {
  return new ServerStateChangeRequest;
}
