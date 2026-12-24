// bgs::protocol::authentication::v1::GenerateWebCredentialsResponse::~GenerateWebCredentialsResponse, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::authentication::v1::GenerateWebCredentialsResponse::SharedDtor() {
  if (web_credentials_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete web_credentials_;
  }
  if (this != default_instance_) {
  }
}

// 0x000000014114A7A0
IBLIS_DTOR bgs::protocol::authentication::v1::GenerateWebCredentialsResponse::~GenerateWebCredentialsResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.GenerateWebCredentialsResponse)
  SharedDtor();
}
