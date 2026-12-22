// bgs::protocol::account::v1::ResolveAccountResponse::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014120F660
bool bgs::protocol::account::v1::ResolveAccountResponse::IsInitialized() const {

  if (has_id()) {
    if (!this->id().IsInitialized()) return false;
  }
  return true;
}
