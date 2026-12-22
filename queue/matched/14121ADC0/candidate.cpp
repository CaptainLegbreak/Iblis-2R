// bgs::protocol::account::v1::GameAccountSessionNotification::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014121ADC0
bool bgs::protocol::account::v1::GameAccountSessionNotification::IsInitialized() const {

  if (has_game_account()) {
    if (!this->game_account().IsInitialized()) return false;
  }
  return true;
}
