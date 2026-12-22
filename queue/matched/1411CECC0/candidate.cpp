// bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::~GenerateWebCredentialsRequest, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::~GenerateWebCredentialsRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.GenerateWebCredentialsRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::authentication::v1::GenerateWebCredentialsRequest::GenerateWebCredentialsRequest() {}

// 0x00000001411CECC0 thunk vdtor:bgs::protocol::authentication::v1::GenerateWebCredentialsRequest
