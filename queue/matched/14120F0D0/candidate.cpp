// bgs::protocol::account::v1::ResolveAccountRequest::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014120F0D0
bool bgs::protocol::account::v1::ResolveAccountRequest::IsInitialized() const {

  if (has_ref()) {
    if (!this->ref().IsInitialized()) return false;
  }
  return true;
}
