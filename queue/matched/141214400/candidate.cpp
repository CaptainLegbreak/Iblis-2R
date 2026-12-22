// bgs::protocol::account::v1::GetGameSessionInfoRequest::IsInitialized, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141214400
bool bgs::protocol::account::v1::GetGameSessionInfoRequest::IsInitialized() const {

  if (has_entity_id()) {
    if (!this->entity_id().IsInitialized()) return false;
  }
  return true;
}
