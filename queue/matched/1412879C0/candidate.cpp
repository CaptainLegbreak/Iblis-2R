// bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::SharedCtor() {
  _cached_size_ = 0;
  title_id_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::GenerateAuthTokenRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v2.client.GenerateAuthTokenRequest)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::~GenerateAuthTokenRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v2.client.GenerateAuthTokenRequest)
  SharedDtor();
}

// 0x00000001412879C0
bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest* bgs::protocol::authentication::v2::client::GenerateAuthTokenRequest::New() const {
  return new GenerateAuthTokenRequest;
}
