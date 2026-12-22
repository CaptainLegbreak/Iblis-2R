// bgs::protocol::authentication::v1::LogonUpdateRequest::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v1::LogonUpdateRequest::SharedCtor() {
  _cached_size_ = 0;
  error_code_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::LogonUpdateRequest::LogonUpdateRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.LogonUpdateRequest)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::LogonUpdateRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::LogonUpdateRequest::~LogonUpdateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.LogonUpdateRequest)
  SharedDtor();
}

// 0x00000001411CD000
bgs::protocol::authentication::v1::LogonUpdateRequest* bgs::protocol::authentication::v1::LogonUpdateRequest::New() const {
  return new LogonUpdateRequest;
}
