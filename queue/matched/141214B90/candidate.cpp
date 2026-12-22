// bgs::protocol::account::v1::GetGameSessionInfoResponse::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141214B90
bool bgs::protocol::account::v1::GetGameSessionInfoResponse::IsInitialized() const {

  if (has_session_info()) {
    if (!this->session_info().IsInitialized()) return false;
  }
  return true;
}
