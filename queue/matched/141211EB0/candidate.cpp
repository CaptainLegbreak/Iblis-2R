// bgs::protocol::account::v1::GetSignedAccountStateRequest::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141211EB0
bool bgs::protocol::account::v1::GetSignedAccountStateRequest::IsInitialized() const {

  if (has_account()) {
    if (!this->account().IsInitialized()) return false;
  }
  return true;
}
