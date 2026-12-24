// bgs::protocol::account::v1::GetSignedAccountStateResponse::~GetSignedAccountStateResponse, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::account::v1::GetSignedAccountStateResponse::SharedDtor() {
  if (token_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete token_;
  }
  if (this != default_instance_) {
  }
}

// 0x000000014118D740
IBLIS_DTOR bgs::protocol::account::v1::GetSignedAccountStateResponse::~GetSignedAccountStateResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GetSignedAccountStateResponse)
  SharedDtor();
}
