// bgs::protocol::account::v1::AccountStateNotification::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141219460
bool bgs::protocol::account::v1::AccountStateNotification::IsInitialized() const {

  if (has_account_state()) {
    if (!this->account_state().IsInitialized()) return false;
  }
  return true;
}
