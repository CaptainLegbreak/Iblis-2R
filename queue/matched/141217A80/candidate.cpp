// bgs::protocol::account::v1::GetAccountInfoResponse::Clear, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141217A80
void bgs::protocol::account::v1::GetAccountInfoResponse::Clear() {
  if (has_account_info()) {
    if (account_info_ != NULL) account_info_->::bgs::protocol::account::v1::AccountInfo::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
