// bgs::protocol::account::v1::GetSignedAccountStateRequest::Clear, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014120F240
void bgs::protocol::account::v1::GetSignedAccountStateRequest::Clear() {
  if (has_account()) {
    if (account_ != NULL) account_->::bgs::protocol::account::v1::AccountId::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
