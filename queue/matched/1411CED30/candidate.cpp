// bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::SharedCtor() {
  _cached_size_ = 0;
  program_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::GenerateWebCredentialsRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.GenerateWebCredentialsRequest)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::~GenerateWebCredentialsRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.GenerateWebCredentialsRequest)
  SharedDtor();
}

// 0x00000001411CED30
bgs::protocol::authentication::v1::GenerateWebCredentialsRequest* bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::New() const {
  return new GenerateWebCredentialsRequest;
}
